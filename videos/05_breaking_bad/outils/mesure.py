# compare debit (temps parle) et expressivite de deux voix brutes
import sys,subprocess,numpy as np
for f in sys.argv[1:]:
    x=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-ac','1','-ar','16000','-'],capture_output=True).stdout,np.float32)
    h=160;r=np.array([np.sqrt((x[i:i+h]**2).mean()) for i in range(0,len(x)-h,h)]);v=r>.012;d=20*np.log10(r[v])
    P=[]
    for i in range(0,len(x)-640,320):
        s=x[i:i+640];
        if np.sqrt((s**2).mean())<.03:continue
        s=s-s.mean();a=np.correlate(s,s,'full')[639:];k=np.argmax(a[40:228])+40
        if a[k]>.5*a[0]:P.append(16000/k)
    P=np.log2(P)*12;print(f,'total',round(len(x)/16000,2),'parle',round(v.sum()*.01,2),'| ecart volume dB',round(d.std(),1),'| etendue hauteur demi-tons',round(np.percentile(P,95)-np.percentile(P,5),1))
