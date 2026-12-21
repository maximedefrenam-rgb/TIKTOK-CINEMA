# Découpe la voix aux fins de phrase, ralentit légèrement, insère des silences -> voix_calee.wav + phrases.json
import json,re,subprocess,numpy as np
from scipy.io import wavfile
SR=48000;TEMPO=0.93;DEBUT=0.4
a=json.load(open('alignement.json'));c=a['characters'];s=a['character_start_times_seconds'];e=a['character_end_times_seconds'];t=''.join(c)
# phrases (+ coupe à la virgule après "Les portes se ferment")
ph=[]
for m in re.finditer(r'[^.…\n]+[.…]',t):
    i,j=m.start(),m.end()-1
    while c[i] in ' \n':i+=1
    txt=t[i:j+1]
    if txt.startswith('Les portes'):
        k=t.index(',',i);ph.append((i,k));i=k+1
        while c[i]==' ':i+=1
    ph.append((i,j))
GAP=[.9,1.6,.35,.4,1.4,.5,.5,1.3,.8,.5,.7,1.3,.5,.4,.4,3.0,.4,.4,.5,.6,1.5,.5,1.7,.9,.4,.5,2.0]
assert len(GAP)==len(ph),(len(GAP),len(ph))
# silences réels pour couper proprement
out=subprocess.run(['ffmpeg','-hide_banner','-i','voix.mp3','-af','silencedetect=n=-32dB:d=0.04','-f','null','-'],capture_output=True,text=True).stderr
st=[float(x) for x in re.findall(r'silence_start: ([0-9.]+)',out)];en=[float(x) for x in re.findall(r'silence_end: ([0-9.]+)',out)]
sil=list(zip(st,en))
raw=subprocess.run(['ffmpeg','-loglevel','error','-i','voix.mp3','-af',f'atempo={TEMPO}','-ar',str(SR),'-ac','1','-f','f32le','-'],capture_output=True).stdout
v=np.frombuffer(raw,np.float32)
def cut(a_end,b_start):
    best=None
    for x,y in sil:
        if y>a_end-.06 and x<b_start+.1: best=(max(x,a_end-.02)+min(y,b_start+.05))/2;break
    return best if best else (a_end+b_start)/2
cuts=[0.0]+[cut(e[ph[k][1]],s[ph[k+1][0]]) for k in range(len(ph)-1)]+[len(v)/SR*TEMPO]
res=[np.zeros(int(DEBUT*SR),np.float32)];T=DEBUT;info=[]
for k,(i,j) in enumerate(ph):
    a0,a1=int(cuts[k]/TEMPO*SR),int(cuts[k+1]/TEMPO*SR);seg=v[a0:a1].copy();f=int(.012*SR)
    seg[:f]*=np.linspace(0,1,f);seg[-f:]*=np.linspace(1,0,f)
    off=T-cuts[k]/TEMPO
    info.append(dict(n=k+1,texte=t[i:j+1],debut=round(off+s[i]/TEMPO,3),fin=round(off+e[j]/TEMPO,3),mots=[]))
    for m in re.finditer(r'\S+',t[i:j+1]):
        info[-1]['mots'].append([m.group(),round(off+s[i+m.start()]/TEMPO,3)])
    res.append(seg);T+=len(seg)/SR
    res.append(np.zeros(int(GAP[k]*SR),np.float32));T+=GAP[k]
w=np.concatenate(res);wavfile.write('voix_calee.wav',SR,(np.clip(w,-1,1)*32767).astype(np.int16))
json.dump(info,open('phrases.json','w'),ensure_ascii=False,indent=1)
for p in info:print(f"{p['n']:2d} {p['debut']:6.2f}-{p['fin']:6.2f} {p['texte']}")
print('durée totale',round(len(w)/SR,2))
