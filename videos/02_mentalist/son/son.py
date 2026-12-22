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
# ---------- 0-1,40 plateau : public qui murmure, les projecteurs claquent un par un, la camera fonce
put(0,murmur(5.05)*np.minimum(1,T(5.05)/.05),.22)
for i in range(6):put(.07+.13*i,clac(),.6,(i-2.5)*.25)
put(0,whoosh(1.0,.55,250,2500),.35)
# 1,40 contrechamp : petit impact du zoom, applaudissements qui montent
put(1.36,whoosh(.15,.8,400,4000),.4);put(1.40,boom(.7,120,50,8),.45)
ap=clap_crowd(3.65,140);e=np.minimum(1,T(3.65)/.5);put(1.40,ap*e,.5)
# 3,55 la carte glisse (ralenti) ; 5,05 coupure seche
put(4.25,f(nz(.35),3000,9000)*np.sin(np.pi*T(.35)/.35),.18,.3)
# 5,05 couverture floue : souffle
fx[int(5.05*sr):int(5.07*sr)]*=np.linspace(1,0,int(.02*sr))[:,None];fx[int(5.07*sr):int(5.7*sr)]=0
put(4.85,whoosh(.55,.45,200,2200),.55);put(5.07,boom(.9,70,30,5),.4)
# 5,70 salon : la tele (le plateau, etouffe), zoom vers l'ecran
tv=f(clap_crowd(4.05,60)*.6+murmur(4.05)*.5,250,1800)+f(nz(4.05),3000,6000)*.03;put(5.70,tv,.28,-.1)
put(6.75,whoosh(.17,.85,300,3500),.45);put(6.92,boom(.6,100,45,9),.35)
# 8,45 la main se crispe sur l'accoudoir (cuir)
put(8.55,leather(1.0),.5,.3)
# 9,75 la voiture arrive, le moteur s'arrete, portiere
put(9.75,engine(1.2,.55),.55);put(10.85,thud(),.55,.2);put(10.83,f(nz(.08),1500,6000)*np.exp(-T(.08)*50),.25,.2)
# 11,25 couloir : tic-tac de l'horloge
for k in range(5):put(11.4+k*1.0,tick(k%2==0),.32,.35)
put(11.25,whoosh(.6,.3,200,1800),.35)
# 12,75 la porte grince ; 14,25 pas dans l'encadrement
put(13.0,creak(1.3,160),.45,-.2)
for k in range(2):put(14.45+k*.6,step(),.4,-.1)
# 15,75 le smiley : silence total, puis choc sur "rouge"
fx[int(15.75*sr):int(16.93*sr)]=0
put(16.86,whoosh(.09,.9,500,5000),.5);put(16.95,boom(2.2,85,28,2.2),1.0);put(16.95,f(nz(.5),600,5000)*np.exp(-T(.5)*9),.45)
# ---------- voix + mixage (les bruits baissent quand la voix parle)
v=np.frombuffer(__import__('subprocess').run(['ffmpeg','-v','error','-i','voix.wav','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32).astype(float)
v=np.pad(v,(0,max(0,len(fx)-len(v))))[:len(fx)]
env=np.sqrt(np.maximum(0,fftconvolve(v**2,np.ones(int(sr*.15))/int(sr*.15),'same')));duck=1-.55*np.clip(env/.05,0,1)
duck=fftconvolve(duck,np.ones(int(sr*.08))/int(sr*.08),'same')
vv=v*1.0;m=fx*duck[:,None]*.8+np.stack([vv,vv],1)
m=m[:N];m=m/max(1e-6,abs(m).max())*.93
wavfile.write('mix_debut.wav',sr,(m*32767).astype(np.int16));print('ok',D)
