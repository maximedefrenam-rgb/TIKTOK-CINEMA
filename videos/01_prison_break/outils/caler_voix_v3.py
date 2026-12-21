# v3 : decoupe la voix aux silences reels, pauses serrees entre phrases, temps rajoute seulement sur les "temps forts" d'image
# -> voix_calee.wav + phrases.json      usage (dans son/) : python3 -I ../outils/caler_voix_v3.py [duree_cible]
import json,re,subprocess,sys,numpy as np
from scipy.io import wavfile
SR=48000;CIBLE=float(sys.argv[1]) if len(sys.argv)>1 and sys.argv[1] not in('serre','v4') else 61.6
a=json.load(open('alignement.json'));c=a['characters'];s=a['character_start_times_seconds'];e=a['character_end_times_seconds'];t=''.join(c)
ph=[]
for m in re.finditer(r'[^.…\n]+[.…]',t):
    i,j=m.start(),m.end()-1
    while c[i] in ' \n':i+=1
    if t[i:j+1].startswith('Les portes'):
        k=t.index(',',i);ph.append((i,k));i=k+1
        while c[i]==' ':i+=1
    ph.append((i,j))
out=subprocess.run(['ffmpeg','-hide_banner','-i','voix.mp3','-af','silencedetect=n=-35dB:d=0.08','-f','null','-'],capture_output=True,text=True).stderr
sil=list(zip([float(x) for x in re.findall(r'silence_start: ([0-9.]+)',out)],[float(x) for x in re.findall(r'silence_end: ([0-9.]+)',out)]))
raw=subprocess.run(['ffmpeg','-loglevel','error','-i','voix.mp3','-ar',str(SR),'-ac','1','-f','f32le','-'],capture_output=True).stdout
v=np.frombuffer(raw,np.float32);L=len(v)/SR
# bornes reelles de chaque phrase : le silence le plus proche de la frontiere entre deux phrases
bords=[]
for k in range(len(ph)-1):
    b=(e[ph[k][1]]+s[ph[k+1][0]])/2
    x,y=min(sil,key=lambda q:abs((q[0]+q[1])/2-b)) if sil else (b,b)
    if abs((x+y)/2-b)>.45:x=y=b
    bords.append((x,y))
deb=[max(0,s[ph[0][0]]-.05)]+[y-.04 for x,y in bords];fin=[x+.12 for x,y in bords]+[min(L,e[ph[-1][1]]+.3)]
# pauses : serrees partout, sauf temps forts (index de la phrase apres laquelle la pause vient)
SERRE=.1
SANS_BLANC='serre' in sys.argv
FORT={1:.9,4:.5,7:.4,8:.5,10:.6,11:.5,15:1.6,20:.8,22:1.3,23:.6,26:1.3}
DEBUT=.9
if SANS_BLANC:FORT={22:1.0,23:.35,26:.8};DEBUT=.3;SERRE=.12
if "v4" in sys.argv:FORT=json.load(open("pauses_v4.json"));FORT={int(k):v for k,v in FORT.items()};DEBUT=.35;SERRE=.15
parole=sum(f-d for d,f in zip(deb,fin))
base=DEBUT+parole+sum(FORT.get(k,SERRE) for k in range(len(ph)))
ext=0 if SANS_BLANC or 'v4' in sys.argv else CIBLE-base;fk=[k for k in FORT if k not in(22,23,26)];
GAP=[FORT.get(k,SERRE)+(ext*FORT[k]/sum(FORT[q] for q in fk) if k in fk and ext else 0) for k in range(len(ph))]
res=[np.zeros(int(DEBUT*SR),np.float32)];T=DEBUT;info=[]
for k,(i,j) in enumerate(ph):
    seg=v[int(deb[k]*SR):int(fin[k]*SR)].copy();f=int(.01*SR);seg[:f]*=np.linspace(0,1,f);seg[-f:]*=np.linspace(1,0,f)
    off=T-deb[k]
    info.append(dict(n=k+1,texte=t[i:j+1],debut=round(off+s[i],3),fin=round(off+fin[k]-.12,3),mots=[[m.group(),round(off+s[i+m.start()],3)] for m in re.finditer(r'\S+',t[i:j+1])]))
    res.append(seg);T+=len(seg)/SR;res.append(np.zeros(int(GAP[k]*SR),np.float32));T+=GAP[k]
w=np.concatenate(res);wavfile.write('voix_calee.wav',SR,(np.clip(w,-1,1)*32767).astype(np.int16))
json.dump(info,open('phrases.json','w'),ensure_ascii=False,indent=1)
for p,g in zip(info,GAP):print(f"{p['n']:2d} {p['debut']:6.2f}-{p['fin']:6.2f} +{g:4.2f} {p['texte']}")
print('parole',round(parole,2),'pauses',round(sum(GAP)+DEBUT,2),'total',round(len(w)/SR,2))
