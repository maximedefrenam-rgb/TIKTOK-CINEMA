# Resserre la voix brute : toute pause (entre ou dans les phrases) est ramenee a une duree choisie. Aucun blanc avant le premier mot.
# Sortie : voix.wav + mots.json (temps de chaque mot) + phrases.json.  python3 ../outils/serrer.py brut
import json,re,sys,numpy as np,subprocess
import scipy.io.wavfile as w
B=sys.argv[1];a=json.load(open(B+'.json'));c=a['characters'];s=a['character_start_times_seconds'];e=a['character_end_times_seconds'];t=''.join(c)
sr=44100;x=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',B+'.mp3','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32)
h=int(.01*sr);r=np.array([np.sqrt((x[i:i+h]**2).mean()) for i in range(0,len(x)-h,h)]);son=r>.012
# morceaux parles : silences de plus de 0,14 s coupes
P=[];i=0
while i<len(son):
    if not son[i]:i+=1;continue
    j=i
    while j<len(son):
        k=j
        while k<len(son) and not son[k]:k+=1
        if k-j>14 or k>=len(son):break
        j=k+1
    if j-i>6:P.append([max(0,i*.01-.03),j*.01+.05])
    i=max(j,i+1)
mots0=[]
for m in re.finditer(r"[A-Za-zÀ-ÿœŒ'’\-]+",t):
    if t.rfind('[',0,m.start())>t.rfind(']',0,m.start()):continue
    mots0.append([m.group(),s[m.start()],e[m.end()-1],m.start()])
mot=lambda txt,n=0:[k for k in range(len(mots0)) if ' '.join(q[0] for q in mots0[k:k+len(txt.split())])==txt][n]
# pauses voulues, reperees par les mots qui suivent
V={mot("Mais non"):.3,mot("Vingt et une heures"):3.40,mot("Alors tu"):1.20,mot("Des pas"):1.25,mot("La poignée"):.95,mot("Sauf que"):.95,mot("Maman j'ai"):.5}
Y=[];carte=[];T=0
for k,(A,Bb) in enumerate(P):
    if k:
        g=.17 if T<15.5 else float(np.clip(A-P[k-1][1]+.08,.2,.31))
        for q,d in V.items():
            if P[k-1][1]-.1<mots0[q][1]+.12 and abs(A+.03-mots0[q][1])<.3:g=d;print('pause',mots0[q][0],d,'a',round(T,2))
        Y.append(np.zeros(int(g*sr),np.float32));T+=int(g*sr)/sr
    seg=x[int(A*sr):int(Bb*sr)].copy();f=int(.006*sr);seg[:f]*=np.linspace(0,1,f);seg[-f:]*=np.linspace(1,0,f)
    if k==0:seg=seg[int(.02*sr):];A+=.02
    Y.append(seg);carte.append((A,Bb,T));T+=len(seg)/sr
y=np.concatenate(Y);w.write('voix.wav',sr,(np.clip(y,-1,1)*32767).astype(np.int16))
def mp(u):
    for A,Bb,O in carte:
        if u<A:return O
        if u<=Bb:return O+u-A
    return T
def mf(u):     # fin de mot : si elle tombe dans une pause, on garde la fin du morceau precedent
    r=0
    for A,Bb,O in carte:
        if u<A:return r
        r=O+min(u,Bb)-A
    return r
mots=[[q[0],round(mp(q[1]),3),round(max(mf(q[2]),mp(q[1])+.05),3)] for q in mots0]
json.dump(mots,open('mots.json','w'),ensure_ascii=False);print('duree voix',round(T,2))
r=np.array([np.sqrt((y[i:i+h]**2).mean()) for i in range(0,len(y)-h,h)]);q=0
for i,v in enumerate(list(r>.012)+[True]):
    if v:
        if q>24:print('silence',round((i-q)*.01,2),'-',round(i*.01,2),'=',q*10,'ms')
        q=0
    else:q+=1
