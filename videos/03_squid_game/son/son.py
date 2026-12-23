# Bruitages de la video 03 (Squid Game) + mixage avec la voix -> SORTIE.wav
# Usage : python3 son.py DUREE SORTIE [musique.wav gain]   (temps = temps du montage final, voix v2)
import numpy as np,sys
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=float(sys.argv[1]);N=int(sr*D);rng=np.random.default_rng(11)
fx=np.zeros((N+sr*3,2))
def f(x,lo=None,hi=None,o=2):
    s=butter(o,[lo,hi],'band',fs=sr,output='sos') if lo and hi else butter(o,lo,'high',fs=sr,output='sos') if lo else butter(o,hi,'low',fs=sr,output='sos')
    return sosfilt(s,x)
T=lambda d:np.arange(int(sr*d))/sr
nz=lambda d:rng.normal(0,1,int(sr*d))
def put(t,x,g=1,pan=0):
    i=int(t*sr);x=x[:len(fx)-i];fx[i:i+len(x)]+=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g
def boom(d=1.2,a=95,b=34,k=4):
    t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*18))/sr;return np.tanh(np.sin(ph)*np.exp(-t*k)*2.2)
def whoosh(d=.5,p=.7,lo=300,hi=3500):
    t=T(d)/d;e=np.where(t<p,(t/p)**3,((1-t)/(1-p))**1.5);return f(nz(d),lo,hi)*e
def clac(): t=T(.25);return np.tanh((f(nz(.25),1500,7000)*np.exp(-t*90)*2+np.sin(2*np.pi*95*t)*np.exp(-t*30))*1.5)
def clap_crowd(d,dens=60):
    x=np.zeros(int(sr*d))
    for i in range(int(d*dens)):
        j=rng.integers(0,len(x)-900);L=rng.integers(300,900);x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/6))*(.5+rng.random())
    return f(x,700,6000)
def murmur(d):
    x=sum(f(nz(d),180+i*90,260+i*110)*(.6+.4*np.sin(2*np.pi*(.3+.17*i)*T(d)+i)) for i in range(6));return x
def creak(d=1.2,f0=180):
    # vraie porte en bois : frottement de gond (impulsions irregulieres a 25-70 par s) qui fait resonner le bois du battant
    t=T(d);u=t/d
    rate=f0/4*(.55+.6*u+.25*np.sin(2*np.pi*1.3*t))*(1+.15*rng.normal(0,1,len(t)).cumsum()/len(t)**.5)
    ph=np.cumsum(np.clip(rate,8,None))/sr
    pk=np.diff(np.floor(ph),prepend=0)>0
    pulse=pk*(.6+.4*rng.random(len(t)))
    ir=sum(a*np.sin(2*np.pi*fr*T(.06))*np.exp(-T(.06)*dk) for fr,a,dk in ((210,1,55),(470,.7,70),(830,.45,90),(1350,.25,120)))
    x=fftconvolve(pulse,ir)[:len(t)]+f(nz(d),600,2500)*.04
    env=np.clip(u/.08,0,1)*np.clip((1-u)/.25,0,1)**.7
    x=f(x,120,2600)*env
    cl=f(nz(.05),1500,6000)*np.exp(-T(.05)*120)*.5   # petit clac du loquet au debut
    x[:len(cl)]+=cl
    return x/max(1e-9,abs(x).max())
def tick(hi=1):
    t=T(.06);return f(nz(.06),2500 if hi else 1800,8000)*np.exp(-t*160)+np.sin(2*np.pi*(2300 if hi else 1900)*t)*np.exp(-t*90)*.4
def thud(g=1): t=T(.6);return np.tanh((boom(.6,110,45,9)+f(nz(.6),100,1500)*np.exp(-t*30)*.8)*1.4)
def step(): t=T(.3);return f(nz(.3),90,1400)*np.exp(-t*30)+boom(.3,110,60,25)*.4
def leather(d=.8):
    x=np.zeros(int(sr*d))
    for i in range(int(d*90)):
        j=rng.integers(0,len(x)-300);L=rng.integers(60,260);x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/5))*rng.random()
    return f(x,400,3000)*np.sin(np.pi*T(d)/d)
def engine(d,stop):
    t=T(d);rpm=np.where(t<stop,32-8*t/stop,np.maximum(0,24*(1-(t-stop)/.35)));ph=2*np.pi*np.cumsum(rpm)/sr
    x=np.sin(ph)+.5*np.sin(2*ph+.3)+.3*np.sign(np.sin(3*ph));e=np.where(t<stop,1,np.maximum(0,1-(t-stop)/.4));return f(x,30,400)*e+f(nz(d),60,500)*e*.3
def drone(d,f0=55,g=1):
    t=T(d);x=sum(np.sin(2*np.pi*f0*k*t+k)*(.6/k) for k in (1,2,3))*(.7+.3*np.sin(2*np.pi*.15*t));return f(x+f(nz(d),40,300)*.4,30,600)*np.minimum(1,t/.3)*np.minimum(1,(d-t)/.3)*g
def ting(f0=2400): t=T(1.2);return (np.sin(2*np.pi*f0*t)+.5*np.sin(2*np.pi*f0*2.76*t))*np.exp(-t*4)
def clink(): t=T(.18);return (np.sin(2*np.pi*3100*t)+.6*np.sin(2*np.pi*5200*t)+f(nz(.18),3000,9000)*.5)*np.exp(-t*40)
def twang(f0=140): t=T(.9);return np.tanh(np.sin(2*np.pi*f0*t*(1+.02*np.exp(-t*8)))*np.exp(-t*5)*2)+f(nz(.9),2000,6000)*np.exp(-t*30)*.3
def breath(d=1.0): t=T(d)/d;return f(nz(d),300,2200)*np.sin(np.pi*t)**2
def hum(d,f0=60): t=T(d);return f(np.sign(np.sin(2*np.pi*f0*t))*.3+nz(d)*.05,80,900)
def buzz(d,g=1):t=T(d);return f(np.sign(np.sin(2*np.pi*100*t))*.4+nz(d)*.15,90,3000)*(.7+.3*np.sin(2*np.pi*3.1*t))
def slap():t=T(.25);return np.tanh((f(nz(.25),900,8000)*np.exp(-t*70)*2.5+f(nz(.25),200,1200)*np.exp(-t*40)))
def paper(d=.5,dens=40):
    x=np.zeros(int(sr*d))
    for i in range(int(d*dens)):
        j=rng.integers(0,len(x)-400);L=rng.integers(80,400);x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/4))*rng.random()
    return f(x,1500,9000)
def rumble(d):
    t=T(d);u=t/d;e=np.sin(np.pi*u)**1.4;x=f(nz(d),40,400)*e+f(nz(d),800,3000)*e*.25
    k=(np.mod(t*7.5,1)<.03).astype(float);x+=f(k*nz(d),300,4000)*e*1.5;return x
import json as _j
_a=_j.load(open('v1/mots.json'));_b=_j.load(open('mots.json'))
_o=[0]+[w[1] for w in _a]+[60];_n=[0]+[w[1] for w in _b]+[_b[-1][1]+60-_a[-1][1]]
W0=lambda t:float(np.interp(t,_o,_n))
_put=put
def put(t,x,g=1,pan=0):_put(W0(t),x,g,pan)
# ---------- 0-1,84 reveil : neons qui grésillent et s'allument
put(0,whoosh(.35,.2,200,3000),.35)
put(.12,clac(),.35);put(.2,buzz(.08),.3);put(.27,clac(),.4);put(.27,buzz(1.6),.12)
put(0,drone(1.9,44),.4)
# ---------- 1,84-8,56 dortoir : foule qui murmure
put(1.84,murmur(6.8)*np.minimum(1,T(6.8)/.3),.2)
for t0 in(1.84,3.2,4.76,6.36):put(t0-.06,whoosh(.14,.8,400,4000),.3)
put(4.76,whoosh(1.5,.5,300,2600),.18,.3)                               # panoramique
put(7.72,boom(1.6,90,30,3),.9);put(7.72,f(nz(.4),600,5000)*np.exp(-T(.4)*10),.35)   # 456
put(8.5,whoosh(.65,.5,150,1500),.5)                                     # couverture floue : souffle
# ---------- 9,1-10,85 metro : la rame passe, lettres
put(9.1,rumble(1.9),.6,.4);put(9.2,paper(1.5,25),.25,-.2)
put(10.85,f(nz(.2),200,2000)*np.exp(-T(.2)*20),.1)                     # silence soudain
put(12.3,whoosh(.12,.85,500,4000),.25);put(12.38,f(nz(.08),500,3000)*np.exp(-T(.08)*40),.2)  # mallette
put(14.12,slap()*.6,.35);put(14.14,f(nz(.15),1500,6000)*np.exp(-T(.15)*30),.2)               # carre de papier
put(15.24,slap(),1.0);put(15.24,boom(.5,150,70,12),.35)                 # la gifle
put(15.85,paper(1.95,60),.22);put(15.85,drone(1.96,58),.25)             # billets au ralenti
put(17.78,whoosh(.4,.75,300,3000),.35)                                  # la carte
for t0 in(19.79,20.55,21.81):put(t0,boom(1.2,110,40,5),.75);put(t0,f(nz(.12),2000,8000)*np.exp(-T(.12)*30),.25)
put=_put
def chime():t=T(1.6);return sum(np.sin(2*np.pi*fq*t)*np.exp(-t*3)*a for fq,a in ((784,1),(1568,.3),(2350,.15)))[:]
def steps(d,rate=6,lo=150,hi=2500,dens=1.0):
    x=np.zeros(int(sr*d));n=int(d*rate*dens)
    for i in range(n):
        j=int(rng.random()*(len(x)-sr*.2));L=int(sr*(.05+.05*rng.random()));x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/5))*(.4+.6*rng.random())
    return f(x,lo,hi)
def gun(): t=T(1.2);return np.tanh(f(nz(1.2),60,2500)*np.exp(-t*14)*3+boom(1.2,80,30,4)*1.2)
def servo(d): t=T(d);fr=180+120*np.sin(np.pi*t/d);ph=2*np.pi*np.cumsum(fr)/sr;return f(np.sign(np.sin(ph))*.3+np.sin(2*ph)*.3,100,2500)*np.sin(np.pi*t/d)**.5
def glass(n=30,d=3):
    x=np.zeros(int(sr*d))
    for i in range(n):
        j=int(rng.random()*(len(x)-sr*.3));fq=2800+2400*rng.random();L=int(sr*.25);tt=np.arange(L)/sr
        x[j:j+L]+=(np.sin(2*np.pi*fq*tt)+.4*np.sin(2*np.pi*fq*2.4*tt))*np.exp(-tt*28)*rng.random()
    return x
def heart(d,bpm=70):
    x=np.zeros(int(sr*d));k=60/bpm
    for t0 in np.arange(0,d-.4,k):
        for o,a in ((0,1),(.22,.6)):
            y=boom(.3,70,40,18)*a;i=int((t0+o)*sr);x[i:i+len(y)]+=y[:len(x)-i]
    return x
# ---------- la suite (temps de la nouvelle voix)
put(21.05,chime(),.35);put(21.6,chime()[:int(sr*1.2)]*.7,.2)                         # annonce des haut-parleurs
put(21.29,murmur(2.6)*np.minimum(1,T(2.6)/.3),.12)
put(22.36,whoosh(.12,.8,400,4000),.25)
put(23.98,boom(1.4,60,28,2.5),.7);put(24.0,rumble(1.2)*.6,.4);put(24.0,f(nz(.15),800,5000)*np.exp(-T(.15)*25),.3)   # la porte immense
put(24.66,whoosh(.12,.85,400,4000),.25)
put(24.7,steps(4.6,14,120,2200),.22);put(26.06,whoosh(.12,.85,400,4000),.25);put(27.74,whoosh(.12,.85,400,4000),.25)
put(29.3,whoosh(.3,.8,200,3000),.3);put(29.34,f(nz(1.8),200,1200)*.25*np.sin(np.pi*T(1.8)/1.8),.2)   # le terrain : air immense
put(31.08,boom(1.8,55,26,2),.6)                                                        # la poupee
put(32.78,steps(1.5,40,100,2600,1),.45);put(32.78,f(nz(1.5),500,4000)*.15,.2)          # tu cours
put(34.3,servo(.95),.35);put(35.25,f(nz(.08),400,3000)*np.exp(-T(.08)*40),.35)         # la tete qui tourne
put(35.36,boom(1.0,120,60,5),.5);put(35.36,hum(1.3,120)*np.minimum(1,T(1.3)/.05),.12)  # les yeux s'allument
put(36.7,heart(1.8,80),.55);put(36.9,breath(1.2),.18)                                  # le mec a bouge : silence, coeur
put(38.52,gun(),.55);put(38.95,thud(),.55);put(38.97,f(nz(.6),300,3000)*np.exp(-T(.6)*7),.3)   # coup de feu etouffe, chute dans le sable
put(39.7,whoosh(1.4,.6,150,1800),.3)
put(41.1,whoosh(.15,.8,400,4000),.25);put(41.2,glass(55,4.9),.25);put(41.2,paper(4.9,30),.12)   # billets qui tombent dans le verre
put(44.33,whoosh(.12,.8,400,4000),.2)
put(46.05,whoosh(.15,.8,300,3000),.25);put(46.1,steps(1.6,3,80,900),.5)                 # les gardes
for t0 in(47.75,48.33,48.9):put(t0,boom(.9,110,40,6),.35);put(t0,f(nz(.1),2000,8000)*np.exp(-T(.1)*30),.2)
put(50.12,f(nz(.3),200,2000)*np.exp(-T(.3)*12),.1);put(50.5,breath(1.3),.15)            # la nuit
put(51.86,steps(1.4,3,70,700),.45)
for t0 in(53.35,53.57,53.79):put(t0,boom(1.0,100,40,6),.4)                              # symboles sur le mur
POSTER=54.55
put(POSTER-.03,boom(1.3,70,24,3.5),.9);put(POSTER-.03,f(nz(.3),500,6000)*np.exp(-T(.3)*10),.3)  # l'affiche
fx[int(54.08*sr):int(POSTER*sr)]=0                                                       # noir et silence
# ---------- voix + mixage (+ musique optionnelle)
v=np.frombuffer(__import__('subprocess').run(['ffmpeg','-v','error','-i','voix.wav','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32).astype(float)
v=np.pad(v,(0,max(0,len(fx)-len(v))))[:len(fx)]
env=np.sqrt(np.maximum(0,fftconvolve(v**2,np.ones(int(sr*.15))/int(sr*.15),'same')));duck=1-.85*np.clip(env/.04,0,1)
duck=fftconvolve(duck,np.ones(int(sr*.08))/int(sr*.08),'same')
fx=f(fx.T,70,None).T                                   # pas de grave inutile sous la voix (telephone)
vp=v+f(v,1800,4500)*.5                                   # presence de la voix (+3 dB vers 2-4 kHz)
m=fx*duck[:,None]*.3+np.stack([vp,vp],1)
if len(sys.argv)>3:
    _,mu=wavfile.read(sys.argv[3]);mu=mu.astype(float)/32768;mu=np.pad(mu,((0,max(0,len(m)-len(mu))),(0,0)))[:len(m)]
    d2=1-.8*np.clip(env/.04,0,1);d2=fftconvolve(d2,np.ones(int(sr*.12))/int(sr*.12),'same')
    mu=f(mu.T,70,None).T;m+=mu*d2[:,None]*float(sys.argv[4])
m[int(54.08*sr):int(54.55*sr)]=0
m=m[:N];m=m/max(1e-6,abs(m).max())*.93
wavfile.write(sys.argv[2],sr,(m*32767).astype(np.int16));print('ok',D)
