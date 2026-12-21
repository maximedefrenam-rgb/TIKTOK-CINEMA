# Bruitages de la video 01 (sans musique) + mixage avec la voix -> son/mix.wav
import numpy as np,json,math
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
CARTE=json.load(open('carte.json'))  # temps des plans d'origine (v1) -> montage actuel
def MF(t):  # None = bruit d'une partie de plan coupee au montage
    for c,d in zip(CARTE,CARTE[1:]+[None]):
        if d is None or t<d['a0']:
            if t>c['b0']+.05 and d is not None:return d['a1']-(d['a0']-t) if d['a0']-t<=.5 else None  # souffle juste avant une coupe : reste colle a la coupe
            return c['a1']+(t-c['a0'])*c.get('k',(c['b1']-c['a1'])/(c['b0']-c['a0']))
sr=48000;D=CARTE[-1]['b1'];N=int(sr*D);rng=np.random.default_rng(7)
dry=np.zeros((N+sr*3,2));wet=np.zeros((N+sr*3,2))
def f(x,lo=None,hi=None,o=2):
    s=butter(o,[lo,hi],'band',fs=sr,output='sos') if lo and hi else butter(o,lo,'high',fs=sr,output='sos') if lo else butter(o,hi,'low',fs=sr,output='sos')
    return sosfilt(s,x)
def put(t,x,g=1,pan=0,w=.25):
    t=MF(t)
    if t is None or t<0:return
    i=int(t*sr);x=x[:len(dry)-i];q=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g;dry[i:i+len(x)]+=q;wet[i:i+len(x)]+=q*w
T=lambda d:np.arange(int(sr*d))/sr
nz=lambda d:rng.normal(0,1,int(sr*d))
def boom(d=1.2,a=95,b=34,k=4):
    t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*18))/sr;return np.tanh(np.sin(ph)*np.exp(-t*k)*2.2)
def shot():
    t=T(.9);n=nz(.9);return np.tanh((n*np.exp(-t*45)*1.8+f(n,hi=900)*np.exp(-t*9)*2.5)+boom(.9,160,45,7)*1.1)
def whoosh(d=.5,p=.7,lo=300,hi=3500):
    t=T(d)/d;e=np.where(t<p,(t/p)**3,((1-t)/(1-p))**1.5);return f(nz(d),lo,hi)*e
def clang(d=1.8,k=1.0):
    t=T(d);x=sum(a*np.sin(2*np.pi*q*k*t+i)*np.exp(-t*kk) for i,(q,a,kk) in enumerate([(187,1,3),(311,.8,3.5),(523,.7,4),(788,.55,5),(1210,.45,7),(1873,.35,10),(2960,.25,15)]))
    return np.tanh(x*.7+nz(d)*np.exp(-t*60)*1.2)
def knock(d=.5,fr=180):  # bois (marteau du juge)
    t=T(d);return np.tanh((np.sin(2*np.pi*fr*t)*np.exp(-t*22)+f(nz(d),200,2500)*np.exp(-t*70)*1.5)*2)
def step(d=.25,g=1):
    t=T(d);return f(nz(d),80,1800)*np.exp(-t*38)+boom(d,120,60,30)*.5
def crackle(d,dens):
    x=np.zeros(int(sr*d))
    for i in range(int(d*dens)):
        j=rng.integers(0,len(x)-400);L=rng.integers(40,300);x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/4))*rng.random()
    return f(x,1500,9000)
def hum(d,fr=60):
    t=T(d);x=sum(np.sin(2*np.pi*fr*h*t)/h for h in(1,2,3,5,7));return np.tanh(x*1.5)*.5+f(nz(d),2000,6000)*.04
def breath(d=1.2):
    t=T(d)/d;e=np.sin(np.pi*t)**2;return f(nz(d),250,1800)*e
# ----- ambiances (pas de musique)
room=f(nz(D),40,300)*.12;put(0,room,.5,0,.1)
# P01 banque
put(.36,shot(),.95,.1,.6);put(.98,shot(),.95,.1,.6)
for i in range(26):put(.5+rng.random()*1.9,f(nz(.03),1500,7000)*np.exp(-np.arange(int(sr*.03))/220),.12*rng.random()+.03,rng.random()*1.4-.7)
# P02 police
put(2.2,whoosh(.37,.85),.45);put(2.567,boom(1.0,90,34,4),.75)
tt=T(2.0);sir=np.sin(2*np.pi*np.cumsum(620+260*np.sin(2*np.pi*1.35*tt))/sr);put(2.6,f(np.tanh(sir*1.5),400,1800)*np.minimum(1,tt/.1)*np.minimum(1,(2.0-tt)/.3),.07,.2,.8)
# P03 couverture floue
put(4.2,whoosh(.37,.9),.55);put(4.567,boom(1.1,120,36,4),.85);put(4.567,f(nz(.3),900,4000)*np.exp(-T(.3)*12),.35)
# P04 l'arme tombe
put(6.55,f(nz(.08),800,5000)*np.exp(-T(.08)*40),.15)
y0=1.0;tl=math.sqrt((y0-.02)/4.9);tland=5.267+1.3+tl
put(tland,clang(.6,2.6),.32,.25,.5);put(tland+.07,clang(.35,3.1),.14,.25,.5);put(tland+.16,clang(.2,3.4),.07,.25,.5)
for i in range(40):put(5.3+rng.random()*3.5,f(nz(.12),2000,8000)*np.exp(-T(.12)*25),.015+.02*rng.random(),rng.random()*1.4-.7)
# P05 marche vers les phares : pas, puis surexposition
s0=8.9
def zf(t):x=min(max((t+.7)/4.2,0),1);x=x*x*(3-2*x);return -2.9+2.8*x
last=None
for k in range(int(3.5*30)):
    t=k/30;ph=(zf(t)+2.9)*6.8;c=int(ph/math.pi)
    if last is not None and c!=last:put(s0+t,step(),.35,.15*(-1)**c,.3)
    last=c
put(s0+3.6,f(nz(1.4),150,2000)*np.linspace(0,1,int(sr*1.4))**2,.18)
tt=T(5.0);put(s0,f(np.tanh(np.sin(2*np.pi*np.cumsum(620+260*np.sin(2*np.pi*1.35*tt))/sr)*1.5),400,1800)*np.minimum(1,tt/.5),.025,-.3,.9)
# P06 parloir : impact doux, porte lointaine, pas du gardien
s0=13.9;put(s0-.3,whoosh(.32,.9),.3);put(s0,boom(1.0,70,32,4),.5);put(s0+.25,f(clang(1.2,.6),hi=1200),.12,-.4,.9)
for k in range(140):
    t=k/30;c=int(((-2.5+5*min(max((t-.4)/3.4,0),1))*4.2+20)/math.pi)
    if k and c!=pc and .45<t<3.75:put(s0+t,f(step(),hi=1500),.13,-.6+.3*t,.6)
    pc=c
# P07 chaise : la lampe s'allume, bourdonnement, coupure
s0=18.167;put(s0+.12,boom(.5,160,60,14),.5);put(s0+.12,f(nz(.05),1000,6000)*np.exp(-T(.05)*60),.4)
h=hum(4.45);h*=np.minimum(1,T(4.45)/.05);put(s0+.12,f(h,hi=3000),.09,0,.4)
put(s0+2.8,crackle(.14,500),.55);put(s0+2.8,np.zeros(1),0)
# P08 tribunal : marteau
s0=22.767;put(s0-.3,whoosh(.32,.9),.35);put(s0,boom(1.2,60,30,3),.4)
put(s0+1.2,whoosh(.35,.95,200,2500),.25);put(s0+1.55,knock(.6,170),.9,0,.9);put(s0+1.55,boom(1.6,110,32,3),.85);put(s0+1.55,knock(.4,240),.25,0,1)
# P09 grille
s0=26.267;tt=T(.67);put(s0+.95,f(nz(.67),400,3000)*(.3+.7*(tt/.67))*(.6+.4*np.sin(2*np.pi*31*tt)),.18)
put(s0+1.37,clang(1.8),.8,0,.7);put(s0+1.37,boom(1.3,120,38,4),.9)
# P10 coursives : rumeur, sifflets, barreaux frappes
s0=28.1;mur=f(nz(3.65),200,900)*(.5+.5*np.sin(2*np.pi*.7*T(3.65)))**2;mur*=np.minimum(1,T(3.65)/.4)*np.minimum(1,(3.65-T(3.65))/.3);put(s0,mur,.22,0,.8)
put(s0-.3,whoosh(.32,.9),.3);put(s0,boom(1.0,80,32,4),.5)
for t,fr in((1.1,1900),(2.3,2300)):tt=T(.5);put(s0+t,np.sin(2*np.pi*np.cumsum(fr+500*np.sin(np.pi*tt/.5))/sr)*np.sin(np.pi*tt/.5)**2,.05,.5,1)
for i in range(7):put(s0+.6+i*.42+rng.random()*.15,clang(.4,1.7+rng.random()),.07,rng.random()*1.6-.8,.9)
for k in range(8):put(s0+.2+k*.45,step(),.2,0,.3)
# P11 dos : souffle, balayage de lumiere
s0=31.767;put(s0-.3,whoosh(.32,.9),.3);put(s0,boom(1.2,60,30,3),.45);put(s0+3.2,whoosh(1.7,.5,200,1500),.22)
# P12 les lignes s'allument : gresillement
s0=36.933;c=crackle(3.6,260)*np.minimum(1,T(3.6)/.3);put(s0+.2,c,.35,0,.4);put(s0+.2,f(hum(3.6,50),hi=1500)*np.linspace(0,1,int(sr*3.6)),.05)
# P13 plongee : aspiration puis impact
s0=41.2;tt=T(2.5);x=f(nz(2.5),200,5000)*(tt/2.5)**2.5;put(s0,x,.45,0,.5);put(s0+2.1,whoosh(.4,.95),.4)
put(43.7,boom(2.0,130,30,2.4),.9);put(43.7,clang(1.5,.5),.18,0,.8)
# P14 murs qui sortent : grondement
s0=43.7;tt=T(2.4);r=f(nz(2.4),30,250)*np.sin(np.pi*tt/2.4)**.7;put(s0+.35,np.tanh(r*3)*.6,.8,0,.3);put(s0+.35,f(nz(2.4),300,1500)*np.sin(np.pi*tt/2.4),.06,0,.3)
# P15 chemin : ronflement electrique qui monte, coupure seche
s0=48.167;d=2.63;tt=T(d);ph=np.cumsum(70+90*tt/d)/sr;z=f(np.tanh(np.sin(2*np.pi*ph)*3+.3*np.sin(2*np.pi*ph*3)),hi=2500)*np.minimum(1,tt/.1);put(s0,z,.2,0,.4)
put(s0+d,boom(1.4,140,32,3.5),.95);put(s0+d,crackle(.12,800),.6);put(s0+d+.02,clang(1.0,.8),.2)
# P16 ombre geante : grave lourd, deux pas immenses
s0=52.867;tt=T(3.8);put(s0,f(nz(3.8),25,120)*np.minimum(1,tt/1.5)*1.5,.6,0,.3)
for t in(.7,1.8,2.8):put(s0+t,boom(1.4,50,25,3),.7,0,.5)
# P17 souffle dans ton dos
s0=56.667;put(s0,boom(1.0,60,30,3),.35);put(s0+.9,breath(1.3),.12,-.5,.2);put(s0+2.3,breath(1.1),.2,-.3,.15);put(s0+2.6,f(nz(.3),1500,6000)*np.sin(np.pi*T(.3)/.3),.05,-.2,.2)
put(s0+3.9,f(nz(.6),60,400)*np.linspace(1,0,int(sr*.6)),.25)
# P19 titre : enorme impact ; P20 couverture nette
put(61.733,whoosh(.22,.97),.7);put(61.95,boom(2.2,130,28,2.2),1.2);put(61.95,clang(2.2),.3,0,.8);put(61.95,shot(),.4)
put(64.0,boom(1.5,70,30,3),.4)
# ----- mixage
ir=rng.normal(0,1,(int(sr*1.6),2))*np.exp(-T(1.6)*3.5)[:,None];ir/=np.sqrt((ir**2).sum(0))
fx=dry[:N]+np.stack([fftconvolve(f(wet[:,c],lo=150),ir[:,c])[:N] for c in(0,1)],1)*.6
fx=np.tanh(fx*.9)
_,v=wavfile.read('voix_calee.wav');v=v.astype(np.float32)/32768;v=np.pad(v,(0,max(0,N-len(v))))[:N]
v=f(v,lo=90,o=2);v=v+.35*f(v,2500,5000)            # voix plus claire sur telephone
env=np.sqrt(np.maximum(0,fftconvolve(v**2,np.ones(int(sr*.15))/int(sr*.15),'same')));duck=1-.6*np.clip(env/(env.max()*.25),0,1)
m=fx*duck[:,None]*.55+v[:,None]*1.0
nr=[c for c in CARTE if c['n']=='p18_noir'][0];a,b=int(nr['a1']*sr),int(nr['b1']*sr);m[a:b]=0                   # demi-seconde de silence complet
m[-int(.4*sr):]*=np.linspace(1,0,int(.4*sr))[:,None]
m*=.95/abs(m).max();wavfile.write('mix.wav',sr,(m*32767).astype(np.int16))
print('ok',round(len(m)/sr,2))
