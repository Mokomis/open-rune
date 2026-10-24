"""Diagnostic untextured model preview; coordinate conversion references UE Viewer (MIT).

Euler conversion is adapted from Konstantin Nosov's UE Viewer, copyright 2022.
The accompanying third-party license is retained in the recovery archive.
"""
import math, os, pathlib
import numpy as np
from PIL import Image, ImageDraw
from read_ragnar import ROOT, meshes, joints, sequences, decode

DEST=pathlib.Path(os.environ.get('RUNE_OUTPUT_DIR', ROOT / 'analysis/previews'))
DEST.mkdir(parents=True,exist_ok=True)
def matrix(rot):
    pitch,yaw,roll=rot
    yaw,pitch,roll=yaw*math.pi/32768,-pitch*math.pi/32768,-roll*math.pi/32768
    sz,cz=math.sin(yaw/2),math.cos(yaw/2)
    sy,cy=math.sin(pitch/2),math.cos(pitch/2)
    sx,cx=math.sin(roll/2),math.cos(roll/2)
    x,y,z,w=cx*sy*sz-sx*cy*cz,-cx*sy*cz-sx*cy*sz,sx*sy*cz-cx*cy*sz,cx*cy*cz+sx*sy*sz
    return np.array([[1-2*y*y-2*z*z,2*x*y-2*z*w,2*x*z+2*y*w],
                     [2*x*y+2*z*w,1-2*x*x-2*z*z,2*y*z-2*x*w],
                     [2*x*z-2*y*w,2*y*z+2*x*w,1-2*x*x-2*y*y]])
def skin(pose):
    rotations=[];origins=[]
    for i,(j,p) in enumerate(zip(joints,pose)):
        rot=matrix(p['rotation']).T;pos=np.array(p['position'])
        if i==0:rot=rot.T
        else:
            parent=j['parent'];assert 0<=parent<i
            pos=rotations[parent]@pos+origins[parent]
            rot=rotations[parent]@rot
        rotations.append(rot@np.diag(p['scale']));origins.append(pos)
    result=[]
    for v in meshes[0]['vertices']:
        p1,p2=np.array(v[:3]),np.array(v[3:6]);j1,j2,w=v[6:]
        p=(rotations[j1]@p1+origins[j1])*w
        if w!=1:p+=(rotations[j2]@p2+origins[j2])*(1-w)
        result.append(p)
    return np.array(result)
seq=next(s for s in sequences if s['name']=='walkforward7')
poses=decode(seq,keep_frames=True)
all_points=[skin(p) for p in poses]
base_seq=next(s for s in sequences if s['name']=='baseframe')
base=skin(decode(base_seq))
with (DEST/'ragnar-base-pose.obj').open('w') as f:
    f.write('# Diagnostic Rune Ragnar base pose, mesh variant 0; no materials.\n')
    for p in base:f.write('v '+' '.join(f'{v:.6f}' for v in p)+'\n')
    for t in meshes[0]['triangles']:f.write('f '+' '.join(str(v+1) for v in t[:3])+'\n')
# Y is model-up; use a fixed three-quarter view.
angle=.45;c,s=math.cos(angle),math.sin(angle)
camera=np.array([[c,0,s],[0,1,0],[-s,0,c]])
projected=[points@camera.T for points in all_points]
stack=np.concatenate(projected);mn=stack.min(axis=0);mx=stack.max(axis=0)
scale=min(410/(mx[0]-mn[0]),420/(mx[1]-mn[1]));cx=(mn[0]+mx[0])/2
frames=[]
for points in projected:
    im=Image.new('RGB',(600,600),(20,25,34));draw=ImageDraw.Draw(im)
    draw.text((24,20),'RUNE CLASSIC / RAGNAR',(233,237,242))
    draw.text((24,43),'Decoded walk animation - untextured diagnostic',(155,172,190))
    faces=sorted(meshes[0]['triangles'],key=lambda t:sum(points[i,2] for i in t[:3]))
    for t in faces:
        ids=t[:3];vertices=points[list(ids)];normal=np.cross(vertices[1]-vertices[0],vertices[2]-vertices[0])
        normal/=max(np.linalg.norm(normal),1e-12)
        shade=.4+.6*abs(float(normal@np.array([.3,.4,.866])))
        color=tuple(int(k*shade) for k in (125,178,211))
        poly=[(300+(points[i,0]-cx)*scale,530-(points[i,1]-mn[1])*scale) for i in ids]
        draw.polygon(poly,fill=color)
    draw.text((24,565),'38 joints / mesh 0 / geometry and animation recovered',(155,172,190))
    frames.append(im)
frames[0].save(DEST/'ragnar-preview.png')
frames[0].save(DEST/'ragnar-walk.gif',save_all=True,append_images=frames[1:],duration=85,loop=0)
print('Wrote diagnostic base-pose OBJ, PNG and 12-frame walk GIF.')
