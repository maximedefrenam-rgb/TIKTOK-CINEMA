# niveaux par demi-seconde et silences d'un mix : python3 controle_son.py FICHIER [debut fin]
import sys,subprocess,numpy as np
x=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',sys.argv[1],'-f','f32le','-ac','1','-ar','48000','-'],capture_output=True).stdout,np.float32)
sr=48000;h=480;r=20*np.log10(np.array([np.sqrt((x[i:i+h]**2).mean()) for i in range(0,len(x)-h+1,h)])+1e-9)
print('duree',round(len(x)/sr,2),'pic',round(float(abs(x).max()),3))
b=r<-45;i=0;S=[]
while i<len(b):
    j=i
    while j<len(b) and b[j]:j+=1
    if j-i>=5:S.append((round(i*.01,2),round(j*.01,2),(j-i)*10))
    i=max(j,i+1)
print('silences (< -45 dB, >= 50 ms) debut fin ms :',S or 'aucun')
a,z=(float(sys.argv[2]),float(sys.argv[3])) if len(sys.argv)>3 else (0,len(x)/sr)
print(' '.join(f'{t:.1f}:{20*np.log10(np.sqrt((x[int(t*sr):int((t+.5)*sr)]**2).mean())+1e-9):.0f}' for t in np.arange(a,z-.4,.5)))
