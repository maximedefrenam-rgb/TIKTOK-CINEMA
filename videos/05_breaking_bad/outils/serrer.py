# Voix brute -> voix.wav + mots.json. Les temps d'ElevenLabs derivent sur cette prise : chaque morceau parle est relie a son texte a la main (P),
# puis les mots sont repartis dans le morceau selon le nombre de lettres. python3 ../outils/serrer.py
import json,re,sys,subprocess,numpy as np,scipy.io.wavfile as w
# debut, fin dans la prise brute | texte | pause voulue apres (s)
P=[l.split('|') for l in open('morceaux.txt').read().strip().split('\n')]
sr=44100;lire=lambda f:np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f+'.mp3','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32)
X={'':lire('brut'),'a':lire('ajout')}   # 'a' devant les temps = prise ajout.mp3
h=int(.005*sr);Y=[];T=0;mots=[]
for k,(ab,txt,g) in enumerate(P):
    x=X['a' if ab[0]=='a' else ''];A,Z=map(float,ab.strip('a').split('-'));u=x[int(max(0,A-.06)*sr):int((Z+.08)*sr)];r=np.array([np.sqrt((u[i:i+h]**2).mean()) for i in range(0,len(u)-h,h)]);q=np.where(r>.010)[0]
    i0=max(0,q[0]*h-int(.012*sr));i1=min(len(u),(q[-1]+1)*h+int(.03*sr));s=u[i0:i1].copy();f=int(.005*sr);s[:f]*=np.linspace(0,1,f);n=int(.02*sr);s[-n:]*=np.linspace(1,0,n)
    ws=re.findall(r"[A-Za-zÀ-ÿœŒ'’\-]+",txt);L=np.cumsum([0]+[len(a)+.8 for a in ws]);D=len(s)/sr
    for a,l0,l1 in zip(ws,L,L[1:]):mots.append([a,round(T+D*l0/L[-1],3),round(T+D*l1/L[-1]-.02,3)])
    gap=int((float(g)-.03 if k<len(P)-1 else 0)*sr);Y+=[s,np.zeros(gap,np.float32)];T+=D+gap/sr
y=np.concatenate(Y);w.write('voix.wav',sr,(np.clip(y,-1,1)*32767).astype(np.int16));json.dump(mots,open('mots.json','w'),ensure_ascii=False);print('duree voix',round(T,2))
