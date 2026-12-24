# Bruitages de la video 04 (Noel) + mixage avec la voix -> SORTIE.wav
# Usage (dans son/) : python3 son.py SORTIE [musique.wav gain]    (temps = montage final, voix v3)
import numpy as np,sys,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=62.1;N=int(sr*D);rng=np.random.default_rng(24)
NOIR=(52.30,52.80)
fx=np.zeros((N+sr*4,2))
def f(x,lo=None,hi=None,o=2):
    s=butter(o,[lo,hi],'band',fs=sr,output='sos') if lo and hi else butter(o,lo,'high',fs=sr,output='sos') if lo else butter(o,hi,'low',fs=sr,output='sos')
    return sosfilt(s,x)
T=lambda d:np.arange(int(sr*d))/sr
nz=lambda d:rng.normal(0,1,int(sr*d))
def put(t,x,g=1,pan=0):
    i=int(t*sr);x=x[:len(fx)-i];fx[i:i+len(x)]+=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g
def bord(x,a=.02,b=.08):t=np.arange(len(x))/sr;return x*np.minimum(1,t/a)*np.minimum(1,(len(x)/sr-t)/b)
def boom(d=1.2,a=95,b=34,k=4):t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*18))/sr;return np.tanh(np.sin(ph)*np.exp(-t*k)*2.2)
def whoosh(d=.5,p=.7,lo=300,hi=3500):t=T(d)/d;e=np.where(t<p,(t/p)**3,((1-t)/(1-p))**1.5);return f(nz(d),lo,hi)*e
def clac():t=T(.25);return np.tanh((f(nz(.25),1500,7000)*np.exp(-t*90)*2+np.sin(2*np.pi*140*t)*np.exp(-t*30))*1.5)
def tick(hi=1):t=T(.06);return f(nz(.06),2500 if hi else 1800,8000)*np.exp(-t*160)+np.sin(2*np.pi*(2300 if hi else 1900)*t)*np.exp(-t*90)*.4
def step():t=T(.3);return f(nz(.3),90,1400)*np.exp(-t*30)+boom(.3,110,60,25)*.4
def neige():     # un pas qui craque dans la neige
    d=.34;t=T(d);x=np.zeros(len(t))
    for i in range(26):
        j=int(rng.random()**1.4*(len(x)-900));L=int(rng.integers(150,800));x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/4))*(.4+.6*rng.random())
    return f(x,500,4500)+f(nz(d),80,300)*np.exp(-t*22)*.5
def grelot(d=.7,n=5):   # poignee de petites clochettes
    t=T(d);x=np.zeros(len(t))
    for i in range(n):
        fq=2600+2600*rng.random();o=int(rng.random()*.05*sr);tt=T(d-o/sr+1e-4)[:len(t)-o];x[o:o+len(tt)]+=(np.sin(2*np.pi*fq*tt)+.5*np.sin(2*np.pi*fq*2.32*tt))*np.exp(-tt*(9+5*rng.random()))
    return x/n
def pop():t=T(.09);return np.sin(2*np.pi*np.cumsum(260+900*(t/.09)**1.5)/sr)*np.exp(-t*38)
def cloche(f0=392,d=1.6,k=3):t=T(d);return sum(a*np.sin(2*np.pi*f0*r*t)*np.exp(-t*k*q) for r,a,q in((1,1,1),(2,.6,1.4),(2.4,.45,1.8),(3,.25,2.5),(5.4,.15,4)))+f(nz(d),2000,7000)*np.exp(-t*120)*.5
def murmur(d):
    return sum(f(nz(d),180+i*90,260+i*110)*(.6+.4*np.sin(2*np.pi*(.9+.37*i)*T(d)+i)) for i in range(7))
def pas(d,rate,lo=120,hi=2200):
    x=np.zeros(int(sr*d))
    for i in range(int(d*rate)):
        j=int((i+.5*rng.random())/rate*sr);L=min(int(sr*.07),len(x)-j)
        if L>0:x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/5))*(.5+.5*rng.random())
    return f(x,lo,hi)
def vent(d):t=T(d);return f(nz(d),250,900)*(.6+.4*np.sin(2*np.pi*.7*t+1))+f(nz(d),900,1500)*.3*(.5+.5*np.sin(2*np.pi*1.1*t))
def rafale(d,rate=11):   # vieux film : mitraillette etouffee
    x=np.zeros(int(sr*d))
    for t0 in np.arange(0,d-.1,1/rate):j=int(t0*sr);L=int(sr*.07);x[j:j+L]+=rng.normal(0,1,L)*np.exp(-np.arange(L)/(L/5))
    return f(x,250,1500)+f(nz(d),1200,3000)*.05
def moteur(d,rpm=24,g0=1,g1=1):
    t=T(d);ph=2*np.pi*np.cumsum(rpm*(1+.03*np.sin(2*np.pi*3*t)))/sr;x=np.sin(ph*2)+.6*np.sin(3*ph+.3)+.5*np.sign(np.sin(4*ph));return bord((f(x,60,700)+f(nz(d),100,900)*.35)*np.linspace(g0,g1,len(t)),.08,.12)
def reacteur(d):t=T(d);return bord(f(nz(d),90,700)+f(nz(d),700,2600)*.25*np.sin(np.pi*t/d),.15,.15)
def ding():t=T(1.4);return np.sin(2*np.pi*988*t)*np.exp(-t*3.2)+np.where(t>.22,np.sin(2*np.pi*784*(t-.22))*np.exp(-(t-.22)*3.2),0)
def souffle(d=.6):t=T(d)/d;return f(nz(d),400,2400)*np.sin(np.pi*t)**2
def coeur(d,bpm=84):
    x=np.zeros(int(sr*d))
    for t0 in np.arange(0,d-.35,60/bpm):
        for o,a in((0,1),(.2,.6)):
            y=boom(.3,85,48,18)*a;i=int((t0+o)*sr);m=min(len(y),len(x)-i);x[i:i+m]+=y[:m]
    return x
def grince(d,f0=170):
    t=T(d);u=t/d;rate=f0/4*(.6+.6*u+.2*np.sin(2*np.pi*1.7*t));ph=np.cumsum(rate)/sr;pk=np.diff(np.floor(ph),prepend=0)>0
    ir=sum(a*np.sin(2*np.pi*fr*T(.05))*np.exp(-T(.05)*dk) for fr,a,dk in((420,1,70),(870,.7,90),(1500,.5,120),(2300,.3,150)))
    x=bord(f(fftconvolve(pk*(.6+.4*rng.random(len(t))),ir)[:len(t)],200,3500),.05,.15);return x/abs(x).max()
def metal(f0=640,d=.8,k=7):t=T(d);return sum(a*np.sin(2*np.pi*f0*r*t)*np.exp(-t*k*(1+.4*i)) for i,(r,a) in enumerate(((1,1),(1.51,.7),(2.37,.6),(3.7,.4),(5.1,.25))))+f(nz(d),2000,8000)*np.exp(-t*90)*.6
def corde(d):t=T(d);return grince(d,120)*.7+f(nz(d),500,2500)*np.sin(np.pi*t/d)*.15
def roule(d,n=9):    # boules de verre qui roulent et se cognent
    t=T(d);x=f(nz(d),500,2200)*.25*(.6+.4*np.sin(2*np.pi*6*t))
    for i in range(n):
        j=int(rng.random()*(len(x)-sr*.12));L=int(sr*.12);tt=np.arange(L)/sr;x[j:j+L]+=np.sin(2*np.pi*(2300+1900*rng.random())*tt)*np.exp(-tt*45)*(.4+.6*rng.random())
    return bord(x)
def crayon(d,rate=6):t=T(d);return bord(f(nz(d),1800,6500)*np.abs(np.sin(np.pi*rate*t))**.6*(.7+.3*np.sin(2*np.pi*37*t)))
def cliquet(d,rate=18):   # roue crantee
    x=np.zeros(int(sr*d))
    for t0 in np.arange(0,d-.05,1/rate):j=int(t0*sr);y=tick(0);m=min(len(y),len(x)-j);x[j:j+m]+=y[:m]*(.7+.3*rng.random())
    return x
def verrou():x=np.zeros(int(sr*.35));a=clac();x[:len(a)]+=a;b=metal(900,.2,20);j=int(.05*sr);x[j:j+len(b)]+=b*.4;return x
# ---------- 0-3 salon : grelots, neige, travelling
put(0,grelot(1.0,8),.7);put(0,whoosh(1.4,.55,250,2600),.3);put(0,boom(1.0,90,40,4),.45);put(0,vent(3.0)*.6,.12)
put(.95,grelot(.6,4),.3,.3);put(1.4,whoosh(.16,.8,400,4000),.3);put(1.47,boom(.7,120,55,7),.45)        # zoom sur « oublie »
put(1.93,whoosh(.3,.4,200,2200),.3);put(2.3,boom(1.1,75,34,4),.5);put(2.3,cloche(523,1.0,4),.12)         # vu d'en haut
put(3.0,whoosh(.32,.6,400,5000),.45);put(3.08,grelot(.6,6),.8);put(3.2,boom(.5,130,60,9),.35)            # il se retourne
# ---------- 3,66-5,79 la maison pleine : brouhaha, valises
put(3.62,bord(murmur(2.17),.05,.01),.42);put(3.66,pas(2.1,13),.45);put(3.75,clac(),.2,-.4);put(4.2,step(),.4,.4);put(4.55,whoosh(.55,.45,300,3000),.4);put(5.1,clac(),.25,.4)
# ---------- 5,79 plus personne : coupure nette, tic-tac
for i,t0 in enumerate(np.arange(5.95,9.3,.5)):put(t0,tick(i%2),.5,-.2)
put(5.79,boom(.9,70,36,5),.35);put(6.5,whoosh(.14,.8,400,3500),.25)
put(7.45,bord(vent(3.4),.3,.3),.5)                                                                      # le grenier, vent
for i in range(7):put(9.28+.12+.15*i,pop(),.75,-.5+.14*i)                                               # un pop par personne effacee
# ---------- 10,84-16,93 le paradis
put(10.84,whoosh(.25,.6,400,4500),.35);put(10.9,grelot(.8,7),.6);put(10.84,pas(1.2,9),.35)
def ressort():t=T(.35);return np.sin(2*np.pi*np.cumsum(170+120*np.sin(2*np.pi*9*t)*np.exp(-t*7))/sr)*np.exp(-t*9)
put(12.07,ressort(),.5);put(12.12,whoosh(.6,.5,300,2500),.35);put(12.9,ressort(),.45);put(12.93,step(),.4)
put(13.09,rafale(.55),.3);put(13.25,metal(2100,.25,22),.18);put(13.92,rafale(1.45),.5);put(14.4,whoosh(.14,.8,400,4000),.25)
for t0 in np.arange(15.5,16.75,.082):put(t0,step(),.22+.25*(t0-15.5));                                  # la luge sur les marches
put(15.5,whoosh(1.43,.92,250,3500),.6)
# ---------- 16,93-24,1 l'avion
put(16.93,reacteur(2.67),.42);put(16.93,whoosh(1.6,.6,120,1200),.35)
put(19.6,reacteur(1.25)*.5,.25);put(19.66,ding(),.45)
put(20.9,whoosh(.14,.8,400,4500),.4);put(20.96,boom(1.3,110,34,4),.85);put(20.96,f(nz(.35),500,5000)*np.exp(-T(.35)*12),.3);put(20.82,reacteur(3.25)*.4,.2)
put(22.7,boom(.7,100,50,7),.35);put(23.1,coeur(1.0),.6)
# ---------- 24,1-32,4 la rue
put(24.1,moteur(1.05,20,.25,.6),.35);put(24.1,bord(vent(8.3),.3,.3),.18);put(25.15,moteur(1.93,24,.5,1.3),.42,-.1);put(26.7,whoosh(.4,.7,200,2000),.25)
for i,t0 in enumerate((27.14,27.68,28.2)):put(t0,neige(),.75,(-.3,.3)[i%2])
put(27.53,whoosh(.12,.8,400,4000),.25);put(27.6,metal(520,.6,8),.18)                                     # pied-de-biche
for i in range(8):put(28.25+.18+.2*i,clac(),.5,(-.6,.6)[i%2])                                            # une maison s'eteint par clac
put(30.2,grelot(1.0,7),.35);put(31.37,boom(.8,90,42,6),.3)
# ---------- 32,4-36,1
put(32.4,boom(1.4,70,32,3),.6);put(32.45,neige(),.5,-.3);put(32.9,neige(),.45,.3)
put(33.72,tick(1),.8);put(34.15,verrou(),.9);put(34.15,cloche(196,1.0,4),.3);put(34.55,tick(0),.8)
put(34.93,souffle(.5),.45);put(35.5,souffle(.55),.5);put(34.93,coeur(1.17,100),.5);put(34.93,whoosh(1.1,.5,120,900),.3)
# ---------- 36,1 « Mais non »
put(36.12,boom(1.4,100,32,3.5),.8);put(37.28,whoosh(.14,.8,400,4000),.3);put(37.3,boom(1.6,90,30,3),.85);put(37.35,grelot(.5,4),.2)
# ---------- 38,95-44,49 les pieges, un son par objet
put(38.95,corde(1.45),.45);put(39.5,metal(330,.9,5),.45,-.2);put(40.1,metal(350,.6,6),.25,.2)
put(40.48,grince(.5,200),.22);put(40.95,metal(720,.7,7),.5);put(41.62,whoosh(.12,.8,400,4000),.25)
put(41.65,roule(1.3,12),.6)
put(42.93,crayon(.85),.55);put(43.78,whoosh(.5,.75,200,3000),.4);put(43.98,verrou(),.55)
# ---------- 44,49-47,47 la maison en coupe : la musique porte, chaque piege s'enclenche
A=44.49
put(A,boom(.9,90,42,5),.55);put(A+.02,pas(2.1,15,200,2800),.45)
put(A+.12,cliquet(.55,20),.65,.3);put(A+.66,verrou(),1.0,.3);put(A+.5,roule(.3,5),.4,.4)                 # en bas : les boules
put(A+.72,corde(.55),.5,-.2);put(A+.95,metal(330,.7,6),.55,-.2);put(A+1.36,verrou(),1.0,-.1)             # au milieu : les pots
put(A+1.42,cliquet(.6,24),.65,.1);put(A+1.75,metal(720,.6,8),.5,.2);put(A+2.1,verrou(),1.1,.1)           # en haut : le fer
put(A+2.12,boom(.9,100,38,5),.7);put(A+2.45,neige(),.7,-.6);put(A+2.5,vent(.5),.3,-.5)                   # dehors, les ombres
# ---------- 47,47 neuf coups tres rapides
for i in range(9):put(47.49+.115*i,cloche(262,1.3,5),.2 if i<8 else .3);put(47.49+.115*i,boom(.2,120,70,20),.08)
for i,t0 in enumerate((49.36,49.68,50.0,50.34)):put(t0,neige(),.95+.1*i,(-.35,.35)[i%2])
put(50.3,boom(.8,70,36,5),.4)
put(50.67,coeur(1.0,110),.55);put(51.5,grince(.72,150),.42);put(52.12,verrou(),.3);put(50.67,bord(vent(1.63),.1,.02),.2)
put(0,f(nz(NOIR[0]),120,900)*(1+.3*np.sin(2*np.pi*.23*T(NOIR[0]))),.05);put(NOIR[1],bord(f(nz(D-NOIR[1]),120,900)),.05)      # air de la piece, continu
put(23.2,whoosh(.9,.93,150,2600),.4)
# ---------- 52,30-52,80 noir ; 52,80 l'affiche
P=NOIR[1]
put(P,boom(1.4,75,26,3.4),1.0);put(P,f(nz(.3),500,6000)*np.exp(-T(.3)*10),.4);put(P+.02,grelot(1.6,14),1.0);put(P+.5,grelot(.9,8),.4,.3);put(P+.9,grelot(.9,8),.3,-.3)
put(59.05,grelot(.8,6),.3);put(60.2,grelot(1.5,9),.45);put(61.2,boom(.8,80,40,5),.3)
k=int(NOIR[0]*sr);fx[k-240:k]*=np.linspace(1,0,240)[:,None];fx[k:int(P*sr)]=0
# ---------- voix + mixage
v=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i','voix.wav','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32).astype(float)
v=np.pad(v,(0,max(0,len(fx)-len(v))))[:len(fx)]
def pres(x):return x+f(x,1800,4500)*.5
env=np.sqrt(np.maximum(0,fftconvolve(v**2,np.ones(int(sr*.15))/int(sr*.15),'same')));lis=lambda x,d:fftconvolve(x,np.ones(int(sr*d))/int(sr*d),'same')
act=np.clip(env/.04,0,1);d1=lis(1-.82*act,.08);d2=lis(1-.78*act,.12)
GF=.42;F=f(fx.T,70,None).T*d1[:,None]*GF;vp=pres(v);M=np.zeros_like(F)
if len(sys.argv)>2:
    _,mu=wavfile.read(sys.argv[2]);mu=mu.astype(float)/32768;mu=np.pad(mu,((0,max(0,len(F)-len(mu))),(0,0)))[:len(F)]
    M=f(mu.T,70,None).T*d2[:,None]*float(sys.argv[3])
r=F+M;q=slice(int(NOIR[0]*sr),int(P*sr)-int(.02*sr))
# marge voix / reste par fenetre de 2 s, seulement quand la voix parle
sp=act>.6;db=lambda x:10*np.log10(np.mean(x**2)+1e-12);L=[]
for a in np.arange(0,D-2,2):
    s=np.zeros(len(v),bool);s[int(a*sr):int((a+2)*sr)]=1;s&=sp
    if s.sum()>.3*sr:L.append((round(db(vp[s])-db(r[s].mean(1))),a))
m=r+vp[:,None];m[q]=0;m=m[:N];print('ecart voix/reste dB :',' '.join(f'{int(a)}s:{e}' for e,a in L),'| min',min(L))
g=np.clip(abs(m).max()/.93,1e-6,None);m=m/g;fi=int(.12*sr);m[-fi:]*=np.linspace(1,0,fi)[:,None]
wavfile.write(sys.argv[1],sr,(m*32767).astype(np.int16));print('ok',D)
