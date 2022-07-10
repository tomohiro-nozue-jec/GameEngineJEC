import bpy
import json

def write_gpskel(context, filepath, vertFormat):
    for o in bpy.data.objects:
        if o.pose == None:
            continue
        bpy.context.view_layer.objects.active = o
        bpy.ops.object.mode_set(mode='POSE')
        
        skel_dict={
            "version":1,
            "bonecount":len(o.pose.bones),
            "bones": []
        }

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
            
            #print("Bone Name:{}, Parent:{}, Location:{}, Rotation:{}".format(b.name,b.parent,worldloc,rot))
            _parent= b.parent.name if b.parent != None else 'None'
            _dict = {
                "name":b.name,
                "parent": _bonename2index[ b.parent.name if b.parent != None else 'None'],
                "bindpose": {
                    "rot":[-rot.x, -rot.y, -rot.z, rot.w],
                    "trans":[worldloc[0], -worldloc[1], worldloc[2]]
                }
            }
            skel_dict["bones"].append(_dict)
            
        f = open(filepath, 'w', encoding='utf-8')
        f.write(json.dumps(skel_dict, indent=2))
        f.close()
        return {'FINISHED'}

    raise ValueError("No mesh selected")
    return {'FINISHED'}


# ExportHelper is a helper class, defines filename and
# invoke() function which calls the file selector.
from bpy_extras.io_utils import ExportHelper
from bpy.props import StringProperty, BoolProperty, EnumProperty
from bpy.types import Operator


class ExportGPMesh(Operator, ExportHelper):
    """Export to Game Programming in C++ mesh format"""
    bl_idname = "export_test.gpmesh"  # important since its how bpy.ops.import_test.some_data is constructed
    bl_label = "Export Mesh"
    
    # ExportHelper mixin class uses this
    filename_ext = ".gpskel"

    #filter_glob: StringProperty(
    #    default="*.gpmesh",
    #    options={'HIDDEN'},
    #    maxlen=255,  # Max internal buffer length, longer would be clamped.
    #)
    
    myCheckField: BoolProperty(
        name="左手系",
        default=True
    )

    vertFormat: EnumProperty(
            name="",
            description="Choose the vertex format",
            items=(('PosNormTex', "PosNormTex", "Position, normal, tex coord"),
                    ('PosNormSkinTex', "PosNormSkinTex", "Position, normal, Skin, tex coord"),
                    ('PosTex', "PosTex", "Position, tex coord")),
            default='PosNormTex',
            )
    
    def execute(self, context):
        return write_gpskel(context, self.filepath, self.vertFormat)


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
