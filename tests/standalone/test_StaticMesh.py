import math
import struct
import unittest

from standalone.assets import mesh
from standalone.assets.sections import parse


class Store:
    def __init__(self, resources):
        self.resources = resources

    def exists(self, key):
        return key.lower() in self.resources

    def read(self, key):
        return self.resources[key.lower()]

    def section(self, key):
        return parse(self.read(key))


class Scene:
    def __init__(self):
        self.meshes = []
        self.additive = []
        self.solid = []

    def add(self, vertices, indices, texture, color, *, additive=False, solid=True):
        self.solid.append(solid)
        self.meshes.append((list(vertices), list(indices), texture, color))
        self.additive.append(additive)
        return len(self.meshes)-1


def container(*entries):
    data = bytearray(b'eN\xa1B')
    table = bytearray()
    for name, stream in entries:
        data.extend(stream)
        data.extend(bytes(-len(stream) % 4))
        name = name.encode()
        table.extend(struct.pack('<I16xI', len(stream), len(name)) + name + bytes(-len(name) % 4))
    return bytes(data + table + struct.pack('<I', len(table)))


def index_stream(indices, groups, wide=False):
    return (struct.pack('<64sII', b'list32' if wide else b'list', len(indices), len(groups))
            + struct.pack(f'<{len(indices)}' + ('I' if wide else 'H'), *indices)
            + b''.join(struct.pack('<4I', *group) for group in groups))


BASIS = '1 0 0 0 1 0 0 0 1 '


def node(name, transform, children=''):
    return f'<node><identifier>{name}</identifier><transform>{transform}</transform>{children}</node>'


def geometry(nodes, groups, vk='tri.vertices', world=False):
    return (f'<renderSet><treatAsWorldSpaceObject>{str(world).lower()}</treatAsWorldSpaceObject>'
            + ''.join(f'<node>{name}</node>' for name in nodes)
            + f'<geometry><vertices>{vk}</vertices><primitive>tri.indices</primitive>{groups}</geometry></renderSet>')


def group(index, identifier, properties):
    return (f'<primitiveGroup>{index}<material><identifier>{identifier}</identifier>'
            f'{properties}</material></primitiveGroup>')


def diffuse(path):
    return f'<property>diffuseMap<Texture>{path}</Texture></property>'


class StaticMeshTests(unittest.TestCase):
    def test_model_dye_absolute_indices_and_nested_rigid_placement(self):
        rows = [(float(x), 1., 2., 0., 0., 1., (x+1)/8., .5) for x in range(6)]
        vb = struct.pack('<64sI', b'xyznuv', 6) + b''.join(struct.pack('<8f', *r) for r in rows)
        ib = index_stream((0, 1, 2, 5, 3, 4), ((0, 1, 0, 3), (3, 1, 3, 3)), True)
        tags = group(1, 'arrow', diffuse('test/yield.tga')) + group(0, 'barrier', '<collisionFlags>2</collisionFlags>')
        skeleton = node('root','0 0 -1 0 1 0 1 0 0 10 1 -3',node('panel', BASIS+'2 0 0'))
        visual = '<visual>'+skeleton+geometry(['panel'], tags)+'</visual>'
        model = ('<model><nodelessVisual>test/board</nodelessVisual><dye><matter>Sign</matter>'
                 '<replaces>Arrow</replaces><tint><name>Left</name><material>' + diffuse('test/Left.TGA')
                 + '</material></tint></dye></model>')
        store = Store({'test/board.model': model.encode(), 'test/board.visual': visual.encode(),
                       'test/board.primitives': container(('tri.vertices', vb), ('tri.indices', ib)),
                       'test/left.dds': b''})
        scene = Scene()
        placed = mesh.load(store, scene, 'test/board.model', dyes={'sign':'left'})
        self.assertEqual(scene.meshes[0], (rows[3:], [2,0,1], 'test/left.dds', 0xffffffff))
        self.assertEqual(scene.meshes[1], (rows[:3], [0,1,2], '', 0))
        m = (0,0,-1, 0,1,0, 1,0,0, 10,1,-5)
        self.assertEqual(placed, [(0, m), (1, m)])

    def test_skin_uses_three_palette_register_offsets_and_weight_remainder(self):
        normal = 723 | ((-723 & 2047) << 11)
        vb = (struct.pack('<64sI', b'xyznuviiiww', 3)
              + b''.join(struct.pack('<3fI2f5B', x,2,3,normal,.25,.75,6,0,3,63,128) for x in (1,2,3)))
        ib = index_stream((0,1,2), ((0,1,0,3),))
        # .visual is a real logical stream suffix on multi-palette actors, not a second document.
        tree = (node('A',BASIS+'0 4 0') + node('B',BASIS+'0 0 0') + node('C','2 0 0 0 1 0 0 0 -1 0 0 5'))
        rs = geometry(['A','B','C'], group(0,'skin',''), 'body.visual', True)
        store = Store({'pilot.visual': ('<visual>'+tree+rs+'</visual>').encode(),
                       'pilot.primitives': container(('body.visual',vb),('tri.indices',ib))})
        scene = Scene()
        placed = mesh.load(store,scene,'pilot.visual',node_transforms={'B':(1,0,0,0,1,0,0,0,1,7,0,0)})
        v = scene.meshes[0][0][0]
        for got, want in zip(v[:3], ((2*63+128+8*64)/255., (2*63+6*128+2*64)/255., (2*63+3*192)/255.)):
            self.assertAlmostEqual(got,want)
        x = (.5*63+192)/255
        self.assertAlmostEqual(v[3], x/math.hypot(x,1))
        self.assertAlmostEqual(v[4], -1/math.hypot(x,1))
        self.assertEqual(v[5:], (0,.25,.75))
        self.assertEqual(placed, [(0,mesh.IDENTITY)])

    def test_additive_energy_layer_emits_detail_not_opaque_black_base(self):
        vb = struct.pack('<64sI', b'xyznuv', 3) + struct.pack('<8f', 0,0,1,0,1,0,.25,.75)*3
        props = ('<fx>shaders/std_effects/lightonly_uvtransform_add.fx</fx>' + diffuse('vfx/base.tga')
                 + '<property>otherMap<Texture>vfx/emitter.tga</Texture></property>'
                 + '<property>uTransform<Vector4>4 0 3 0</Vector4></property>')
        rs = geometry([],group(0,'energy',props))
        ib = index_stream((0,1,2),((0,1,0,3),))
        store = Store({'energy.visual': ('<visual>'+rs+'</visual>').encode(),
                       'energy.primitives': container(('tri.vertices',vb),('tri.indices',ib)),
                       'vfx/emitter.dds': b'', 'vfx/base.dds': b''})
        scene = Scene()
        mesh.load(store, scene, 'energy.visual')
        self.assertEqual(scene.meshes[0][0][0][6:], (1.,.75))
        self.assertEqual(scene.meshes[0][2], 'vfx/emitter.dds')
        self.assertTrue(scene.additive[0])

    def test_separate_bsp_is_not_transformed_by_its_render_nodes(self):
        vb = struct.pack('<64sI', b'xyznuv', 3) + struct.pack('<8f', 0,0,1,0,1,0,.25,.75)*3
        ib = index_stream((0,1,2),((0,1,0,3),))
        scene = Scene()
        rs = geometry(['root'],group(0,'panel',''))
        vis = ('<visual>'+node('root',BASIS+'50 0 0')+rs+'</visual>').encode()
        face = struct.pack('<9fI',2,3,4, 2,3,5, 3,3,4, 0)
        bsp = struct.pack('<4sIII',b'BSP\0',1,1,1)+face+struct.pack('<B4fHH',0xa0,1,0,0,0,1,0)
        def store(b):
            prim = container(('tri.vertices',vb),('tri.indices',ib),('bsp2',b),
                             ('bsp2_materials',b'<root><id>panel</id></root>'))
            return Store({'panel.visual':vis,'panel.primitives':prim})
        groups = mesh.load(store(bsp),scene,'panel.visual')
        self.assertEqual(scene.solid,[False,True])
        self.assertEqual(groups[0][1][9:],(50,0,0))
        self.assertEqual(groups[1],(1,mesh.IDENTITY))
        verts, inds, texture, color = scene.meshes[1]
        self.assertEqual((texture,color),('',0))
        self.assertEqual([verts[i][:3] for i in inds],[(2,3,4),(2,3,5),(3,3,4)])
        # A declared empty tree deliberately suppresses collision, unlike a missing BSP.
        empty = struct.pack('<4sIIIB4fH',b'BSP\0',0,1,0,0xa0,1,0,0,0,0)
        zero = Scene()
        mesh.load(store(empty),zero,'panel.visual')
        self.assertEqual(zero.solid,[False])
        for invalid in (bsp[:-1],bsp[:-2]+b'\x04\0',bsp[:52]+struct.pack('<I',1)+bsp[56:]):
            with self.subTest(bsp=invalid), self.assertRaises(mesh.MeshError):
                mesh.load(store(invalid),Scene(),'panel.visual')

    def test_rejects_group_index_bleed_and_truncated_morph(self):
        vb = struct.pack('<64sI', b'xyznuv', 4) + struct.pack('<8f', 0,0,0,0,1,0,.5,.5)*4
        valid_indices = (1,2,3)
        for name, stream, indices, message in (
            ('tri.vertices', vb, (0,2,3), 'index outside its material group'),
            ('tri.mvertices', vb + struct.pack('<II64sII',0x100,1,b'turn',0,1), valid_indices, 'invalid morph delta count'),
            ('tri.vertices', vb + b'x', valid_indices, 'stride does not match'),
        ):
            with self.subTest(stream=name, error=message):
                rs = geometry([],group(0,'prop',''),name)
                scene = Scene()
                store = Store({'bad.visual': ('<visual>'+rs+'</visual>').encode(),
                               'bad.primitives':container((name,stream),('tri.indices',index_stream(indices,((0,1,1,3),))))})
                with self.assertRaisesRegex(mesh.MeshError, message):
                    mesh.load(store,scene,'bad.visual')
                self.assertEqual(scene.meshes, [])
