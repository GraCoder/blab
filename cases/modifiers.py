"""Mesh inputs for BLab. The worker owns the temporary objects and their lifetime."""
import bpy
import bmesh
import math
from mathutils import Vector


def mesh(points, faces=(), edges=()):
    data = bpy.data.meshes.new('Control')
    data.from_pydata(points, edges, faces)
    data.update()
    obj = bpy.data.objects.new('Control', data)
    bpy.context.scene.collection.objects.link(obj)
    return obj


def grid(n, peak):
    points = [(i/n*2-1, j/n*2-1, peak if i==j==n//2 else 0)
              for j in range(n+1) for i in range(n+1)]
    faces = [(a,a+1,a+n+2,a+n+1) for a in range(n*(n+1)) if a%(n+1)!=n]
    # Close the underside so volume preservation has a well-defined reference.
    rim = list(range(n)) + [i*(n+1)+n for i in range(n)]
    rim += [len(points)-1-i for i in range(n)] + [i*(n+1) for i in range(n,0,-1)]
    base = len(points)
    points.extend((points[i][0],points[i][1],-.38) for i in rim)
    for i,v in enumerate(rim):
        j = (i+1)%len(rim)
        faces.append((v,base+i,base+j,rim[j]))
    faces.append(tuple(reversed(range(base,len(points)))))
    return mesh(points, faces)


def modifier(case, args, cube, as_object, evaluated, check):
    # Four parameter slots, followed by x,y,z,radius,parent for each control point.
    a,b,c,d = args[:4]
    controls = [args[i:i+5] for i in range(4,len(args),5)]
    points = [v[:3] for v in controls]
    quad = [(0,1,2,3)]
    if case==26:
        # Reference mesh for the C++ parity test only.
        points = [(x,y,j/12-1.5) for j in range(37)
                  for x,y in [(-.55,-.35),(.55,-.35),(.55,.35),(-.55,.35)]]
        faces = [(i,j,j+4,i+4) for i in range(144) for j in [i//4*4+(i+1)%4]]
        obj = mesh(points,faces+[(3,2,1,0),(144,145,146,147)])
        mod = obj.modifiers.new('Reference','SIMPLE_DEFORM')
        mod.deform_method = ('TWIST','BEND','TAPER','STRETCH')[int(b)]
        mod.deform_axis = 'Y' if b==1 else 'Z'
        mod.limits = ((c+1.5)/3,(d+1.5)/3)
        if b<2:
            mod.angle = a
        else:
            mod.factor = a
    elif case==27:
        obj = mesh([(0,-1,0),(1.4,-1,.5),(1.4,1,.5),(0,1,0)],quad)
        plane = mesh([])
        plane.location.x = -a
        mod = obj.modifiers.new('Plane','MIRROR')
        mod.mirror_object = plane
        mod.use_mirror_merge = True
        mod.merge_threshold = b
    elif case==28:
        obj = mesh([(x,y,z) for y in (-1,1) for x,z in [(-1,.55),(0,0),(1,.55)]],
                   [(0,1,4,3),(1,2,5,4)])
        mod = obj.modifiers.new('Shell','SOLIDIFY')
        mod.solidify_mode = ('EXTRUDE','NON_MANIFOLD')[int(b)]
        mod.thickness = a
        mod.offset = c
        mod.use_even_offset = True
    elif case==29:
        obj = mesh(points,edges=[(i-1,i) for i in range(1,len(points))])
        mod = obj.modifiers.new('Lathe','SCREW')
        mod.steps = int(b)
        mod.iterations = int(c) if a else 1
        mod.screw_offset = a
        mod.angle = math.tau
    elif case==30:
        obj = mesh([(x,y,0) for start in (-1.25,a) for x,y in
                    [(start,-1),(start+1.25,-1),(start+1.25,1),(start,1)]],quad+[(4,5,6,7)])
        mod = obj.modifiers.new('Seam','WELD')
        mod.mode = ('ALL','CONNECTED')[int(c)]
        mod.merge_threshold = b
    elif case==31:
        obj = mesh(points,[(0,2,3,1),(4,5,7,6),(0,1,5,4),(2,6,7,3),(0,4,6,2),(1,3,7,5)])
        mod = obj.modifiers.new('Cage','SUBSURF')
        mod.levels = int(a)
        mod.subdivision_type = ('CATMULL_CLARK','SIMPLE')[int(b)]
    elif case==32:
        obj = mesh(points,edges=[(int(v[4]),i) for i,v in enumerate(controls) if i])
        mod = obj.modifiers.new('Branch','SKIN')
        mod.branch_smoothing = a
        layer = obj.data.skin_vertices[0].data
        for i,v in enumerate(controls):
            layer[i].radius = (v[3],v[3])
            layer[i].use_root = i==0
        if b:
            obj.modifiers.new('Finish','SUBSURF').levels = int(b)
    elif case==33:
        # Identical input and pass count, with separate meshes for the two solvers.
        result = bmesh.new()
        for i,kind in enumerate(('SMOOTH','LAPLACIANSMOOTH')):
            obj = grid(8,a)
            mod = obj.modifiers.new('Filter',kind)
            mod.iterations = int(b)
            if i:
                mod.lambda_factor = c
                mod.use_volume_preserve = bool(d)
            else:
                mod.factor = c
            part = evaluated(obj)
            for v in part.verts:
                v.co = v.co*.8 + Vector((1.8*i-.9,0,0))
            data = bpy.data.meshes.new('Filtered')
            part.to_mesh(data)
            result.from_mesh(data)
            bpy.data.meshes.remove(data)
            part.free()
        check(len(result.faces)==194 and all(e.is_manifold for e in result.edges),'filter topology')
        return result
    elif case==34:
        base = bmesh.new()
        for x in (-a/2,a/2):
            verts = bmesh.ops.create_icosphere(base,subdivisions=3,radius=.8)['verts']
            bmesh.ops.translate(base,verts=verts,vec=(x,0,0))
        obj = as_object(base)
        mod = obj.modifiers.new('Voxel','REMESH')
        mod.mode = 'VOXEL'
        mod.voxel_size = b
        mod.adaptivity = c
    elif case==35:
        obj = as_object(cube())
        mod = obj.modifiers.new('Struts','WIREFRAME')
        mod.thickness = a
        mod.offset = b
        mod.use_replace = bool(c)
    elif case==36:
        base = cube()
        for v in base.verts:
            v.co *= .375
            v.co -= Vector((a,0,d))*(b-1)/2
        obj = as_object(base)
        mod = obj.modifiers.new('Copies','ARRAY')
        mod.use_relative_offset = False
        mod.use_constant_offset = True
        mod.constant_offset_displace = (a,0,d)
        mod.count = int(b)
        mod.use_merge_vertices = bool(c)
        mod.merge_threshold = .035
    elif case==37:
        angle = math.radians(a)
        obj = mesh([(x,y,z) for y in (-1,1) for x,z in [(-1.3,0),(0,0),
                   (1.3*math.cos(angle),1.3*math.sin(angle))]],[(0,1,4,3),(1,2,5,4)])
        mod = obj.modifiers.new('Hinge','EDGE_SPLIT')
        mod.split_angle = math.radians(b)
        mod.use_edge_sharp = False
    elif case==38:
        base = cube()
        bmesh.ops.subdivide_edges(base,edges=base.edges[:],cuts=7,use_grid_fill=True)
        obj = as_object(base)
        center = mesh([])
        center.location = points[0]
        mod = obj.modifiers.new('Field','CAST')
        mod.object = center
        mod.radius = a
        mod.size = 1.15
        mod.use_radius_as_size = False
        mod.factor = b
        mod.cast_type = ('SPHERE','CYLINDER','CUBOID')[int(c)]
    else:
        raise ValueError(case)
    bm = evaluated(obj)
    if case==27:
        check(len(bm.verts) in (6,8) and len(bm.faces)==2,'mirror seam')
    elif case==28:
        check(len(bm.faces)>=8,'shell sides')
    elif case==29:
        check(len(bm.faces)==(len(points)-1)*int(b)*(int(c) if a else 1),'screw steps')
    elif case==30:
        check(len(bm.verts)==(6 if not c and a<b else 8) or abs(a-b)<1e-5,'weld distance')
    elif case==31:
        check(len(bm.faces)==6*4**int(a),'subdivision level')
    elif case==32:
        check(len(bm.faces)>len(points),'skin')
    elif case==35:
        check(len(bm.faces)>6,'wireframe')
    elif case==36:
        check(len(bm.faces)==6*int(b) or c,'array count')
    elif case==37:
        check(len(bm.verts) in (6,8),'hinge')
        if len(bm.verts)==8:
            bm.normal_update()
            for f in bm.faces:
                for v in f.verts:
                    v.co += f.normal*c
    elif case==38:
        check(len(bm.faces)==384,'cast topology')
    return bm
