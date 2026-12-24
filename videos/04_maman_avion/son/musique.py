# Musique originale de la video 04 (Noel), faite avec du code. Theme compose pour cette video (la mineur harmonique, 3+3+2),
# aucun air connu : grelots + boite a musique + cordes pincees, qui deviennent une musique de braquage. -> musique.wav
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=62.1;N=int(sr*D);rng=np.random.default_rng(12);out=np.zeros((N+sr*4,2))
CUT=52.30;POST=52.80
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
def grelot(a=1,d=.16):
    t=T(d);return (sum(np.sin(2*np.pi*q*t+q) for q in(4100,5230,6170,7350))*.2+f(rng.normal(0,1,len(t)),5000,11000)*.6)*np.exp(-t*32)*a
def basse(n,d=.45):t=T(d);q=hz(n);return np.tanh((np.sin(2*np.pi*q*t)+.5*np.sin(4*np.pi*q*t)+.3*np.sin(6*np.pi*q*t))*np.exp(-t*5)*1.4)
def tamb(d=.8,a=120,b=50):t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*25))/sr;return np.tanh(np.sin(ph)*np.exp(-t*6)*2.3)+f(rng.normal(0,1,len(t)),200,2500)*np.exp(-t*35)*.35
def claque():t=T(.14);return f(rng.normal(0,1,len(t)),1200,6000)*np.exp(-t*38)
def cordes(n,d,att=.3,hi=2600):
    t=T(d);x=0
    for k in range(5):x=x+np.sign(np.sin(2*np.pi*hz(n)*(1+.004*(k-2))*t+k))*.2
    return f(x,120,hi)*np.minimum(1,t/att)*np.minimum(1,np.maximum(0,d-t)/.2)
def bref(n,d=.12):return cordes(n,d,.008,3800)
CH=[(45,(57,60,64)),(41,(57,60,65)),(38,(57,62,65)),(40,(56,59,64))]     # Am F Dm E
MEL=[76,None,None,72,None,None,71,None, 72,None,None,69,None,68,None,None, 74,None,None,77,None,None,76,None, 71,None,None,74,None,68,None,None]
def bloc(t0,t1,e,mode):
    """mode : boite, joyeux, sourd, vide, braquage, grand ; e = duree d'une croche"""
    n=int(np.ceil((t1-t0)/e-1e-6))
    for i in range(n):
        t=t0+i*e;b=i%8;ba=(i//8)%4;r,ac=CH[ba];m=MEL[i%32]
        if mode=='boite':
            if m:put(t,box(m),.3,.2);put(t,box(m-12),.1,-.2)
            put(t,grelot(),.16 if b%2==0 else .08,.3)
            if b in(0,3,6):put(t,pizz(ac[(0,3,6).index(b)],.5),.3,-.3)
            if b==0:put(t,basse(r+12),.3)
        if mode=='joyeux':
            if m:put(t,box(m+12,.9),.2,.2);put(t,pizz(m,.4,.8),.35,.1)
            put(t,grelot(),.2 if b%2==0 else .11,.3)
            if b%2==1:put(t,pizz(ac[(b//2)%3]+12,.3),.25,-.3)
            if b in(0,4):put(t,basse(r+12+(7 if b==4 else 0)),.42)
            if b in(2,6):put(t,claque(),.12)
        if mode=='sourd':
            if b in(0,3,6):put(t,pizz(ac[(0,3,6).index(b)],.6,.2),.3,-.2)
            if b==0:put(t,basse(r+12,.9),.4);[put(t,cordes(q,8*e,.4,1100),.05,(j-1)*.4) for j,q in enumerate(ac)]
            if m and b==0:put(t,box(m+12),.12,.3)
            put(t,grelot(),.05,.3)
        if mode=='vide':
            if b==0:put(t,cordes(r+12,8*e,.3,700),.09)
            if m and b==0:put(t,box(m),.14)
        if mode in('braquage','grand'):
            G=mode=='grand'
            if b in(0,3,6):put(t,basse(r+(12 if b!=3 else 19)),.55);put(t,pizz(ac[(0,3,6).index(b)]+12,.35,.8),.32,-.25)
            put(t,bref(ac[b%3]+12),.05 if not G else .085,.25);put(t,grelot(),.15 if b%2==0 else .08,.35)
            if b in(0,6):put(t,tamb(),.42 if G else .3)
            if b==4:put(t,claque(),.3);put(t,tamb(.4,210,120),.2)
            if G:
                put(t+e/2,grelot(),.07,.35);put(t,pizz(ac[(b*2)%3]+24,.25,1),.14,.3)
                if m:put(t,cordes(m,.5,.03,3500),.12);put(t,box(m+12),.2,.2)
                if b==0:[put(t,cordes(q,8*e,.05,2200),.045,(j-1)*.5) for j,q in enumerate(ac)]
            elif m:put(t,pizz(m,.4,.9),.34,.15)
bloc(0,5.79,.193,'boite')                 # salon, maison pleine
for t0 in(5.95,6.95):put(t0,box(76),.14)
bloc(7.45,10.84,.2119,'sourd')            # le voeu
bloc(10.84,16.93,.169,'joyeux')           # le paradis
bloc(16.93,20.96,.21,'sourd')             # l'avion
for q in(56,59,62,65):put(20.96,cordes(q,3.0,.01,2400),.07);put(22.4,pizz(q+12,.5),.2)
bloc(22.4,24.1,.2125,'vide')
bloc(24.1,32.4,.2075,'sourd')             # la camionnette
for t0 in np.arange(25.15,32.3,.83):put(t0,tamb(.7,95,48),.22)
bloc(32.4,36.1,.2056,'vide');[put(t0,tamb(.6,90,45),.25) for t0 in np.arange(32.4,34.8,.82)]
r=T(1.1);put(35.0,f(rng.normal(0,1,len(r)),400,6000)*(r/r[-1])**3*.2)
bloc(36.12,44.49,.1744,'braquage')        # « Mais non » : la musique repart d'un coup
r=T(.7);put(43.79,f(rng.normal(0,1,len(r)),400,7000)*(r/r[-1])**2*.28)
bloc(44.49,47.47,.1656,'grand')           # la maison en coupe
put(47.47,tamb(1.6,80,34),.5);[put(47.47,cordes(q,3.2,.02,900),.07) for q in(45,52,57)]
for i,t0 in enumerate(np.arange(48.6,51.3,.41)):put(t0,tamb(.4,85,50),.14+.03*i);put(t0,pizz(57 if i%2 else 56,.4,.3),.22)
u=T(51.55-49.3);put(49.3,cordes(68,51.55-49.3,1.8,1800)*(1+.3*np.sin(2*np.pi*7*u)),.05);put(49.3,cordes(69,51.55-49.3,1.8,1800),.04)
put(0,cordes(57,CUT,.02,500),.045);put(0,cordes(45,CUT,.02,400),.05)     # fond continu, aucun trou
put(23.1,cordes(56,1.0,.8,2200),.09);put(23.1,cordes(59,1.0,.8,2200),.07)
k=int(CUT*sr);out[k-480:k]*=np.linspace(1,0,480)[:,None];out[k:]=0
# l'affiche : accord majeur et theme entier, joyeux
put(POST,tamb(2.2,75,28),.8);[put(POST,cordes(q,2.4,.03),.07,(j-1.5)*.4) for j,q in enumerate((57,61,64,69))]
CH=[(45,(57,61,64)),(42,(57,61,66)),(38,(57,62,66)),(40,(56,59,64))]
MEL=[76,None,None,73,None,None,71,None, 73,None,None,69,None,68,None,None, 74,None,None,78,None,None,76,None, 71,None,None,74,None,68,None,None]
bloc(POST+.0,60.55,.1615,'joyeux')
[put(60.55,cordes(q,1.5,.02),.07,(j-1.5)*.4) for j,q in enumerate((57,61,64,69))];put(60.55,box(81,1.5),.3);put(60.55,tamb(1.4,90,40),.5);put(60.55,basse(45,1.2),.5)
# petite reverberation de salle
ir=rng.normal(0,1,(int(sr*.9),2))*np.exp(-T(.9)*6)[:,None];w=np.stack([fftconvolve(out[:,c],ir[:,c])[:len(out)] for c in(0,1)],1);w=f(w.T,250,5000).T
o=out+w*.012;o[k:int(POST*sr)]=0;o=o[:N];o=np.tanh(o/np.percentile(abs(o),99.8)*.8)*.95
fi=int(.5*sr);o[-fi:]*=np.linspace(1,0,fi)[:,None]
wavfile.write('musique.wav',sr,(o*32767).astype(np.int16));print('musique ok')
