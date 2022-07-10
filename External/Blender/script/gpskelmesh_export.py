import bpy

def write_gpmesh(context, filepath, vertFormat):
    # Get current object
    obj = bpy.context.view_layer.objects.active

    if obj.type == 'MESH':
        for g in obj.vertex_groups:
            print("vertex_group.name:{}, vertex_group.index:{}".format(g.name, g.index))
        
        mesh = obj.data
        f = open(filepath, 'w', encoding='utf-8')
        f.write("{\n")
        f.write("\t\"version\":1,\n")
        f.write("\t\"vertexformat\":\"" + vertFormat + "\",\n")
        f.write("\t\"shader\":\"Skinned\",\n")
        
        # For now, only one texture
        # figure out the file name...
        texname = filepath.split("\\")[-1].split("/")[-1].split(".")[0]
        # Make it a png
        texname += ".tga"
        f.write("\t\"textures\":[\n")
        f.write("\t\t\"Assets/" + texname + "\"\n")
        f.write("\t],\n")
        
        # specular power
        f.write("\t\"specularPower\":100,\n")
         
        # vertices
        # We have to create our own storage for because uvs are stored separately
        verts = [dict() for x in range(len(mesh.vertices))]
        print( "len(mesh.vertices): " + str(len(mesh.vertices)))
        print( "len(verts): " + str(len(verts)))
        for v in mesh.vertices:
            verts[v.index]["pos"] = v.co
            verts[v.index]["norm"] = v.normal
            verts[v.index]["bone"] = []
            verts[v.index]["weight"] = []

            bone_cnt= 0;
            for vge in v.groups:
                print("vindex:{0} group index:{1} weight:{2}".format(v.index, vge.group, vge.weight))
                verts[v.index]["bone"].append(vge.group)
                verts[v.index]["weight"].append(vge.weight)
                bone_cnt+=1
            for i in range( bone_cnt, 4, 1):
                print(i)
                verts[v.index]["bone"].append(1)
                verts[v.index]["weight"].append(0)
            

        verts_and_uv = [dict() for x in range(len(mesh.loops))]
        print("len(mesh.uv_layers.active.data): "+ str(len(mesh.uv_layers.active.data)))
        print("len(mesh.loops): " + str(len(mesh.loops)))
        for l in mesh.loops:
            verts[l.vertex_index]["uv"] = mesh.uv_layers.active.data[l.index].uv
            #print('l.vertex_index:{}, l.index:{}, uv:{}'.format(l.vertex_index, l.index, mesh.uv_layers.active.data[l.index].uv))
            verts_and_uv[l.index]["pos"]= verts[l.vertex_index]["pos"]
            verts_and_uv[l.index]["norm"]= verts[l.vertex_index]["norm"]
            verts_and_uv[l.index]["bone"]= verts[l.vertex_index]["bone"]
            verts_and_uv[l.index]["weight"]= verts[l.vertex_index]["weight"]          
            verts_and_uv[l.index]["uv"] = mesh.uv_layers.active.data[l.index].uv
        
        f.write("\t\"vertices\":[\n")
        first = True
        #for v in verts:
        for v in verts_and_uv:
            if first:
                f.write("\t\t[")
                first = False
            else:
                f.write(",\n\t\t[")
            f.write("%f,%f,%f," % (v["pos"].x, -v["pos"].y, v["pos"].z))
            f.write("%f,%f,%f," % (v["norm"].x, -v["norm"].y, v["norm"].z))
            f.write("%d,%d,%d,%d," % (v["bone"][0], v["bone"][1], v["bone"][2], v["bone"][3]))
            f.write("%d,%d,%d,%d," % (v["weight"][0]*256, v["weight"][1]*256, v["weight"][2]*256, v["weight"][3]*256))
            f.write("%f,%f" % (v["uv"].x, -1.0 * v["uv"].y))
            f.write("]")
        f.write("\n\t],\n")
        
        # indices
        f.write("\t\"indices\":[\n")
        first = True
        _idx= 0
        for p in mesh.polygons:
            if first:
                f.write("\t\t")
                first = False
            else:
                f.write(",\n\t\t")
            #.write("[%d,%d,%d]" % (p.vertices[0], p.vertices[1], p.vertices[2]))
            f.write("[%d,%d,%d]" % ( _idx, _idx+1, _idx+2))
            _idx += 3
        f.write("\n\t]\n")
        
        f.write("}\n")
        f.close()
    else:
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
    filename_ext = ".gpmesh"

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
            default='PosNormSkinTex',
            )
    
    def execute(self, context):
        return write_gpmesh(context, self.filepath, self.vertFormat)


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
