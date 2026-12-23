# Resserre les pauses de la voix brute. Sortie : voix.wav + mots.json (temps de chaque mot dans la voix finale) + phrases.json
import json,re,sys,numpy as np,subprocess
G=float(sys.argv[1]) if len(sys.argv)>1 else .2   # pause standard entre phrases
B=sys.argv[2] if len(sys.argv)>2 else 'brut_v4';a=json.load(open(B+'.json'));c=a['characters'];s=a['character_start_times_seconds'];e=a['character_end_times_seconds'];t=''.join(c)
ph=[]
for m in re.finditer(r'[^.…:\n\]\[]+[.…:]',t):
    i,j=m.start(),m.end()-1
    while c[i] in ' \n.':i+=1
    jj=j
    while jj>i and not c[jj].isalnum():jj-=1
    if i<=j: ph.append([s[i],e[jj],t[i:j+1].strip(),i,j])
# pauses voulues (avant la phrase n)
VOULU={'Un rond.':.3,'Un triangle.':.25,'Un carré.':.25,'Le mec à côté de toi a bougé.':.55,'Et tu viens de comprendre ce que veut dire « éliminé ».':.3,'Et le pire, c\'est pas les jeux.':.35,'Ce matin, on vous annonce une série de jeux pour enfants.':.2}
sr=44100;x=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',B+'.mp3','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32)
# decoupe : chaque phrase de (debut-0.06) a (fin+0.12), sauf la derniere avant Mentalist
out=[];carte=[];T=.08;prev=None
out.append(np.zeros(int(T*sr),np.float32))
for k,(a0,b0,txt,i,j) in enumerate(ph):
    if txt=='Squid Game.':break
    g=VOULU.get(txt,G) if k else 0
    if k: out.append(np.zeros(int(g*sr),np.float32));T+=g
    A=max(0,a0-.05);B=b0+.09
    if k+1<len(ph):B=min(B,ph[k+1][0]-.03)
    seg=x[int(A*sr):int(B*sr)].copy();f=int(.008*sr);seg[:f]*=np.linspace(0,1,f);seg[-f:]*=np.linspace(1,0,f)
    out.append(seg);carte.append((A,B,T));T+=len(seg)/sr
fin_corps=T
# fin : noir 0.5 s de silence puis Mentalist... jusqu'au bout
k0=[p[2] for p in ph].index('Squid Game.')
out.append(np.zeros(int(.5*sr),np.float32));T+=.5;t_titre=T
A=ph[k0][0]-.06;seg=x[int(A*sr):].copy();out.append(seg);carte.append((A,1e9,T));T+=len(seg)/sr
y=np.concatenate(out)
import scipy.io.wavfile as w;w.write('voix.wav',sr,(np.clip(y,-1,1)*32767).astype(np.int16))
def mp(u):
    for A,B,O in carte:
        if A-.001<=u<=B+.001:return O+(u-A)
    return None
mots=[]
for m in re.finditer(r"[A-Za-zÀ-ÿ'’\-]+",t):
    if '[' in t[max(0,m.start()-30):m.start()] and ']' not in t[t.rfind('[',0,m.start()):m.start()]:continue
    a1=mp(s[m.start()]);b1=mp(e[m.end()-1])
    if a1 is not None and b1 is not None:mots.append([m.group(),round(a1,3),round(b1,3)])
json.dump(mots,open('mots.json','w'),ensure_ascii=False)
print([p[2] for p in ph if mp(p[0]) is None or mp(p[1]) is None]);json.dump([[p[2],mp(p[0]),mp(p[1])] for p in ph],open('phrases.json','w'),ensure_ascii=False,indent=0)
print('duree voix',round(T,2),'noir a',round(fin_corps,2),'titre a',round(t_titre,2))
for p in ph:print(mp(p[0]),mp(p[1]),p[2])
