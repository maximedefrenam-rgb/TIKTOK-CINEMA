# Musique epique de Mentalist, faite en code (re mineur, 96 bpm), calee sur la voix v7 -> musique.wav
# Tension (0-12,9) / douleur (13-21) / la chasse (21-41) / « Toutes... sauf une » (41-46) / montee finale (46-58,5) / silence / affiche (59,1)
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;D=65.6;N=int(sr*D);rng=np.random.default_rng(7)
L=np.zeros(N+sr*4);R=np.zeros(N+sr*4)
BEAT=60/96
def lp(x,fc,o=2):return sosfilt(butter(o,fc,'low',fs=sr,output='sos'),x)
def hp(x,fc,o=2):return sosfilt(butter(o,fc,'high',fs=sr,output='sos'),x)
def bp(x,a,b,o=2):return sosfilt(butter(o,[a,b],'band',fs=sr,output='sos'),x)
hz=lambda m:440*2**((m-69)/12)
T=lambda d:np.arange(int(sr*d))/sr
def put(t,x,g=1,pan=0):
    i=int(t*sr);x=x[:len(L)-i]*g;L[i:i+len(x)]+=x*np.sqrt((1-pan)/2);R[i:i+len(x)]+=x*np.sqrt((1+pan)/2)
def saw(f,d,det=(0,)):
    t=T(d);return sum(2*np.mod(t*f*2**(c/1200)+rng.random(),1)-1 for c in det)/len(det)
def env(d,a=.01,r=.1):
    n=int(sr*d);e=np.ones(n);na=max(1,int(a*sr));nr=max(1,int(r*sr));e[:na]=np.linspace(0,1,na);e[-nr:]*=np.linspace(1,0,nr);return e
# --- instruments
def pad(ms,d,fc=1400,a=.6,r=1.2):
    x=sum(saw(hz(m),d,(-9,0,8)) for m in ms)/len(ms);return lp(x,fc,2)*env(d,a,r)
def stac(m,d=.16,fc=1600):           # cordes staccato (ostinato)
    x=saw(hz(m),d,(-6,6));e=np.exp(-T(d)*14)*env(d,.004,.03);return lp(x,fc)*e
def brass(ms,d,a=.25,r=.8):
    t=T(d);x=sum(saw(hz(m),d,(-5,5)) for m in ms)/len(ms);sw=np.clip(t/max(a,.01),0,1)
    out=np.zeros_like(x);blk=2400                                   # filtre qui s'ouvre (cuivres)
    for i in range(0,len(x),blk):out[i:i+blk]=lp(x[i:i+blk],300+2600*sw[min(i,len(sw)-1)])
    return np.tanh(out*1.6)*env(d,a,r)
def taiko(g=1,f0=62):
    t=T(1.4);ph=2*np.pi*np.cumsum(f0+80*np.exp(-t*30))/sr
    return (np.sin(ph)*np.exp(-t*4.5)+bp(rng.normal(0,1,len(t)),80,900)*np.exp(-t*22)*.5)*g
def hit(g=1):                          # gros impact de bande-annonce
    t=T(3.5);ph=2*np.pi*np.cumsum(38+70*np.exp(-t*12))/sr
    return np.tanh((np.sin(ph)*np.exp(-t*1.3)*1.6+bp(rng.normal(0,1,len(t)),60,4000)*np.exp(-t*6)*.6))*g
def snare():t=T(.3);return bp(rng.normal(0,1,len(t)),900,7000)*np.exp(-t*25)+np.sin(2*np.pi*190*t)*np.exp(-t*35)*.4
def riser(d):t=T(d);u=t/d;return bp(rng.normal(0,1,len(t)),400,9000)*u**2.5*.8+np.sin(2*np.pi*np.cumsum(200+1800*u**2)/sr)*u**2*.15
def heart():t=T(.5);return lp(np.sin(2*np.pi*55*t)*np.exp(-t*14),200)
def bell(m,d=2.5):t=T(d);return (np.sin(2*np.pi*hz(m)*t)+.35*np.sin(2*np.pi*hz(m)*2.01*t))*np.exp(-t*1.8)*env(d,.003,.3)
# accords (midi) : Dm Bb F C Gm A
CH={'Dm':[50,57,62,65],'Bb':[46,58,62,65],'F':[41,57,60,65],'C':[48,55,60,64],'Gm':[43,58,62,67],'A':[45,57,61,64]}
ROOT={'Dm':38,'Bb':34,'F':41,'C':36,'Gm':43,'A':33}
def ostinato(t0,t1,chs,div=2,g=1,fc=1600):
    k=0;t=t0;step=BEAT/div;bar=4*BEAT
    while t<t1-.05:
        c=chs[int((t-t0)/bar)%len(chs)];n=CH[c][1:]
        m=[n[0],n[1],n[2],n[1]][k%4]+(12 if k%8>=6 else 0)
        put(t,stac(m,step*.95,fc),g*(1.15 if k%div==0 else .8),(-.5 if k%2 else .5)*.6);put(t,stac(ROOT[c]+12,step*.9,700),g*.6)
        k+=1;t+=step
def chords(t0,t1,chs,g=1,fc=1400,low=True):
    bar=4*BEAT;t=t0;i=0
    while t<t1-.1:
        d=min(bar,t1-t)+.6;c=chs[i%len(chs)]
        put(t,pad(CH[c],d,fc,.4,.8),g*.55,-.3);put(t,pad([x+12 for x in CH[c][1:]],d,fc*1.4,.5,.8),g*.3,.3)
        if low:put(t,lp(saw(hz(ROOT[c]),d,(-4,4)),300)*env(d,.2,.6),g*.7)
        t+=bar;i+=1
def drums(t0,t1,g=1,snr=False):
    t=t0;k=0
    while t<t1-.05:
        if k%4 in(0,2):put(t,taiko(1,58 if k%4==0 else 70),g,(-.2 if k%4 else .2))
        if k%8==7:put(t+BEAT/2,taiko(.6,80),g*.8,.4)
        if snr and k%4 in(1,3):put(t,snare(),g*.35)
        t+=BEAT;k+=1
# ---------- A : tension (demarre a la premiere image)
put(0,lp(saw(hz(26),12.9,(-5,5)),220)*env(12.9,.02,.15),.7)
ostinato(0,12.85,['Dm','Dm','Bb','A'],2,.45,1100)
for k in range(int(12.8/BEAT)):put(k*BEAT,heart(),.5*(1+k/25))
put(10.6,riser(2.33),.7)
# « En rouge »
put(12.93,hit(1.3));put(12.93,brass(CH['Dm'],2.4,.02,1.4),.55)
# ---------- B : douleur (pas de batterie)
chords(13.7,21.0,['Dm','Bb','Gm','A'],.8,1000)
for t,m in((14.2,74),(15.9,72),(17.6,70),(19.3,69)):put(t,bell(m),.25,.3)
put(19.4,riser(1.73),.8)
# « Tu chasses »
put(21.13,hit(1.4));put(21.13,brass([38,50,57,62],1.6,.02,.9),.6)
# ---------- C : la chasse
chords(21.9,41.0,['Dm','Bb','F','C'],.7,1500)
ostinato(21.9,41.0,['Dm','Bb','F','C'],4,.4,1900)
drums(21.9,31.9,.75);drums(31.9,40.2,.95,True)
for t in np.arange(31.9,40.2,4*BEAT*2):put(t,brass(CH['Dm'] if int((t-31.9)/5)%2==0 else CH['F'],4*BEAT*2+.4,.5,.6),.32)
put(38.8,riser(1.44),.7)
put(40.24,hit(1.2))                      # « craque »
# ---------- D : « Toutes... sauf une »
put(41.0,lp(saw(hz(26),5.3,(-6,6)),180)*env(5.3,.3,.8),.9)
t=T(5.2);trem=(1+np.sin(2*np.pi*11*t))/2
put(41.1,lp(saw(hz(74),5.2,(-8,8))+saw(hz(75),5.2,(-8,8)),2500)*trem*env(5.2,1.2,.6),.12,.5)
for k in range(6):put(41.4+k*.85,heart(),.9);put(41.62+k*.85,heart(),.6)
put(44.10,taiko(1.2,50),1)              # « Un smiley »
# ---------- E : montee finale
chords(46.3,58.5,['Dm','Bb','Gm','A'],.85,1700)
ostinato(46.3,58.5,['Dm','Bb','Gm','A'],4,.5,2200)
drums(46.3,58.5,1.0,True)
put(52.3,brass(CH['Gm'],2.6,.6,.3),.4);put(54.8,brass(CH['A'],3.75,.8,.1),.5)
for k in range(int((58.5-55.4)/(BEAT/4))):put(55.4+k*BEAT/4,snare(),.12+.35*k/50)
put(55.5,riser(3.05),1.0)
# coupe nette : silence complet 58,55 - 59,09
i0,i1=int(58.55*sr),int(59.09*sr)
for X in(L,R):X[i0-240:i0]*=np.linspace(1,0,240);X[i0:i1]=0
# ---------- F : l'affiche
put(59.09,hit(1.8));put(59.09,taiko(1.5,45))
put(59.09,brass([38,50,57,62,65,69],6.5,.03,3.5),.6);put(59.09,pad([62,65,69,74],6.5,2000,.05,3.5),.5)
put(59.09,lp(saw(hz(26),6.5,(-5,5)),200)*env(6.5,.02,3),.8)
# ---------- reverb de salle + sortie
ir=T(2.6);irL=rng.normal(0,1,len(ir))*np.exp(-ir*2.4);irR=rng.normal(0,1,len(ir))*np.exp(-ir*2.4)
irL/=np.sqrt((irL**2).sum());irR/=np.sqrt((irR**2).sum())
L2=L+.35*fftconvolve(L,irL)[:len(L)];R2=R+.35*fftconvolve(R,irR)[:len(R)]
m=np.stack([L2,R2],1)[:N];m[i0:i1]=0
m=hp(m.T,30).T;m/=abs(m).max()/.9
wavfile.write('musique.wav',sr,(m*32767).astype(np.int16));print('ok musique',D)
