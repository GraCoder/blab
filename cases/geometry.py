"""Blender 5.2 background worker. One input line per rebuild, no saved scene."""
import sys
import traceback
import math
import runpy
from pathlib import Path
modifier = runpy.run_path(str(Path(__file__).with_name('modifiers.py')))['modifier']
import bpy
import bmesh
from mathutils import Vector


def check(ok, message):
    if not ok:
        raise ValueError(message)


def cube():
    bm = bmesh.new()
    bmesh.ops.create_cube(bm, size=2)
    bm.normal_update()
    return bm


def top(bm):
    return max(bm.faces, key=lambda f: f.calc_center_median().z)


def triangulate(depth, method, _):
    bm = bmesh.new()
    outline = [(-1.6,-1), (1.6,-1), (1.6,1), (.5,1), (.5,1-depth),
               (-.5,1-depth), (-.5,1), (-1.6,1)]
    face = bm.faces.new([bm.verts.new((x,y,0)) for x,y in outline])
    face.normal_update()  # 三角化按面法线选择二维投影轴。
    bmesh.ops.triangulate(bm, faces=[face], ngon_method=('EAR_CLIP','BEAUTY')[int(method)])
    check(len(bm.faces)==6 and abs(sum(f.calc_area() for f in bm.faces)-(6.4-depth))<1e-5, 'area')
    return bm


def create(sides, radius, height):
    bm = bmesh.new()
    n = int(sides)
    rings = []
    for z in (-height/2, height/2):
        rings.append([bm.verts.new((radius*math.cos(i*math.tau/n),
                                    radius*math.sin(i*math.tau/n), z)) for i in range(n)])
    a,b = rings
    bm.faces.new(a[::-1])
    bm.faces.new(b)
    for i in range(n):
        bm.faces.new((a[i-1],a[i],b[i],b[i-1]))
    check((len(bm.verts),len(bm.edges),len(bm.faces))==(2*n,3*n,n+2), 'prism topology')
    return bm


def split(factor, cut_face, _):
    bm = cube()
    face = top(bm)
    loop = face.loops[0]
    a,b = loop.vert,loop.link_loop_next.vert
    opposite = loop.link_loop_next.link_loop_next.vert
    expected = a.co.lerp(b.co,factor)
    _,v = bmesh.utils.edge_split(loop.edge,a,factor)
    check((v.co-expected).length<1e-5, 'edge split')
    if cut_face:
        bmesh.utils.face_split(face,v,opposite)
    check(len(bm.verts)==9 and len(bm.faces)==6+int(cut_face), 'face split')
    return bm


def bisect(height, tilt, side):
    bm = cube()
    n = Vector((tilt,0,1)).normalized()
    p = Vector((0,0,height))
    result = bmesh.ops.bisect_plane(bm, geom=bm.verts[:]+bm.edges[:]+bm.faces[:],
              plane_co=p, plane_no=n, dist=1e-6, clear_inner=not side, clear_outer=bool(side))
    edges = [e for e in result['geom_cut'] if isinstance(e,bmesh.types.BMEdge) and e.is_boundary]
    check(len(edges)>=3, 'cut edges')
    bmesh.ops.holes_fill(bm, edges=edges)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces[:])
    check(all((v.co-p).dot(n)*(-1 if side else 1)>-1e-5 for v in bm.verts), 'cut side')
    return bm


def extrude(distance, mode, _):
    bm = cube()
    face = top(bm)
    if mode==0:
        verts = bmesh.ops.extrude_vert_indiv(bm, verts=[face.verts[0]])['verts']
    elif mode==1:
        geom = bmesh.ops.extrude_edge_only(bm, edges=[face.edges[0]])['geom']
        verts = [v for v in geom if isinstance(v,bmesh.types.BMVert)]
    else:
        geom = bmesh.ops.extrude_face_region(bm, geom=[face,*face.edges,*face.verts])['geom']
        verts = [v for v in geom if isinstance(v,bmesh.types.BMVert)]
    bmesh.ops.translate(bm, verts=verts, vec=(0,0,distance))
    check(len(verts)==(1,2,4)[int(mode)] and abs(max(v.co.z for v in bm.verts)-1-distance)<1e-5, 'extrusion')
    return bm


def bevel(width, segments, profile):
    bm = cube()
    bmesh.ops.bevel(bm, geom=bm.edges[:]+bm.verts[:], offset=width, segments=int(segments),
                    profile=profile, affect='EDGES', clamp_overlap=True)
    check(len(bm.faces)>6 and bm.calc_volume()<8, 'bevel')
    return bm


def inset(thickness, depth, _):
    bm = cube()
    bmesh.ops.inset_region(bm, faces=[top(bm)], thickness=thickness, depth=depth, use_even_offset=True)
    check(len(bm.faces)==10 and len(bm.verts)==12, 'inset')
    return bm


def subdivide(cuts, smooth, _):
    bm = cube()
    bmesh.ops.subdivide_edges(bm, edges=bm.edges[:], cuts=int(cuts), use_grid_fill=True, smooth=smooth)
    check(len(bm.faces)==6*(int(cuts)+1)**2, 'subdivision')
    return bm


def as_object(bm):
    mesh = bpy.data.meshes.new('Input')
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new('Input',mesh)
    bpy.context.scene.collection.objects.link(obj)
    return obj


def evaluated(obj):
    deps = bpy.context.evaluated_depsgraph_get()
    bm = bmesh.new()
    bm.from_mesh(obj.evaluated_get(deps).data)
    return bm


def sphere(level, radius):
    bm = bmesh.new()
    bmesh.ops.create_icosphere(bm, subdivisions=int(level), radius=radius)
    return as_object(bm)


def shrinkwrap(offset, density, _):
    grid = bmesh.new()
    bmesh.ops.create_grid(grid, x_segments=int(density), y_segments=int(density), size=.9)
    bmesh.ops.translate(grid, verts=grid.verts[:], vec=(0,0,2))
    obj = as_object(grid)
    mod = obj.modifiers.new('Project','SHRINKWRAP')
    mod.target = sphere(4,1.5)
    mod.wrap_method = 'PROJECT'
    mod.use_project_x = mod.use_project_y = False
    mod.use_project_z = mod.use_negative_direction = True
    mod.use_positive_direction = False
    mod.offset = offset
    bm = evaluated(obj)
    check(all(abs((v.co-Vector((0,0,offset))).length-1.5)<.01 for v in bm.verts), 'projection')
    return bm


def decimate(ratio, level, mode):
    if mode:
        base = cube()
        bmesh.ops.subdivide_edges(base,edges=base.edges[:],cuts=3,use_grid_fill=True)
        obj = as_object(base)
        mod = obj.modifiers.new('Reduce','DECIMATE')
        mod.decimate_type = 'DISSOLVE' if mode==1 else 'UNSUBDIV'
        mod.iterations = int(level)-1
        bm = evaluated(obj)
        check(0<len(bm.faces)<96,'reduction')
        return bm
    obj = sphere(level,1.5)
    total = len(obj.data.polygons)
    mod = obj.modifiers.new('Collapse','DECIMATE')
    mod.decimate_type = 'COLLAPSE'
    mod.ratio = ratio
    bm = evaluated(obj)
    check(abs(len(bm.faces)-ratio*total)<=2, 'collapse count')
    return bm


def boolean(x, operation, _):
    a,b = as_object(cube()),as_object(cube())
    b.location = (x,-.6,.7)
    mod = a.modifiers.new('Exact','BOOLEAN')
    mod.object = b
    mod.operation = ('DIFFERENCE','UNION','INTERSECT')[int(operation)]
    mod.solver = 'EXACT'
    bm = evaluated(a)
    overlap = (2-x)*1.4*1.3
    expected = (8-overlap,16-overlap,overlap)[int(operation)]
    check(abs(bm.calc_volume()-expected)<1e-4, 'exact volume')
    return bm


operations = {14:triangulate,16:shrinkwrap,17:create,18:split,19:bisect,20:extrude,
              21:bevel,22:inset,23:subdivide,24:decimate,25:boolean}


def output(case, args):
    bm = operations[case](*args) if case<26 else modifier(case,args,cube,as_object,evaluated,check)
    try:
        bm.normal_update()
        closed = all(e.is_manifold for e in bm.edges)
        if case<26 and case not in (14,16) and not (case==20 and args[1]!=2):
            check(closed, 'open mesh')
        triangles = bm.calc_loop_triangles()
        check(triangles and (case>=26 or all(f.calc_area()>1e-8 for f in bm.faces)), 'empty or degenerate')
        bm.verts.index_update()
        print('BLAB',len(bm.verts),len(bm.edges),len(bm.faces),len(triangles),
              bm.calc_volume() if closed else -1)
        for v in bm.verts:
            print(*v.co)
        for e in bm.edges:
            print(*(v.index for v in e.verts))
        for tri in triangles:
            print(*(loop.vert.index for loop in tri))
        print('END',flush=True)
    finally:
        bm.free()


bpy.ops.wm.read_factory_settings(use_empty=True)
for line in sys.stdin:
    try:
        case,*args = line.split()
        output(int(case),list(map(float,args)))
    except Exception:
        traceback.print_exc()
        print('ERROR',flush=True)
    finally:
        for obj in list(bpy.context.scene.objects):
            mesh = obj.data
            bpy.data.objects.remove(obj,do_unlink=True)
            bpy.data.meshes.remove(mesh)

