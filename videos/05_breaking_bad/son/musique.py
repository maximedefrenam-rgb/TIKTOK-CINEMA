# Musique originale de la video 05 (Breaking Bad), faite avec du code : guitare seche + basse, une couche de plus a chaque chiffre.
# Le generique de la serie n est pas repris. -> musique.wav
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=62.4;N=int(sr*D);rng=np.random.default_rng(12);out=np.zeros((N+sr*4,2))
CUT=59.83;POST=60.33
T=lambda d:np.arange(int(sr*d))/sr
def f(x,lo=None,hi=None,o=2):
    s=butter(o,[lo,hi],'band',fs=sr,output='sos') if lo and hi else butter(o,lo,'high',fs=sr,output='sos') if lo else butter(o,hi,'low',fs=sr,output='sos')
    return sosfilt(s,x)
def put(t,x,g=1,pan=0):
    i=int(round(t*sr))
    if i<0 or i>=len(out):return
    x=x[:len(out)-i];out[i:i+len(x)]+=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g
hz=lambda n:440*2**((n-69)/12)
def box(n,d=1.3):t=T(d);q=hz(n);return (np.sin(2*np.pi*q*t)+.35*np.sin(2*np.pi*q*3.01*t)*np.exp(-t*6)+.18*np.sin(2*np.pi*q*5.2*t)*np.exp(-t*12))*np.exp(-t*3.4)
def pizz(n,d=.5,b=.5):   # corde pincee (Karplus-Strong)
    q=hz(n);P=max(2,int(sr/q));x=np.zeros(int(sr*d));x[:P]=f(rng.normal(0,1,P*4),None,1500+4500*b)[:P]
    L=len(x)
    for i in range(P,L,P):
        a=x[i-P:i];y=.5*(a+np.concatenate([[a[-1]],a[:-1]]))*.985;m=min(P,L-i);x[i:i+m]+=y[:m]
    x/=abs(x).max()+1e-9;return x*np.exp(-T(d)[:L]*5)*np.minimum(1,(L-np.arange(L))/(sr*.02))
def basse(n,d=.45):t=T(d);q=hz(n);return np.tanh((np.sin(2*np.pi*q*t)+.5*np.sin(4*np.pi*q*t)+.3*np.sin(6*np.pi*q*t))*np.exp(-t*5)*1.4)
def tamb(d=.8,a=120,b=50):t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*25))/sr;return np.tanh(np.sin(ph)*np.exp(-t*6)*2.3)+f(rng.normal(0,1,len(t)),200,2500)*np.exp(-t*35)*.35
def claque():t=T(.14);return f(rng.normal(0,1,len(t)),1200,6000)*np.exp(-t*38)
def cordes(n,d,att=.3,hi=2600):
    t=T(d);x=0
    for k in range(5):x=x+np.sign(np.sin(2*np.pi*hz(n)*(1+.004*(k-2))*t+k))*.2
    return f(x,120,hi)*np.minimum(1,t/att)*np.minimum(1,np.maximum(0,d-t)/.2)
def guit(n,d=1.1,b=.75):x=pizz(n,d,b)*.8;y=pizz(n+12,d*.5,1);x[:len(y)]+=y*.12;return x        # guitare seche
def secoue():t=T(.07);return f(rng.normal(0,1,len(t)),4500,11000)*np.sin(np.pi*t/.07)**2
# phrase composee pour cette video (fa diese mineur), 4 mesures de 8 croches : aucun air connu
R=[54,None,None,61,None,57,None,None, 54,None,None,59,None,None,60,None, 54,None,None,61,None,64,None,None, 62,None,61,None,56,None,None,None]
BA=[30,30,33,37-12]
def bloc(t0,t1,n,niv):   # niv = nombre de couches (une de plus a chaque chiffre)
    e=(t1-t0)/n
    for i in range(n):
        t=t0+i*e;b=i%8;ba=BA[(i//8)%4]+12;m=R[i%32]
        if m:put(t,guit(m),.42,-.15)
        if b==0:put(t,cordes(ba,8*e,.2,420),.07)
        if niv>=1 and b in(0,3,6):put(t,basse(ba-(0 if b!=6 else 5)),.5 if niv<3 else .6)
        if niv>=2 and b in(0,5):put(t,tamb(.7,105,42),.4)
        if niv>=2 and b==4:put(t,claque(),.16)
        if niv>=3:
            put(t,secoue(),.16 if b%2==0 else .09,.35)
            if b in(0,3,6):put(t,basse(ba-12,.6),.35)
            if m and b==0:put(t,guit(m+12,.7,1),.2,.35)
        if niv>=4:
            if b in(2,6):put(t,claque(),.26);put(t,tamb(.35,190,110),.16)
            if b==0:[put(t,cordes(q,8*e,.05,1700),.04,(j-1)*.5) for j,q in enumerate((ba+12,ba+19,ba+24))]
            if m:put(t+e/2,guit(m+12,.5,1),.16,.4)
        if niv>=5:
            put(t,basse(ba-12 if b%2==0 else ba,.22),.32)
            if b%4==0:put(t,tamb(.6,120,40),.45)
bloc(0,5.65,28,0);put(0,basse(30,1.2),.6);put(2.35,tamb(1,80,36),.3)
r=T(1.03);put(5.65,guit(54,1.03)[::-1],.6);put(5.65,cordes(42,1.03,.9,1500),.12)      # rembobinage : la guitare a l'envers
bloc(6.68,9.72,16,0)
bloc(9.72,17.0,36,1)
bloc(17.0,27.0,48,2)
bloc(27.0,39.6,64,3)
bloc(39.6,49.71,52,4)
bloc(49.98,53.92,20,1);put(49.98,basse(25,2.5),.9);[put(t0,tamb(.8,70,34),.35) for t0 in(50.9,51.8,52.7)]
bloc(53.92,58.42,24,5)
put(58.42,cordes(41,1.4,.02,900),.12);put(58.42,cordes(42,1.4,.6,1800),.09);put(58.42,basse(30,1.3),.5)
for t1 in(9.72,17.0,27.0,39.6,53.92):r=T(.6);put(t1-.6,f(rng.normal(0,1,len(r)),400,6000)*(r/r[-1])**3*.22)
put(0,cordes(42,49.71,.02,380),.05);put(49.98,cordes(42,CUT-49.98,.02,380),.05)
def coupe(a,b):
    i,j=int(a*sr),int(b*sr);out[i-480:i]*=np.linspace(1,0,480)[:,None];out[i:j]=0
coupe(49.71,49.98);coupe(CUT,POST)
put(POST,tamb(2.0,72,27),.9);put(POST,basse(30,1.8),.8);put(POST,guit(54,2.0),.6,-.2);put(POST+.02,guit(61,2.0),.45,.2);put(POST+.05,guit(66,2.0),.4);[put(POST,cordes(q,2.0,.02,1800),.05,(j-1)*.5) for j,q in enumerate((42,54,61))]
ir=rng.normal(0,1,(int(sr*1.1),2))*np.exp(-T(1.1)*5)[:,None];w=np.stack([fftconvolve(out[:,c],ir[:,c])[:len(out)] for c in(0,1)],1);w=f(w.T,250,4500).T
o=out+w*.012
for a,b in((49.71,49.98),(CUT,POST)):o[int(a*sr):int(b*sr)]=0
o=o[:N];o=np.tanh(o/np.percentile(abs(o),99.8)*.85)*.95
fi=int(.6*sr);o[-fi:]*=np.linspace(1,0,fi)[:,None]
wavfile.write('musique.wav',sr,(o*32767).astype(np.int16));print('musique ok')
