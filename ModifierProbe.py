"""Run in a separate Blender background process with --factory-startup only."""
import bpy,bmesh,math
if not bpy.app.background or bpy.data.filepath or bpy.data.is_dirty:
    raise RuntimeError('Use a fresh background session')

def stats(m):
    return len(m.vertices),len(m.edges),len(m.polygons)

bpy.ops.wm.read_factory_settings(use_empty=True)
for kind in 'SIMPLE_DEFORM MIRROR SOLIDIFY SCREW WELD SUBSURF WIREFRAME ARRAY EDGE_SPLIT CAST SMOOTH LAPLACIANSMOOTH REMESH SKIN DECIMATE UNSUBDIV'.split():
    mode=kind
    if mode=='UNSUBDIV':kind='DECIMATE'
    bm=bmesh.new()
    if kind=='SCREW':
        bm.edges.new((bm.verts.new((1,0,-1)),bm.verts.new((1,0,1))))
    elif kind=='SKIN':
        a=bm.verts.new((0,0,0))
        for p in [(0,0,-2),(-1,0,1),(1,0,1)]: bm.edges.new((a,bm.verts.new(p)))
    elif kind in ('SOLIDIFY','MIRROR','WELD'):
        for x in ([0,2.01] if kind=='WELD' else [1]):
            bm.faces.new([bm.verts.new((x+i,j,0)) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]])
    else:
        bmesh.ops.create_cube(bm,size=2)
        if kind in ('CAST','SIMPLE_DEFORM','DECIMATE','SMOOTH','LAPLACIANSMOOTH'): bmesh.ops.subdivide_edges(bm,edges=bm.edges[:],cuts=3,use_grid_fill=True)
    if kind in ('SMOOTH','LAPLACIANSMOOTH'):
        max(bm.verts,key=lambda v:v.co.z-v.co.x**2-v.co.y**2).co.z+=.6
    me=bpy.data.meshes.new(kind);bm.to_mesh(me);bm.free();me.update()
    obj=bpy.data.objects.new(kind,me);bpy.context.scene.collection.objects.link(obj)
    mod=obj.modifiers.new(kind,kind)
    if kind=='SIMPLE_DEFORM':mod.angle=1.1;mod.deform_axis='Z'
    if kind=='WELD':mod.merge_threshold=.02
    if kind=='MIRROR':mod.use_mirror_merge=True
    if kind=='SCREW':mod.steps=16;mod.angle=math.tau;mod.screw_offset=0
    if kind=='CAST':mod.factor=1
    if kind=='REMESH':mod.mode='VOXEL';mod.voxel_size=.2
    if kind=='DECIMATE':mod.decimate_type='DISSOLVE'
    if mode=='UNSUBDIV':mod.decimate_type='UNSUBDIV';mod.iterations=2
    if kind=='LAPLACIANSMOOTH':mod.lambda_factor=.4;mod.iterations=3
    if kind=='SKIN' and me.skin_vertices:me.skin_vertices[0].data[0].use_root=True
    out=obj.evaluated_get(bpy.context.evaluated_depsgraph_get()).data
    displacement=max((a.co-b.co).length for a,b in zip(me.vertices,out.vertices)) if stats(me)==stats(out) else None
    print(mode,stats(me),stats(out),round(displacement,4) if displacement is not None else '')
    if not out.polygons or (displacement is not None and displacement<1e-6):
        raise RuntimeError(mode+' produced no visible change')
    bpy.data.objects.remove(obj,do_unlink=True);bpy.data.meshes.remove(me)
