# Resserre les pauses de la voix a partir des vrais silences de l'audio (plus sur que l'alignement).
# python3 serrer2.py brut_v5 PAUSE  -> voix.wav, mots.json, phrases.json (temps dans la voix finale)
import json,re,sys,subprocess,numpy as np,scipy.io.wavfile as w
B=sys.argv[1];G=float(sys.argv[2]);sr=44100
x=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',B+'.mp3','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32)
o=subprocess.run(['ffmpeg','-hide_banner','-i',B+'.mp3','-af','silencedetect=n=-33dB:d=0.08','-f','null','-'],capture_output=True,text=True).stderr
st=[float(v) for v in re.findall(r'silence_start: ([0-9.]+)',o)];en=[float(v) for v in re.findall(r'silence_end: ([0-9.]+)',o)]
sil=[]
for q in zip(st,en):
    if sil and q[0]-sil[-1][1]<.06:sil[-1]=(sil[-1][0],q[1])
    else:sil.append(q)
a=json.load(open(B+'.json'));c=a['characters'];s=a['character_start_times_seconds'];t=''.join(c)
words=[(m.group(),s[m.start()],m.start()) for m in re.finditer(r"[A-Za-zÀ-ÿ'’\-]+",t) if t.rfind('[',0,m.start())<=t.rfind(']',0,m.start())]
def nextword(u):
    for wd,ws,i in words:
        if ws>=u-.25:return wd,i
    return None,None
SPECIAL={'En':.42,'Toutes':.5,'sauf':.3,'Mentalist':.55}  # pauses voulues (mot qui suit)
keep=[];prev=0;carte=[];T=0;out=[]
for (s0,s1) in sil:
    if s0<.05:prev=s1-.03;continue
    if s1>len(x)/sr-.05:break
    wd,i=nextword(s1)
    L=s1-s0;tg=SPECIAL.get(wd,G)
    if wd=='Mentalist':tg=.12
    if L<=tg+.02:continue
    a0,b0=prev,s0+tg/2
    seg=x[int(a0*sr):int(b0*sr)];out.append(seg);carte.append((a0,b0,T));T+=len(seg)/sr
    if wd=='Mentalist':out.append(np.zeros(int(.5*sr),np.float32));T+=.5;TT=T
    prev=s1-tg/2
seg=x[int(prev*sr):];out.append(seg);carte.append((prev,1e9,T));T+=len(seg)/sr
y=np.concatenate(out)
f=int(.006*sr)
w.write('voix.wav',sr,(np.clip(y,-1,1)*32767).astype(np.int16))
def mp(u):
    for A,Bb,O in carte:
        if A-.001<=u<=Bb+.001:return O+(u-A)
    best=min(carte,key=lambda q:min(abs(u-q[0]),abs(u-q[1])));return best[2]+(min(max(u,best[0]),best[1])-best[0])
e=a['character_end_times_seconds']
mots=[]
for m in re.finditer(r"[A-Za-zÀ-ÿ'’\-]+",t):
    if t.rfind('[',0,m.start())>t.rfind(']',0,m.start()):continue
    mots.append([m.group(),round(mp(s[m.start()]),3),round(mp(e[m.end()-1]),3)])
json.dump(mots,open('mots.json','w'),ensure_ascii=False)
print('duree',round(T,2),'titre (Mentalist) vers',round(TT,2))
