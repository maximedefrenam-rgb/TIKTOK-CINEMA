# Bruitages de la video 05 (Breaking Bad) + mixage avec la voix -> SORTIE.wav
# Usage (dans son/) : python3 son.py SORTIE [musique.wav gain]    (temps = montage final, voix v3)
import numpy as np,sys,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=62.4;N=int(sr*D);rng=np.random.default_rng(24)
NOIR=(59.83,60.33)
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
def sirene(d,f0=620,f1=1250,r=.9,hi=2200):   # sirene de police : montee et descente continues
    t=T(d);u=.5-.5*np.cos(2*np.pi*r*t);ph=2*np.pi*np.cumsum(f0+(f1-f0)*u)/sr;return f(np.tanh(1.6*(np.sin(ph)+.35*np.sin(2*ph)+.2*np.sin(3*ph))),350,hi)
def papier(d=.4):t=T(d);return f(nz(d),1500,8000)*(np.sin(np.pi*t/d)**.7)*(.55+.45*np.sign(np.sin(2*np.pi*31*t+3*np.sin(9*t))))
def sable(d=.6):t=T(d);return f(nz(d),700,5000)*np.exp(-t*5)
def verre(d=.5):
    t=T(d);x=f(nz(d),3000,11000)*np.exp(-t*28)
    for i in range(9):
        j=int(.18*rng.random()*sr);L=int(.16*sr);tt=np.arange(L)/sr;x[j:j+L]+=np.sin(2*np.pi*(2500+3800*rng.random())*tt)*np.exp(-tt*42)*.4
    return x
def tonal(d):t=T(d);return bord((np.sin(2*np.pi*440*t)+.4*np.sin(2*np.pi*880*t))*(np.mod(t,.42)<.3),.005,.02)
def craie():t=T(.09);return f(nz(.09),2200,7500)*np.exp(-t*30)
def CHIFFRE(t0,grave=1):   # toujours le meme gros bruit ; le cinquieme est plus grave
    put(t0,boom(1.5,105*grave,33*grave,3.2),1.35);put(t0,metal(196*grave,1.3,3.5),.5);put(t0,f(nz(.3),300,4500)*np.exp(-T(.3)*13),.55);put(max(0,t0-.28),whoosh(.3,.93,200,3500),.5)
# ---------- 0-3,65 le desert
put(0,boom(1.3,100,34,3.5),.8);put(0,vent(5.65),.3);put(0,whoosh(1.0,.6,250,3000),.45);put(.55,whoosh(.4,.6,400,3500),.25,-.4)      # le pantalon s'envole
put(1.05,whoosh(.2,.7,300,3500),.35);[put(t0,sable(.3),.45,(-.2,.2)[i%2]) for i,t0 in enumerate((1.12,1.5,1.9,2.24))];put(1.9,boom(.6,110,50,8),.4)
put(1.2,metal(150,.9,5),.14)                                                                          # le camping-car grince
s=sirene(3.3)*np.linspace(.12,1,int(sr*3.3));put(2.35,bord(s,.1,.01),.34,.1);put(2.35,boom(1.0,80,36,4),.45);put(3.2,whoosh(.14,.8,400,4000),.25)
put(3.65,coeur(2.0,104),.6);put(3.65,souffle(.7),.22);put(4.8,souffle(.7),.22)
# ---------- 5,65 tout se rembobine
u=T(1.03);put(5.65,bord(np.sin(2*np.pi*np.cumsum(500+2600*np.abs(np.sin(2*np.pi*3.4*u))*(1+.5*u))/sr)*.4+f(nz(1.03),1000,7000)*(.5+.5*np.sign(np.sin(2*np.pi*22*u))),.01,.02),.32);put(5.65,(boom(1.0,100,34,4)[::-1]),.6)
# ---------- 6,68 la classe, 7,85 les dominos
put(6.68,boom(.5,120,60,10),.3);[put(t0,craie(),.55,-.1) for t0 in(6.75,6.93,7.07,7.3,7.42,7.6)];put(6.68,murmur(1.17),.1);[put(t0,tick(1),.12,.4) for t0 in(6.9,7.25,7.33)]
put(7.85,whoosh(.2,.6,300,3000),.2)
for i in range(4):put(7.85+1.18+.085*i+.12,clac(),.75+.1*i,-.3+.15*i)
put(9.44,step(),.3)
# ---------- 9,72 UN
CHIFFRE(9.72);put(9.72,f(np.sign(np.sin(2*np.pi*100*T(2.9))),80,1200)*.12,.35);put(9.72,tick(1),.5)
put(12.12,whoosh(.14,.8,400,4000),.25);put(12.14,boom(1.2,80,34,3.5),.7);put(12.14,ding()[:int(.7*sr)]*.5,.15)
put(12.86,vent(1.1),.12);[put(12.95+.33*i,cloche(1046*(1,1.19,1.5)[i],.7,6),.07,.3) for i in range(3)]          # le mobile du berceau
put(13.97,papier(.45),.4);put(14.5,papier(.3),.3)
put(14.93,murmur(2.05),.2);[put(t0,metal(2400,.18,28),.1,p) for t0,p in((15.1,-.3),(15.5,.4),(16.0,-.2),(16.35,.3),(16.7,0))]
# ---------- 17,0 DEUX : la porte
CHIFFRE(17.0);put(17.52,boom(1.0,130,40,4.5),1.0);put(17.52,f(nz(.5),400,7000)*np.exp(-T(.5)*9),.8);[put(17.55+.05*i,clac(),.4,(-.5,.5)[i%2]) for i in range(7)]
put(17.92,step(),.5);put(18.3,step(),.4);put(17.92,f(nz(.12),1200,3000),.1);put(18.92,whoosh(.14,.8,400,4000),.25)
put(19.75,moteur(3.1,26,.7,1),.38);put(19.75,sirene(3.1,620,1100,.6,900),.05)
put(22.85,whoosh(.2,.7,300,3500),.3);put(23.5,whoosh(.45,.5,300,3500),.45);put(23.95,step(),.8);put(23.97,metal(210,.6,7),.4);put(24.27,pas(.35,14),.5);put(24.72,step(),.9);[put(24.85+.2*i,step(),.55,.1*i) for i in range(4)]
put(25.5,boom(1.0,90,36,4),.6);put(25.82,whoosh(.12,.8,400,4000),.3)
# ---------- 27,0 TROIS : les phares
CHIFFRE(27.0);put(26.75,moteur(1.15,20,1,.5),.3)
put(27.9,tonal(1.15),.13,.1);[put(27.95+.44*i,whoosh(.3,.5,300,1500),.12) for i in range(3)]
put(29.05,vent(1.7),.25);put(29.05,whoosh(.8,.8,120,1200),.35);[put(30.05+.19*i,step(),1.25) or put(30.05+.19*i,clac(),.6) for i in range(3)]
put(30.78,grince(.4,170),.2);put(30.78,boom(2.6,48,40,1),.3);put(33.45,step(),.7,.3);put(33.62,step(),.5,.3)
[put(34.3+t0,papier(.22),.22,.3) for t0 in(.25,.7,1.15)];put(34.3,murmur(2.17),.16);[put(34.3+t0,craie(),.4) for t0 in(.1,.4,.62,.95,1.3)]
put(36.72,verre(),.7);put(36.72,boom(.8,95,45,6),.5);put(37.82,boom(1.4,70,34,3),.6);put(38.62,whoosh(.14,.8,400,4000),.3)
# ---------- 39,6 QUATRE : le sable
CHIFFRE(39.6);put(39.6,sable(.9),.5)
put(40.85,papier(.6),.6);put(41.2,whoosh(.4,.5,800,5000),.2);put(41.45,clac(),.3)
put(42.37,moteur(1.96,17,.8,1.3),.6);put(42.6,sable(1.5),.4);put(43.4,metal(180,.6,7),.15);put(44.33,moteur(1.53,21,1.4,.6),.5,.2);put(44.33,vent(3.2),.2);put(45.86,whoosh(1.5,.25,150,2200),.5)
for i in range(16):put(47.57+1.15*(i/16)**.62,papier(.07),.5,(-.3,.3)[i%2]);
[put(47.57+1.15*(i/16)**.62,tick(0),.3) for i in range(16)]
put(48.72,whoosh(.98,.95,80,900),.55)
# 0,28 s sans rien apres « Beaucoup trop doue », puis la basse
a,b=int(49.71*sr),int(49.98*sr)
CUTS=(a,b)
[put(50.1+.36*i,sable(.25),.6,(-.2,.2)[i%2]) for i in range(7)];put(49.98,boom(1.8,62,31,2.4),1.0);put(51.18,whoosh(.14,.8,400,4000),.25)
put(52.6,boom(.5,120,60,10),.3);[put(52.65+.37*i,tick(0),.55) for i in range(4)]
# ---------- 53,92 CINQ, plus grave
CHIFFRE(53.92,.78);put(53.92,vent(1),.4)
g=np.linspace(.6,1.5,int(sr*5.15))*np.interp(np.arange(int(sr*5.15))/sr,[0,3.6,3.85,5.15],[1,1,.3,.42]);put(54.68,bord(sirene(5.15,640,1300,1.0,3000)*g,.03,.01),.30,-.15);put(54.68,bord(sirene(5.15,560,1150,1.33,2600)*g,.03,.01),.21,.3)
put(54.68,vent(5.15),.25);put(54.68,moteur(3.8,28,.3,1.2),.35);put(55.58,whoosh(.14,.8,400,4000),.3);put(56.22,boom(.8,90,40,5),.5);put(56.3,metal(1500,.2,24),.2);put(57.27,sable(.6),.4);put(57.27,boom(1.0,85,36,4),.5)
put(58.42,coeur(1.4,120),.5);put(58.7,souffle(.6),.25)
put(0,f(nz(NOIR[0]),120,900)*(1+.3*np.sin(2*np.pi*.23*T(NOIR[0]))),.05);put(NOIR[1],bord(f(nz(D-NOIR[1]),120,900)),.05)
for p,q in((49.71,49.98),):a,b=int(p*sr),int(q*sr);fx[a-480:a]*=np.linspace(1,0,480)[:,None];fx[a:b]*=0
# ---------- l'affiche
P=NOIR[1]
put(P,boom(1.8,75,26,2.8),1.4);put(P,f(nz(.3),500,6000)*np.exp(-T(.3)*10),.5);put(P,metal(150,1.6,3),.4)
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
