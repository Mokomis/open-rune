"""Validate Rune's model format against native evidence and UE Viewer.

Format reference: UEViewer/Unreal/GameSpecific/UnMeshRune.cpp at
a0bfb468d42be831b126632fd8a0ae6b3614f981 (MIT, Konstantin Nosov).
This diagnostic does not implement gameplay or render animated geometry.
"""
import json, math, pathlib, struct
from inventory import Reader, ROOT, OUT

table=json.loads((OUT/'players.ums.json').read_text())
obj=next(e for e in table['exports'] if e['type']=='SkelModel' and e['name']=='Ragnar')
all_data=(ROOT/'Meshes/players.ums').read_bytes()
r=Reader(all_data[obj['offset']:obj['offset']+obj['size']])
def unpack(fmt): return struct.unpack('<'+fmt,r.read(struct.calcsize('<'+fmt)))
def name(): return table['names'][r.index()]
def count():
    n=r.index()
    assert 0<=n<=10000000,n
    return n
def fbox():return dict(min=unpack('3f'),max=unpack('3f'),valid=unpack('B')[0])
def bytearray():return r.read(count())
assert name()=='None'
box=fbox(); sphere=unpack('4f')
num_meshes,num_joints,num_frames,num_sequences,num_skins,root_joint=unpack('6i')
meshes=[]
for _ in range(count()):
    nv,nt=unpack('2i')
    triangles=[unpack('3h6BB') for _ in range(count())]
    vertices=[unpack('6f2if') for _ in range(count())]
    dec_count=unpack('i')[0]; dec=bytearray()
    skins=[dict(flags=unpack('I')[0],name=name()) for _ in range(16)]
    assert len(triangles)==nt and len(vertices)==nv
    assert all(0<=v<nv for t in triangles for v in t[:3])
    assert all(0<=v[6]<num_joints and (v[8]==1 or 0<=v[7]<num_joints) for v in vertices)
    meshes.append(dict(vertices=vertices,triangles=triangles,dec_count=dec_count,skins=skins))
joints=[]
for _ in range(count()):
    parent,*children=unpack('5i')
    jname=name();group,flags=unpack('2i'); rot=unpack('3i');planes=unpack('24f')
    assert -1<=parent<num_joints
    joints.append(dict(name=jname,parent=parent,children=children,group=group,flags=flags,base_rotation=rot))
sequences=[]
for _ in range(count()):
    sname,group=name(),name();start,frames=unpack('2i')
    notifications=[dict(time=unpack('f')[0],function=name()) for _ in range(count())]
    rate=unpack('f')[0];data=bytearray()
    sequences.append(dict(name=sname,group=group,start=start,frames=frames,rate=rate,notifications=notifications,data=data))
frame_table_count=count()
for _ in range(frame_table_count):
    sid=unpack('h')[0];event=name();bounds=fbox();n=count()
    for _ in range(n):unpack('3f3i4fB')
    assert 0<=sid<num_sequences
pos_offset=unpack('3f');rot_offset=unpack('3i')
assert r.pos==len(r.data),(r.pos,len(r.data))
assert (len(meshes),len(joints),frame_table_count,len(sequences))==(num_meshes,num_joints,num_frames,num_sequences)

def decode(seq, keep_frames=False):
    """Decode all frames as in native USkelModel::DecodeFrame; retain first pose."""
    a=Reader(seq['data']); first=[]; poses=[]
    def short():return struct.unpack('<h',a.read(2))[0]
    for frame in range(seq['frames']):
        frame_pose=[]
        for joint in range(num_joints):
            bits=a.read(1)[0]; pos=[0.,0.,0.];scale=[1.,1.,1.];rot=[0,0,0]
            for i,flag in enumerate([1,2,4]):
                if bits&flag:pos[i]=short()/256.
            if bits&8:scale[0],scale[2]=short()/256.,short()/256.
            if bits&16:scale[1]=short()/256.
            for i,flag in enumerate([32,64,128]):
                if bits&flag:rot[i]=short()
            assert all(math.isfinite(x) for x in pos+scale)
            pose=dict(position=pos,rotation=rot,scale=scale)
            if frame==0:first.append(pose)
            if keep_frames:frame_pose.append(pose)
        if keep_frames:poses.append(frame_pose)
    assert a.pos==len(a.data),(seq['name'],a.pos,len(a.data))
    return poses if keep_frames else first

first_poses={}
for seq in sequences:
    pose=decode(seq)
    if seq['name']=='baseframe':first_poses[seq['name']]=pose
summary=dict(object_name='Ragnar',object_bytes=obj['size'],consumed_bytes=r.pos,
             num_meshes=num_meshes,num_joints=num_joints,num_frames=num_frames,num_sequences=num_sequences,
             num_skins=num_skins,root_joint=root_joint,position_offset=pos_offset,rotation_offset=rot_offset,
             meshes=[dict(vertex_count=len(m['vertices']),triangle_count=len(m['triangles']),skins=m['skins']) for m in meshes],
             joints=joints,base_pose=first_poses,
             sequences=[{k:v for k,v in s.items() if k!='data'}|dict(compressed_bytes=len(s['data'])) for s in sequences],
             validation=dict(object_boundary_exact=True,header_counts_match=True,triangle_indices_in_range=True,
                             weighted_joint_indices_in_range=True,all_animation_streams_consumed_exactly=True),
             limitations=['No runtime behavior comparison.','No rendered animation or gameplay.','No texture decoding.'])
(OUT/'ragnar-model.json').write_text(json.dumps(summary,indent=2))
print('Ragnar:',num_meshes,'meshes;',num_joints,'joints;',num_sequences,'sequences;',num_frames,'frame-table entries')
print('Object boundary and every compressed animation stream validated exactly.')
print('First mesh:',len(meshes[0]['vertices']),'vertices;',len(meshes[0]['triangles']),'triangles')
