# Test Blender : plan 2 de Mentalist (contrechamp du plateau tele) avec un vrai modele humain MakeHuman (CC0)
# Usage : /opt/blender_test/venv/bin/python plan02_blender.py SORTIE_DOSSIER LARGEUR HAUTEUR IMAGE_DEBUT IMAGE_FIN ECHANTILLONS
import bpy,bmesh,json,math,sys,os,time,numpy as np
from mathutils import Vector,Matrix,Quaternion,Euler
OUT,W,H,F0,F1,SPP=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]),int(sys.argv[6])
D='/home/user/makehumancommunity/makehuman/makehuman/data'
bpy.ops.wm.read_factory_settings(use_empty=True)
sc=bpy.context.scene
# ------------------------------------------------------------ le corps (MakeHuman, homme ~30 ans)
verts=[];faces=[];g=None
for l in open(D+'/3dobjs/base.obj'):
    if l.startswith('v '):verts.append([float(x) for x in l.split()[1:4]])
    elif l.startswith('g '):g=l.split()[1]
    elif l.startswith('f ') and g=='body':faces.append([int(t.split('/')[0])-1 for t in l.split()[1:]])
Vb=np.array(verts)
def tgt(n,w=1.):
    for l in open(D+'/targets/'+n):
        if l[0]=='#' or not l.strip():continue
        a=l.split();Vb[int(a[0])]+=w*np.array([float(x) for x in a[1:4]])
tgt('macrodetails/caucasian-male-young.target');tgt('macrodetails/universal-male-young-averagemuscle-averageweight.target')
tgt('macrodetails/height/male-young-averagemuscle-averageweight-maxheight.target',.35);tgt('torso/torso-muscle-pectoral-decr.target',.6);tgt('macrodetails/universal-male-young-maxmuscle-averageweight.target',.45);tgt('macrodetails/universal-male-young-averagemuscle-maxweight.target',.25)
conv=lambda p:Vector((p[0]*.1,-p[2]*.1,p[1]*.1))
skel=json.load(open(D+'/rigs/default.mhskel'));J={k:conv(Vb[v].mean(0)) for k,v in skel['joints'].items()}
WG=json.load(open(D+'/rigs/default_weights.mhw'))['weights']
used=sorted({i for f in faces for i in f});remap={o:n for n,o in enumerate(used)}
P=[conv(Vb[i]) for i in used];F=[[remap[i] for i in f] for f in faces]
def mkobj(name,P,F,mat=None):
    me=bpy.data.meshes.new(name);me.from_pydata([tuple(p) for p in P],[],F);me.update()
    for p in me.polygons:p.use_smooth=True
    ob=bpy.data.objects.new(name,me);sc.collection.objects.link(ob)
    if mat:ob.data.materials.append(mat)
    return ob
# poids dominants par sommet (pour decouper les vetements)
dom=np.full(len(used),'',object);dw=np.zeros(len(used))
for b,lst in WG.items():
    for i,w in lst:
        if i in remap and w>dw[remap[i]]:dw[remap[i]]=w;dom[remap[i]]=b
Pn=np.array([tuple(p) for p in P])
# ------------------------------------------------------------ materiaux (tout est sombre : silhouettes en contre-jour)
def mat(name,col,rough=.6,sheen=0,spec=.3,emit=0):
    m=bpy.data.materials.new(name);m.use_nodes=True;b=m.node_tree.nodes['Principled BSDF']
    b.inputs['Base Color'].default_value=(*col,1);b.inputs['Roughness'].default_value=rough
    b.inputs['Specular IOR Level'].default_value=spec
    if sheen:b.inputs['Sheen Weight'].default_value=sheen;b.inputs['Sheen Roughness'].default_value=.4
    if emit:b.inputs['Emission Color'].default_value=(*col,1);b.inputs['Emission Strength'].default_value=emit
    return m
M_skin=mat('peau',(.025,.022,.02),.5,spec=.15);M_suit=mat('costume',(.018,.018,.02),.8,sheen=.35,spec=.08)
M_vest=mat('gilet',(.03,.03,.033),.7,sheen=.3,spec=.1);M_shirt=mat('chemise',(.3,.3,.3),.55)
M_shoe=mat('cuir',(.01,.01,.01),.25,spec=.6);M_hair=mat('cheveux',(.012,.011,.01),.45,sheen=.5)
M_chair=mat('fauteuil',(.02,.02,.022),.55,sheen=.2,spec=.2);M_floor=mat('sol',(.02,.02,.022),.25,spec=.5)
M_metal=mat('metal',(.05,.05,.05),.35,spec=.7);M_wall=mat('mur',(.06,.06,.065),.8)
body=mkobj('corps',P,F,M_skin)
def region(name,test,off,m,keep_open=None):
    sel=[k for k,f in enumerate(F) if all(test(i) for i in f) and (keep_open is None or not keep_open(f))]
    vs=sorted({i for k in sel for i in F[k]});rm={o:n for n,o in enumerate(vs)}
    ob=mkobj(name,[P[i] for i in vs],[[rm[i] for i in F[k]] for k in sel],m);ob['src']=vs;ob['off']=off;return ob
z=lambda i:Pn[i][2];x=lambda i:Pn[i][0];y=lambda i:Pn[i][1]
zc=J['pelvis.L____head'][2] if 'pelvis.L____head' in J else .95;zneck=J['neck01____head'][2];zsh=J['upperarm01.L____head'][2]
torso=lambda i:dom[i].startswith(('spine','clavicle','shoulder','breast','pelvis','neck01'))
arm=lambda i:dom[i].startswith(('upperarm','lowerarm01','lowerarm02'))
leg=lambda i:dom[i].startswith(('upperleg','lowerleg','pelvis'))
# veste : buste + bras + basques sur les hanches ; ouverture en V devant (on y voit le gilet et la chemise)
vopen=lambda f:all(y(i)<-.04 and abs(x(i))<.02+.16*max(0,(z(i)-(zneck-.42))/.42)**1.3 and z(i)>zneck-.46 for i in f)
jacket=region('veste',lambda i:(torso(i) and z(i)<zneck-.035) or (arm(i) and not dom[i].startswith('lowerarm02')) or (leg(i) and z(i)>zc-.2 and dom[i].startswith(('pelvis','upperleg01'))),.04,M_suit,vopen)
vest=region('gilet',lambda i:torso(i) and z(i)<zneck-.05 and z(i)>zc-.06,.024,M_vest,lambda f:all(y(i)<-.04 and abs(x(i))<.012+.09*max(0,(z(i)-(zneck-.25))/.25) and z(i)>zneck-.26 for i in f))
shirt=region('chemise',lambda i:(torso(i) and z(i)<zneck+.02 and z(i)>zneck-.30) or (dom[i]=='neck01' and z(i)<zneck+.045) or dom[i].startswith('lowerarm02') and False,.007,M_shirt)
trou=region('pantalon',lambda i:leg(i) and z(i)>.1 and not (dom[i].startswith('pelvis') and z(i)>zc+.05),.03,M_suit)
shoes=region('chaussures',lambda i:dom[i].startswith(('foot','toe')) or (dom[i].startswith('lowerleg02') and z(i)<.12),.009,M_shoe)
hair=region('cheveux',lambda i:dom[i]=='head' and (z(i)>J['head____head'][2]+.085 or (y(i)>.01 and z(i)>J['head____head'][2]+.02)),.011,M_hair)
CLO=[jacket,vest,shirt,trou,shoes,hair]
# ------------------------------------------------------------ squelette
ad=bpy.data.armatures.new('rig');rig=bpy.data.objects.new('rig',ad);sc.collection.objects.link(rig)
bpy.context.view_layer.objects.active=rig;bpy.ops.object.mode_set(mode='EDIT')
for n,b in skel['bones'].items():
    e=ad.edit_bones.new(n);e.head=J[b['head']];e.tail=J[b['tail']]
    if (e.tail-e.head).length<1e-4:e.tail=e.head+Vector((0,0,.01))
for n,b in skel['bones'].items():
    if b['parent']:ad.edit_bones[n].parent=ad.edit_bones[b['parent']]
bpy.ops.object.mode_set(mode='OBJECT')
def skin(ob,src=None):
    vg={}
    for b,lst in WG.items():
        g_=ob.vertex_groups.new(name=b);vg[b]=g_
    inv={o:n for n,o in enumerate(src)} if src is not None else None
    for b,lst in WG.items():
        for i,w in lst:
            if i in remap:
                j=remap[i]
                if inv is not None:
                    if j not in inv:continue
                    j=inv[j]
                vg[b].add([j],w,'REPLACE')
    m=ob.modifiers.new('arm','ARMATURE');m.object=rig
skin(body)
for ob in CLO:
    skin(ob,list(ob['src']));d=ob.modifiers.new('ep','DISPLACE');d.direction='NORMAL';d.strength=ob['off'];d.mid_level=0
    if ob.name in ('veste','gilet','pantalon'):sm_=ob.modifiers.new('drape','SMOOTH');sm_.factor=1.0;sm_.iterations=14 if ob.name!='gilet' else 8
    s=ob.modifiers.new('sol','SOLIDIFY');s.thickness=.006;s.offset=1
for ob in [body]+CLO:
    sm=ob.modifiers.new('lisse','SUBSURF');sm.levels=1;sm.render_levels=1
pad=jacket.vertex_groups.new(name='epaulettes')
for i_,v_ in enumerate(jacket.data.vertices):
    w_=0
    for g_ in v_.groups:
        nm=jacket.vertex_groups[g_.group].name
        if nm.startswith(('shoulder01','clavicle')):w_+=g_.weight
    if w_>0:pad.add([i_],min(1,w_*1.4),'REPLACE')
d2=jacket.modifiers.new('epaulettes','DISPLACE');d2.direction='NORMAL';d2.strength=.035;d2.mid_level=0;d2.vertex_group='epaulettes'
for k_ in ('drape','sol','lisse'):
    jacket.modifiers.move(jacket.modifiers.find(k_),len(jacket.modifiers)-1)
hair.modifiers['ep'].texture=bpy.data.textures.new('boucles','CLOUDS');hair.modifiers['ep'].texture.noise_scale=.02;hair.modifiers['ep'].strength=.022;hair.modifiers['ep'].mid_level=.3
# ------------------------------------------------------------ pose assise (dos contre le dossier, bras sur les accoudoirs)
pb=rig.pose.bones
def rot(bone,axis,ang):
    b=pb[bone];b.rotation_mode='QUATERNION';M3=b.bone.matrix_local.to_3x3()
    q=Quaternion(axis,math.radians(ang));b.rotation_quaternion=(M3.inverted()@q.to_matrix()@M3).to_quaternion()@b.rotation_quaternion
X=Vector((1,0,0));Y=Vector((0,1,0));Zv=Vector((0,0,1))
def aim(n,target):
    bpy.context.view_layer.update();b=pb[n];h=b.head.copy();cur=(b.tail-h).normalized();des=(Vector(target)-h).normalized()
    R=cur.rotation_difference(des).to_matrix().to_4x4();b.matrix=Matrix.Translation(h)@R@Matrix.Translation(-h)@b.matrix
for s_,sg in (('L',1),('R',-1)):
    hp=J['upperleg01.%s____head'%s_]
    aim('upperleg01.'+s_,hp+Vector((.03*sg,-.46,.03)));aim('upperleg02.'+s_,hp+Vector((.035*sg,-.5,.02)))
    kn=pb['lowerleg01.'+s_].head.copy();aim('lowerleg01.'+s_,kn+Vector((.01*sg,-.06,-.5)));aim('lowerleg02.'+s_,kn+Vector((.012*sg,-.07,-.55)))
    bpy.context.view_layer.update();an=pb['foot.'+s_].head.copy();aim('foot.'+s_,an+Vector((.01*sg,-.2,-.06)))
    sh=pb['upperarm01.'+s_].head.copy();aim('upperarm01.'+s_,sh+Vector((.1*sg,.04,-.3)));aim('upperarm02.'+s_,sh+Vector((.11*sg,.045,-.32)))
    bpy.context.view_layer.update();el=pb['lowerarm01.'+s_].head.copy();aim('lowerarm01.'+s_,el+Vector((.06*sg,-.27,-.09)));aim('lowerarm02.'+s_,el+Vector((.065*sg,-.29,-.095)))
    bpy.context.view_layer.update();wr=pb['wrist.'+s_].head.copy();aim('wrist.'+s_,wr+Vector((.01*sg,-.12,-.03)))
rot('spine05',X,-4);rot('spine03',X,-6);rot('neck01',X,6);rot('head',X,4)
# on pose le bassin sur l'assise : la scene est construite autour du modele
bpy.context.view_layer.update()
hip=(J['upperleg01.L____head']+J['upperleg01.R____head'])/2;rig.location=Vector((0,0,.56))-hip
for ob in [body]+CLO:ob.location=(0,0,0)
hipY=0
if os.environ.get('DBG')=='1':
    for n in ('upperarm01.L','lowerarm01.L','wrist.L','upperleg01.L','lowerleg01.L','foot.L','head'):b=pb[n];print(n,'rest',tuple(round(v,2) for v in b.bone.head_local),'pose',tuple(round(v,2) for v in rig.matrix_world@b.head))
    sys.exit()
# ------------------------------------------------------------ le plateau
def box(name,loc,size,m,rotz=0,bev=0):
    bpy.ops.mesh.primitive_cube_add(size=1,location=loc,rotation=(0,0,rotz));o=bpy.context.object;o.name=name;o.scale=size
    if bev:bm=o.modifiers.new('b','BEVEL');bm.width=bev;bm.segments=3
    o.data.materials.append(m);return o
def cyl(name,loc,r,d,m,rot=(0,0,0),v=24):
    bpy.ops.mesh.primitive_cylinder_add(vertices=v,radius=r,depth=d,location=loc,rotation=rot);o=bpy.context.object;o.name=name;o.data.materials.append(m);return o
# fauteuil club (assise, dossier, accoudoirs) place sous le modele
cx,cy=0,.05
box('assise',(cx,-.02,.36),(.74,.62,.2),M_chair,bev=.04)
box('dossier',(cx,.33,.62),(.78,.16,.56),M_chair,bev=.05)
for sx in (-1,1):box('accoudoir',(cx+sx*.44,-.05,.46),(.14,.72,.5),M_chair,bev=.04);box('pied',(cx+sx*.3,cy-.35,.13),(.04,.04,.26),M_metal)
box('sol',(0,0,-.01),(30,30,.02),M_floor)
# fond du plateau : panneau lumineux derriere (la lumiere principale vient de derriere), rideaux en lames
emit=bpy.data.materials.new('panneau');emit.use_nodes=True;nt=emit.node_tree;nt.nodes.clear();o_=nt.nodes.new('ShaderNodeOutputMaterial');e_=nt.nodes.new('ShaderNodeEmission')
e_.inputs['Strength'].default_value=.7;nt.links.new(e_.outputs[0],o_.inputs[0])
box('panneau',(0,3.6,1.8),(5.5,.05,3.6),emit)
for k in range(-8,9):box('lame',(k*.33,3.45,1.8),(.05,.05,3.6),M_wall)
box('estrade',(0,cy,.03),(3.2,2.4,.06),M_wall,bev=.01)
# cameras de tele sur pied (premier plan, floues) + une au fond
def tvcam(loc,yaw):
    from math import radians
    b=box('cam',(loc[0],loc[1],loc[2]),(.32,.6,.34),M_metal,rotz=yaw,bev=.02)
    l=cyl('objectif',(loc[0]-.38*math.sin(yaw),loc[1]-.38*math.cos(yaw)*-1*-1,loc[2]),.11,.3,M_metal,rot=(math.radians(90),0,yaw))
    for a in (0,2.1,4.2):cyl('trepied',(loc[0]+.25*math.cos(a),loc[1]+.25*math.sin(a),loc[2]/2),.018,loc[2],M_metal,rot=(.2*math.sin(a),-.2*math.cos(a),0))
tvcam((.0,-2.25,1.12),.25);tvcam((.95,1.45,1.4),-2.6);tvcam((-1.0,1.3,1.35),2.5)
# portique de projecteurs au fond (petites lampes visibles)
box('portique',(0,2.6,3.3),(5,.08,.08),M_metal)
lampm=bpy.data.materials.new('lampe');lampm.use_nodes=True;n2=lampm.node_tree;n2.nodes.clear();oo=n2.nodes.new('ShaderNodeOutputMaterial');ee=n2.nodes.new('ShaderNodeEmission');ee.inputs['Strength'].default_value=30;n2.links.new(ee.outputs[0],oo.inputs[0])
for k in range(-3,4):cyl('proj',(k*.7,2.6,3.15),.08,.16,M_metal);bpy.ops.mesh.primitive_uv_sphere_add(radius=.035,location=(k*.7,2.55,3.07));bpy.context.object.data.materials.append(lampm)
# public : silhouettes de tetes au premier plan bas (devant la camera)
# ------------------------------------------------------------ lumiere unique : contre-jour du projecteur au-dessus et derriere
bpy.ops.object.light_add(type='SPOT',location=(0,2.2,4.2));L=bpy.context.object;L.data.energy=4000;L.data.spot_size=math.radians(26);L.data.spot_blend=.5;L.data.shadow_soft_size=.15
L.rotation_euler=(Vector((0,.9,.6))-L.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.light_add(type='SPOT',location=(-1.4,2.0,2.6));Rm=bpy.context.object;Rm.data.energy=900;Rm.data.spot_size=math.radians(14);Rm.data.spot_blend=.4;Rm.data.shadow_soft_size=.05;Rm.rotation_euler=(Vector((0,0,1.15))-Rm.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.light_add(type='AREA',location=(0,-3.5,2.5));Fl=bpy.context.object;Fl.data.energy=0;Fl.data.size=3;Fl.rotation_euler=(math.radians(70),0,0)   # tres faible debouchage (on devine le decor)
# brouillard : volume dans tout le plateau
bpy.ops.mesh.primitive_cube_add(size=1,location=(0,1.9,2.2));fog=bpy.context.object;fog.scale=(9,3.6,4.6);fm=bpy.data.materials.new('fumee');fm.use_nodes=True;n3=fm.node_tree;n3.nodes.clear()
o3=n3.nodes.new('ShaderNodeOutputMaterial');v3=n3.nodes.new('ShaderNodeVolumePrincipled');v3.inputs['Density'].default_value=.02;v3.inputs['Anisotropy'].default_value=.55
nz=n3.nodes.new('ShaderNodeTexNoise');nz.inputs['Scale'].default_value=1.2;mul=n3.nodes.new('ShaderNodeMath');mul.operation='MULTIPLY';mul.inputs[1].default_value=.05
n3.links.new(nz.outputs[0],mul.inputs[0]);n3.links.new(mul.outputs[0],v3.inputs['Density']);n3.links.new(v3.outputs[0],o3.inputs['Volume']);fog.data.materials.append(fm)
mp=n3.nodes.new('ShaderNodeMapping');tc=n3.nodes.new('ShaderNodeTexCoord');n3.links.new(tc.outputs['Object'],mp.inputs[0]);n3.links.new(mp.outputs[0],nz.inputs[0])
mp.inputs['Location'].keyframe_insert('default_value',frame=0);mp.inputs['Location'].default_value=(.15,0,.06);mp.inputs['Location'].keyframe_insert('default_value',frame=60)
# ------------------------------------------------------------ camera : contrechamp, zoom brutal au debut puis poussee lente + tremble
bpy.ops.object.camera_add(location=(.35,-3.2,1.45));C=bpy.context.object;sc.camera=C;C.data.sensor_width=24
tgt_=Vector((0,cy-.1,1.05))
for f in range(0,61):
    t=f/30;zm=1-math.exp(-max(0,f-2)/1.3) if f>=2 else 0
    C.location=Vector((.35-.05*t+.006*math.sin(t*23),-3.2+.25*t+.005*math.sin(t*17),1.45+.006*math.sin(t*29)))
    C.rotation_euler=(tgt_-C.location).to_track_quat('-Z','Y').to_euler();C.keyframe_insert('location',frame=f);C.keyframe_insert('rotation_euler',frame=f)
    C.data.lens=30*(1+.14*zm)+2*t;C.data.keyframe_insert('lens',frame=f)
C.data.dof.use_dof=True;C.data.dof.focus_distance=3.1;C.data.dof.aperture_fstop=2.2
# petit mouvement du personnage : il respire, tourne un peu la tete
for f in (0,30,60):
    a=math.sin(f/30*2.0)
    pb['spine03'].rotation_mode='QUATERNION';q0=pb['spine03'].rotation_quaternion.copy();pb['head'].keyframe_insert('rotation_quaternion',frame=f)
pb['head'].rotation_mode='QUATERNION';qh=pb['head'].rotation_quaternion.copy();pb['head'].keyframe_insert('rotation_quaternion',frame=0)
rot('head',Zv,7);pb['head'].keyframe_insert('rotation_quaternion',frame=60)
# ------------------------------------------------------------ rendu Cycles
sc.render.engine='CYCLES';sc.cycles.device='CPU';sc.cycles.samples=SPP;sc.cycles.use_denoising=True;sc.cycles.denoiser='OPENIMAGEDENOISE'
sc.cycles.volume_step_rate=4;sc.cycles.max_bounces=4;sc.cycles.volume_bounces=0;sc.cycles.diffuse_bounces=0;sc.cycles.caustics_reflective=False;sc.cycles.caustics_refractive=False;sc.cycles.glossy_bounces=1;sc.cycles.transmission_bounces=0;sc.cycles.use_adaptive_sampling=True
sc.render.resolution_x=W;sc.render.resolution_y=H;sc.render.resolution_percentage=100
sc.view_settings.view_transform='Standard';sc.view_settings.exposure=-.3
sc.world=bpy.data.worlds.new('noir');sc.world.color=(0,0,0)
if sc.world.node_tree:
    for n_ in sc.world.node_tree.nodes:
        if n_.type=='BACKGROUND':n_.inputs['Strength'].default_value=0;n_.inputs['Color'].default_value=(0,0,0,1)
sc.render.image_settings.file_format='PNG';sc.render.fps=30
os.makedirs(OUT,exist_ok=True);t0=time.time()
for f in range(F0,F1):
    sc.frame_set(f);sc.render.filepath=f'{OUT}/{f:04d}.png';ts=time.time();bpy.ops.render.render(write_still=True);print(f'image {f} {time.time()-ts:.1f}s',flush=True)
print(f'TOTAL {time.time()-t0:.1f}s',flush=True)
