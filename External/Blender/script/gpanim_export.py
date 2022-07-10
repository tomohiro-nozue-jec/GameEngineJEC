import bpy
import json
import re


WXYZ = ("w","x","y","z")
XYZ = ("x","y","z")

def write_gpanim(context, filepath, endFrame):
    skel_dict={}
    for o in bpy.data.objects:
        if o.pose == None:
            continue
        bpy.context.view_layer.objects.active = o
        bpy.ops.object.mode_set(mode='POSE')

        skel_dict["version"]=1
        skel_dict["bonecount"]=len(o.pose.bones)
        skel_dict["bones"]=[]

        _idx= -1;
        _bonename2index={ "None":_idx}
        _idx += 1;
        for b in o.pose.bones:
            if not b.name in _bonename2index:
                _bonename2index[b.name] = _idx;
                _idx += 1;
        
        for b in o.pose.bones:            
            #loc = b.location 
            worldloc= o.matrix_world @ b.head    
        
            if 'QUATERNION' in b.rotation_mode:
                print('QUATERNION')
                rot = b.rotation_quaternion
            elif 'AXIS_ANGLE' in b.rotation_mode:
                print('Warning:AXIS_ANGLE!!!')
                rot = b.rotation_axis_angle
            else:
                rot = b.rotation_euler
            
            _dict = {
                "name":b.name,
                "parent": _bonename2index[ b.parent.name if b.parent != None else 'None'],
                "bindpose": {
                    "rot":[-rot.x, -rot.y, -rot.z, rot.w],
                    "trans":[worldloc[0], -worldloc[1], worldloc[2]]
                }
            }
            skel_dict["bones"].append(_dict)
            

    for o in bpy.data.objects:
        if o.animation_data == None:
            continue
        fcurves = o.animation_data.action.fcurves

        anim_dict={
            "version":1,
            "sequence":{
                "frames":0,
                "length":0,
                "bonecount":skel_dict["bonecount"],
                "tracks": []
            }
        }
        
        _track_dict={}
        for fc in fcurves:
            fc.convert_to_samples(0, endFrame+1)
            fc.convert_to_keyframes(0, endFrame+1)
            
            m= re.match( r'pose.bones\[\"(.*)\"\]', str(fc.data_path))
            bone_name= m.group(1)
            print(bone_name)
            if bone_name not in _track_dict.keys():
                _track_dict[bone_name]={}

            if "rotation_quaternion" in fc.data_path:
                get_keyframes(fc,WXYZ,"quaternion",_track_dict[bone_name])
            elif "rotation_axis_angle" in fc.data_path:
                get_keyframes(fc,WXYZ,"axis_angle",_track_dict[bone_name])
            elif "rotation_euler" in fc.data_path:
                get_keyframes(fc,XYZ,"rotation",_track_dict[bone_name])
            elif "scale" in fc.data_path:
                get_keyframes(fc,XYZ,"scale",_track_dict[bone_name])
            elif "location" in fc.data_path:
                get_keyframes(fc,XYZ,"location",_track_dict[bone_name])


        bone_idx= 0
        frame_end= ""
        for bone in _track_dict:
            anim_dict["sequence"]["tracks"].append({"bone": bone_idx,"transforms":[]})
            
            frame_idx= 0
            for frame in _track_dict[bone]:
                anim_dict["sequence"]["tracks"][bone_idx]["transforms"].append(_track_dict[bone][frame])
                anim_dict["sequence"]["tracks"][bone_idx]["transforms"][frame_idx]["trans"][0] += skel_dict["bones"][bone_idx]["bindpose"]["trans"][0]
                anim_dict["sequence"]["tracks"][bone_idx]["transforms"][frame_idx]["trans"][1] += skel_dict["bones"][bone_idx]["bindpose"]["trans"][1]
                anim_dict["sequence"]["tracks"][bone_idx]["transforms"][frame_idx]["trans"][2] += skel_dict["bones"][bone_idx]["bindpose"]["trans"][2]
                frame_idx+= 1
                frame_end= frame

            bone_idx += 1

        anim_dict["sequence"]["frames"]= len(_track_dict[bone])
        print(len(_track_dict[bone]))
        anim_dict["sequence"]["length"]= float(frame_end) / 60.0
        print(frame_end)

        #print(json.dumps(anim_dict, indent=2))
        f = open(filepath, 'w', encoding='utf-8')
        f.write(json.dumps(anim_dict, indent=2))
        f.close()
        return {'FINISHED'}

    raise ValueError("No anime selected")
    return {'FINISHED'}

def get_keyframes(fc,array,trans,dict):
    for kp in fc.keyframe_points:
        frame = int(kp.co[0])
        axis = array[fc.array_index]
        v = kp.co[1]

        print("key {}, {} {} = {}".format(frame,trans,axis,v))        
        if frame % 20 == 0 :
            #print("key {}, {} {} = {}".format(frame,trans,axis,v))
            if str(frame) not in dict.keys():
                print(frame)
                dict[str(frame)] = {
                    "rot":[0.0,0.0,0.0,0.0],
                    "trans":[0.0,0.0,0.0]
                }
            if trans == "quaternion":
                if axis == "w":
                    dict[str(frame)]["rot"][(fc.array_index+3)%4]= v;
                else:
                    dict[str(frame)]["rot"][(fc.array_index+3)%4]= -v;
            elif trans == "location" :
                 if axis == "y":
                    dict[str(frame)]["trans"][fc.array_index]= -v;

# ExportHelper is a helper class, defines filename and
# invoke() function which calls the file selector.
from bpy_extras.io_utils import ExportHelper
from bpy.props import StringProperty, BoolProperty, EnumProperty, IntProperty, FloatProperty
from bpy.types import Operator

class ExportGPMesh(Operator, ExportHelper):
    """Export to Game Programming in C++ mesh format"""
    bl_idname = "export_test.gpmesh"  # important since its how bpy.ops.import_test.some_data is constructed
    bl_label = "Export Mesh"
    
    # ExportHelper mixin class uses this
    filename_ext = ".gpanim"
    
    endFrame: IntProperty(
        name="フレーム数",
        default=120
    )
    
    def execute(self, context):
        return write_gpanim(context, self.filepath, self.endFrame)

# Only needed if you want to add into a dynamic menu
def menu_func_export(self, context):
    self.layout.operator(ExportGPMesh.bl_idname, text="GPMesh Exporter (.gpmesh)")


def register():
    bpy.utils.register_class(ExportGPMesh)
    bpy.types.TOPBAR_MT_file_export.append(menu_func_export)


def unregister():
    bpy.utils.unregister_class(ExportGPMesh)
    bpy.types.TOPBAR_MT_file_export.remove(menu_func_export)

if __name__ == "__main__":
    register()

    # test call
    bpy.ops.export_test.gpmesh('INVOKE_DEFAULT')
