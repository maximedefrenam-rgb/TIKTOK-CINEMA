import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=13.4;N=int(sr*D);rng=np.random.default_rng(5);dry=np.zeros((N+sr*3,2));wet=np.zeros((N+sr*3,2))
def f(x,lo=None,hi=None,o=2):
    if lo and hi:s=butter(o,[lo,hi],'band',fs=sr,output='sos')
    elif lo:s=butter(o,lo,'high',fs=sr,output='sos')
    else:s=butter(o,hi,'low',fs=sr,output='sos')
    return sosfilt(s,x)
def put(t,x,g=1,pan=0,w=.25):
    i=int(t*sr);x=x[:len(dry)-i];q=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g;dry[i:i+len(x)]+=q;wet[i:i+len(x)]+=q*w
T=lambda d:np.arange(int(sr*d))/sr
def boom(d=1.2,a=95,b=34,k=4):
    t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*18))/sr;return np.tanh(np.sin(ph)*np.exp(-t*k)*2.2)
def shot():
    t=T(.9);n=rng.normal(0,1,len(t));return np.tanh((n*np.exp(-t*45)*1.8+f(n,hi=900)*np.exp(-t*9)*2.5)+boom(.9,160,45,7)*1.1)
def whoosh(d=.5,p=.7):
    t=T(d)/d;e=np.where(t<p,(t/p)**3,((1-t)/(1-p))**1.5);n=rng.normal(0,1,len(t));return f(n,300,3500)*e
def clang(d=1.8):
    t=T(d);x=sum(a*np.sin(2*np.pi*q*t+i)*np.exp(-t*k) for i,(q,a,k) in enumerate([(187,1,3),(311,.8,3.5),(523,.7,4),(788,.55,5),(1210,.45,7),(1873,.35,10),(2960,.25,15)]))
    return np.tanh(x*.7+rng.normal(0,1,len(t))*np.exp(-t*60)*1.2)
def saw(fr,d,det=(0,.12,-.11)):
    t=T(d);return sum(2*((fr*2**(c/12)*t+i*.37)%1)-1 for i,c in enumerate(det))/len(det)
def braam(d=2.6,fr=36.7):
    t=T(d);x=np.tanh((saw(fr,d)+.8*saw(fr*2,d)+.5*saw(fr*3,d))*1.6);return f(x,hi=900)*np.minimum(1,t/.03)*np.exp(-t*1.25)
# bed
t=T(D);bed=f(saw(36.7,D)+.5*saw(55,D),hi=170)*(.35+.25*np.clip(t/8,0,1));bed[(t>10.85)&(t<11.32)]*=.05;put(0,bed,.35)
# string pulse, 132 bpm sixteenth feel, stops before the title
notes=[146.8,146.8,174.6,146.8,220,146.8,174.6,164.8];st=60/132/2;k=0;q=0.0
while q<10.85:
    if q>2.35:
        d=.2;fr=notes[k%8]*(1 if q<8.5 else 2);x=f(saw(fr,d),180,2200+1500*(q/11))*np.exp(-T(d)*13);put(q,x,.13+.17*q/11,.35*(-1)**k,.35)
        if k%4==0:put(q,boom(.45,80,42,9),.42 if q<8.5 else .62)
    q+=st;k+=1
put(.36,shot(),.95,.1,.6);put(.98,shot(),.95,.1,.6)
for i in range(26):put(.5+rng.random()*1.8,f(rng.normal(0,1,1500),1500,7000)*np.exp(-np.arange(1500)/220),.12*rng.random()+.03,rng.random()*1.4-.7)
put(2.05,whoosh(.45,.8),.5);put(2.4,boom(),.85);put(2.4,braam(2.0),.33)
tt=T(2.1);sir=np.sin(2*np.pi*np.cumsum(620+260*np.sin(2*np.pi*1.35*tt))/sr);put(2.4,f(np.tanh(sir*1.5),400,1800)*np.minimum(1,tt/.1)*np.minimum(1,(2.1-tt)/.3),.085,.2,.8)
x=whoosh(.42,.93);put(4.5,x,.5,.4);put(4.92,clang(),.8,0,.7);put(4.92,boom(1.3,120,38,4),.9)
put(5.0,f(rng.normal(0,1,2600),900,4000)*np.exp(-np.arange(2600)/300),.4);
put(5.9,whoosh(.35,.85),.4);put(6.2,boom(1,70,34,5),.6)
tt=T(2.3);z=f(rng.normal(0,1,len(tt)),2500,9000)*(.4+.6*(np.sin(2*np.pi*47*tt)>.2))*np.interp(tt,[0,.25,1.6,1.9,2.3],[0,.7,1,.2,0]);put(6.2,z,.10,0,.4)
r=f(saw(73.4,2.3),hi=2500)*(tt/2.3)**2.5;put(6.2,r,.22);put(7.95,whoosh(.55,.96),.65)
put(8.5,braam(2.9),.75,0,.4);put(8.5,boom(1.6,110,32,3),1);
n=f(rng.normal(0,1,int(sr*1.1)),hi=240)*np.linspace(1,0,int(sr*1.1))**1.2;put(8.65,n,1.3)
for i in range(9):put(9.1+i*.19,np.sin(2*np.pi*(880 if i%2 else 1174)*T(.09))*np.exp(-T(.09)*45),.13,-.3+.07*i,.6)
put(10.55,whoosh(.77,.97),.8);put(11.32,braam(2.6,36.7),1.0,0,.5);put(11.32,boom(2,130,30,2.4),1.2);put(11.32,clang(2),.28,0,.8);put(11.32,shot(),.35)
ir=rng.normal(0,1,(int(sr*1.9),2))*np.exp(-T(1.9)*3.2)[:,None];ir/=np.sqrt((ir**2).sum(0));w=np.stack([fftconvolve(f(wet[:,c],lo=140),ir[:,c])[:N] for c in(0,1)],1)
m=np.tanh((dry[:N]+w*.75)*.95);m[-int(.35*sr):]*=np.linspace(1,0,int(.35*sr))[:,None];m*=.89/abs(m).max()
wavfile.write('s.wav',sr,(m*32767).astype(np.int16));print(np.sqrt((m**2).mean()))
