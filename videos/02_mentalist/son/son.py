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
    t=T(d);fr=f0*(1+.25*np.sin(2*np.pi*.8*t)+.08*rng.normal(0,1,len(t)).cumsum()/sr**.5*0);ph=np.cumsum(fr)/sr
    pulse=(np.sin(2*np.pi*ph)>.96).astype(float);x=fftconvolve(pulse,np.exp(-T(.012)*500)*np.sin(2*np.pi*900*T(.012)))[:len(t)]
    return f(x,300,3500)*np.sin(np.pi*t/d)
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
put(9.8,creak(1.15,160),.45,-.2)
for k in range(2):put(11.15+k*.55,step(),.4,-.1)
# 12,3 le smiley : silence total, puis choc sur "rouge"
fx[int(12.3*sr):int(13.26*sr)]=0
put(13.19,whoosh(.09,.9,500,5000),.5);put(13.28,boom(2.2,85,28,2.2),1.0);put(13.28,f(nz(.5),600,5000)*np.exp(-T(.5)*9),.45)
# ---------- voix + mixage (les bruits baissent quand la voix parle)
v=np.frombuffer(__import__('subprocess').run(['ffmpeg','-v','error','-i','voix.wav','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32).astype(float)
v=np.pad(v,(0,max(0,len(fx)-len(v))))[:len(fx)]
env=np.sqrt(np.maximum(0,fftconvolve(v**2,np.ones(int(sr*.15))/int(sr*.15),'same')));duck=1-.7*np.clip(env/.05,0,1)
duck=fftconvolve(duck,np.ones(int(sr*.08))/int(sr*.08),'same')
vv=v*1.0;m=fx*duck[:,None]*.45+np.stack([vv,vv],1)
m=m[:N];m=m/max(1e-6,abs(m).max())*.93
wavfile.write('mix_debut.wav',sr,(m*32767).astype(np.int16));print('ok',D)
