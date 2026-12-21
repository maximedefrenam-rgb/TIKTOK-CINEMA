# v4 (script rallonge) : coupes fixees a la main sur la nouvelle voix.
# acc = plan v1 deja rendu, accelere (et coupe a la fin si > x1.3) ; ts = plan recalcule au ralenti (TSCALE) ; C/N = couverture / noir
# -> plans_v4/*.mp4 + son/carte.json (ancien temps -> nouveau, pour caler les bruitages)
import json,subprocess,os,sys
from scipy.io import wavfile
V=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));M=os.path.join(V,'..','..','moteur_3d');os.chdir(V)
P=json.load(open('son/phrases.json'))
def t(w,k=0):return [x[1] for p in P for x in p['mots'] if x[0]==w][k]
r,w=wavfile.read('son/voix_calee.wav');END=round(len(w)/r*30)/30
old={l.split()[0]:l.split() for l in open('plans_v1.txt') if l.strip() and not l.startswith('#')}
E8,LE8,H8=24.0,3.8,1.55;ta=t('ans.');s8=(E8-(LE8/H8)*ta)/(1-LE8/H8)
p19=t('Prison')-(61.947-61.733)
S=[('p01_banque',0,1.50,'acc'),('p02_police',1.50,3.25,'acc'),('p03_floue',3.25,3.80,'C'),('p04_arme',3.80,6.95,'acc'),
 ('p05_marche',6.95,11.10,'acc'),('p06_parloir',11.10,t('chaise')-.19,'acc'),('p07_chaise',t('chaise')-.19,s8,'acc'),
 ('p08_juge',s8,E8,'ts'),('p09_grille',E8,25.85,'acc'),('p10_coursives',25.85,28.05,'acc'),('p11_dos',28.05,32.15,'acc'),
 ('p12_lignes',32.15,35.55,'acc'),('p13_plongee',35.55,37.85,'full'),('p14_murs',37.85,41.7,'acc'),('p15_chemin',41.7,45.2,'x1'),
 ('p16_ombre',45.2,50.3,'ts'),('p17_derriere',50.3,p19-16/30,'ts'),('p18_noir',p19-16/30,p19,'N'),('p19_titre',p19,p19+68/30,'x1'),('p20_nette',p19+68/30,END,'C')]
fr=lambda x:round(x*30)
carte=[];os.makedirs('plans_v4',exist_ok=True);seul=sys.argv[1:]
for n,a,b,mode in S:
    o=old[n];a0,b0=int(o[3])/30,int(o[4])/30;src=b0-a0;A,B=fr(a),fr(b);N=B-A;L=N/30;out=f'plans_v4/{n}.mp4'
    if mode=='ts':
        ts={'p08_juge':LE8/L}.get(n,src/L);k=1/ts;U=L*ts
    elif mode=='x1':U=L;k=1
    elif mode in('C','N'):U=src;k=L/src
    else:U=min(src,L*1.3) if mode=='acc' else src;k=L/U
    carte.append(dict(n=n,a0=a0,b0=a0+U,a1=A/30,b1=B/30,k=k))
    print(f'{n:<14} {a:6.2f}-{b:6.2f} {L:5.2f}s  {mode:4} vitesse x{1/k:.2f}',flush=True)
    if seul and n not in seul:continue
    if mode=='C':subprocess.run(['python3','couverture.py',os.path.join(V,'couverture.jpg'),o[2],str(L),'1080','1920','#e84a0a',os.path.join(V,out)],cwd=M,check=True)
    elif mode=='N':subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','lavfi','-i','color=c=black:s=1080x1920:r=30','-frames:v',str(N),'-c:v','libx264','-crf','17','-pix_fmt','yuv420p',out],check=True)
    elif mode=='ts':
        if os.path.exists(out):continue
        subprocess.run(['python3','rendu.py','1080','1920','0',str(N),'1',os.path.join(V,out+'.tmp.mp4'),'#e84a0a','',o[1],o[2]],cwd=M,check=True,env=dict(os.environ,TSCALE=str(ts)),stderr=subprocess.DEVNULL)
        os.replace(out+'.tmp.mp4',out)
    else:
        f=f'setpts=PTS*{k},'+('framerate=fps=30' if k>1.001 else 'fps=30')
        subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-y','-i',f'plans/{n}.mp4','-vf',f,'-frames:v',str(N),'-c:v','libx264','-crf','16','-preset','veryfast','-pix_fmt','yuv420p','-an',out],check=True)
json.dump(carte,open('son/carte.json','w'),indent=1)
