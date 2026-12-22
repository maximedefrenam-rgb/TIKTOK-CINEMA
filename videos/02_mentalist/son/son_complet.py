# Bruitages de la video 02 (pas de musique : elle est ajoutee sur TikTok) + mixage avec la voix -> mix.wav
# Usage : python3 son.py DUREE   (temps = temps du montage final)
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
import json as _j,os as _o
_C=_j.load(open('carte_v7.json')) if _o.path.exists('carte_v7.json') else [(0,0),(99,99)]
Wt=lambda t:float(np.interp(t,[x for x,_ in _C],[y for _,y in _C]))   # temps du montage v6 -> temps de la voix v7
def put(t,x,g=1,pan=0):
    i=int(Wt(t)*sr);x=x[:len(fx)-i];fx[i:i+len(x)]+=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g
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
# ---------- 0-0,95 plateau : public qui murmure, les projecteurs claquent un par un, la camera fonce
put(0,murmur(3.55)*np.minimum(1,T(3.55)/.05),.22)
for i in range(6):put(.05+.09*i,clac(),.6,(i-2.5)*.25)
put(0,whoosh(.8,.55,250,2500),.35)
# 0,95 contrechamp : petit impact du zoom, applaudissements qui montent
put(.91,whoosh(.12,.8,400,4000),.4);put(.95,boom(.6,120,50,9),.4)
ap=clap_crowd(2.6,140);e=np.minimum(1,T(2.6)/.4);put(.95,ap*e,.5)
# 2,05 la carte glisse ; 3,55 coupure seche
put(2.7,f(nz(.35),3000,9000)*np.sin(np.pi*T(.35)/.35),.18,.3)
fx[int(3.55*sr):int(3.57*sr)]*=np.linspace(1,0,int(.02*sr))[:,None];fx[int(3.57*sr):int(4.15*sr)]=0
put(3.4,whoosh(.5,.45,200,2200),.55);put(3.57,boom(.8,70,30,5),.4)
# 4,15 salon : la tele (le plateau, etouffe), zoom vers l'ecran
tv=f(clap_crowd(2.75,60)*.6+murmur(2.75)*.5,250,1800)+f(nz(2.75),3000,6000)*.03;put(4.15,tv,.28,-.1)
put(4.95,whoosh(.16,.85,300,3500),.45);put(5.11,boom(.6,100,45,9),.35)
# 6,30 la main se crispe (cuir)
put(6.32,leather(.6),.5,.3)
# 6,88 la voiture : moteur qui s'arrete, portiere
put(6.88,engine(1.0,.45),.55);put(7.95,thud(),.55,.2);put(7.93,f(nz(.08),1500,6000)*np.exp(-T(.08)*50),.25,.2)
# 8,35 couloir : tic-tac
for k in range(4):put(8.5+k*.9,tick(k%2==0),.32,.35)
put(8.35,whoosh(.5,.3,200,1800),.35)
# 9,65 la porte grince ; 11,0 pas dans l'encadrement
put(9.8,creak(1.15,160),.14,-.2)
for k in range(2):put(11.15+k*.55,step(),.4,-.1)
# 12,3 le smiley : silence total, puis choc sur "rouge"
fx[int(12.3*sr):int(13.26*sr)]=0
put(13.19,whoosh(.09,.9,500,5000),.5);put(13.28,boom(2.2,85,28,2.2),1.0);put(13.28,f(nz(.5),600,5000)*np.exp(-T(.5)*9),.45)
# ---------- LA SUITE (temps du montage final, voix v6)
def drone(d,f0=55,g=1):
    t=T(d);x=sum(np.sin(2*np.pi*f0*k*t+k)*(.6/k) for k in (1,2,3))*(.7+.3*np.sin(2*np.pi*.15*t));return f(x+f(nz(d),40,300)*.4,30,600)*np.minimum(1,t/.3)*np.minimum(1,(d-t)/.3)*g
def ting(f0=2400): t=T(1.2);return (np.sin(2*np.pi*f0*t)+.5*np.sin(2*np.pi*f0*2.76*t))*np.exp(-t*4)
def clink(): t=T(.18);return (np.sin(2*np.pi*3100*t)+.6*np.sin(2*np.pi*5200*t)+f(nz(.18),3000,9000)*.5)*np.exp(-t*40)
def twang(f0=140): t=T(.9);return np.tanh(np.sin(2*np.pi*f0*t*(1+.02*np.exp(-t*8)))*np.exp(-t*5)*2)+f(nz(.9),2000,6000)*np.exp(-t*30)*.3
def breath(d=1.0): t=T(d)/d;return f(nz(d),300,2200)*np.sin(np.pi*t)**2
def hum(d,f0=60): t=T(d);return f(np.sign(np.sin(2*np.pi*f0*t))*.3+nz(d)*.05,80,900)
# transitions : petit souffle sur chaque coupe
for c in [15.95,18.75,20.40,22.30,23.70,25.55,27.0,28.4,29.9,32.15,34.85,37.0,38.6,40.35,42.2,44.6,45.85,48.45,50.15,52.05,54.75,57.05]:put(c-.12,whoosh(.22,.7,300,3500),.22)
put(13.97,drone(4.6,49),.5)                                               # assis sous le smiley, puis la fenetre
put(15.95,f(nz(2.8),150,900)*.5*np.sin(np.pi*T(2.8)/2.8),.25,.4)            # vent dehors
for k in range(2):put(18.85+k*.85,tick(k%2==0),.3,.3)                       # insomnie : horloge
for k in range(5):put(20.5+k*.36,step(),.45)                                # tu chasses : pas rapides
put(21.42,boom(.9,90,40,6),.45)
for k in range(6):put(22.3+.15+.17*k,clac(),.45,(2.5-k)*.25)             # les projecteurs s'eteignent
put(23.45,f(nz(.5),80,600)*np.exp(-T(.5)*6),.35)
put(24.36,thud(),.35);put(24.4,clink(),.25)                              # l'insigne
put(25.55,drone(4.4,62),.3)
for t0 in (26.55,27.95,29.35):put(t0,ting(2200),.18);put(t0-.05,whoosh(.12,.8,1500,7000),.25)   # arret sur image + cercle
put(27.0,f(nz(1.4),40,200)*(.5+.5*np.sin(2*np.pi*9*T(1.4))),.2)               # la table qui vibre
put(29.9,hum(2.25),.05,.5);put(29.9,f(nz(.2),2000,7000)*np.exp(-T(.2)*20),.2,.5)   # camera de surveillance
put(32.15,murmur(2.7)*.6,.18)                                             # le bureau, les flics
for k in range(3):put(34.95+k*.7,clink(),.35,.2)                            # la cuillere dans la tasse
put(37.0,drone(1.6,52),.3)
put(38.6,whoosh(.9,.9,200,1500),.25);put(39.78,thud(),.7);put(39.78,boom(1.2,80,32,4),.5)   # le coupable craque
fx[int(40.4*sr):int(40.89*sr)]*=.25
put(40.35,whoosh(1.6,.85,200,2500),.35)                                    # recul sur le mur
for k,t0 in enumerate((41.5,41.85,42.1)):put(t0,twang(120+k*35),.35,(k-1)*.4)   # les fils se tendent
put(42.27,boom(2.0,70,26,2.5),.7)
put(44.14,boom(1.5,95,35,3.5),.6);put(44.1,whoosh(.1,.9,600,5000),.4)      # un smiley
put(45.85,f(nz(2.6),100,700),.12);put(45.85,f(np.sin(2*np.pi*3*T(2.6))*nz(2.6),300,1500),.06)
for k in range(5):put(45.95+k*.5,step(),.35)
put(47.73,boom(1.6,75,28,3),.75)                                          # quelqu'un meurt
put(48.45,murmur(1.7),.18);put(50.15,murmur(1.9)*.5,.15)
put(50.92,whoosh(.15,.85,400,4000),.3);put(51.0,boom(.5,110,50,10),.3)
put(52.05,f(nz(2.7),150,900)*.6,.18,-.3);put(52.3,creak(.6,240),.08)
put(54.75,drone(3.4,46),.45)
put(57.05,breath(1.1),.55,-.4);put(57.7,whoosh(.4,.8,200,1800),.3)
fx[int(Wt(58.17)*sr):int(Wt(58.72)*sr)]=0                                           # noir et silence complet
put(58.72,boom(3.0,70,24,1.6),1.2);put(58.72,f(nz(.6),400,6000)*np.exp(-T(.6)*8),.6);put(58.7,whoosh(.06,.9,800,6000),.5)
# ---------- voix + mixage (les bruits baissent quand la voix parle)
v=np.frombuffer(__import__('subprocess').run(['ffmpeg','-v','error','-i','voix.wav','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32).astype(float)
v=np.pad(v,(0,max(0,len(fx)-len(v))))[:len(fx)]
env=np.sqrt(np.maximum(0,fftconvolve(v**2,np.ones(int(sr*.15))/int(sr*.15),'same')));duck=1-.7*np.clip(env/.05,0,1)
duck=fftconvolve(duck,np.ones(int(sr*.08))/int(sr*.08),'same')
vv=v*1.0;m=fx*duck[:,None]*.45+np.stack([vv,vv],1)
if len(sys.argv)>3:   # musique (musique.py) : baisse d'environ 9 dB sous la voix
    r_,mu=wavfile.read(sys.argv[3]);mu=mu.astype(float)/32768;mu=np.pad(mu,((0,max(0,len(m)-len(mu))),(0,0)))[:len(m)]
    md=1-.65*np.clip(env/.05,0,1);md=fftconvolve(md,np.ones(int(sr*.12))/int(sr*.12),'same')
    m=m+mu*md[:,None]*float(sys.argv[4] if len(sys.argv)>4 else .3)
m=m[:N]
if D>58.8:
    i0,i1=int(Wt(58.17)*sr),int(Wt(58.71)*sr);m[i0-480:i0]*=np.linspace(1,0,480)[:,None];m[i0:i1]=0
m=m/max(1e-6,abs(m).max())*.93
wavfile.write(sys.argv[2] if len(sys.argv)>2 else 'mix_debut.wav',sr,(m*32767).astype(np.int16));print('ok',D)
