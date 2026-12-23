# Musique de la video 03 (Squid Game), faite avec du code : boite a musique enfantine + pulsation, puis tambours et cordes qui montent.
# Coupure nette au noir (54,08 s), impact et accord sur l'affiche (54,55 s). -> musique.wav
import numpy as np
from scipy.signal import butter,sosfilt
from scipy.io import wavfile
sr=48000;D=61.7;N=int(sr*D);rng=np.random.default_rng(5);out=np.zeros((N+sr*4,2))
T=lambda d:np.arange(int(sr*d))/sr
def f(x,lo=None,hi=None,o=2):
    s=butter(o,[lo,hi],'band',fs=sr,output='sos') if lo and hi else butter(o,lo,'high',fs=sr,output='sos') if lo else butter(o,hi,'low',fs=sr,output='sos')
    return sosfilt(s,x)
def put(t,x,g=1,pan=0):
    i=int(t*sr);x=x[:len(out)-i];out[i:i+len(x)]+=np.stack([x*(1-pan)**.5,x*(1+pan)**.5],1)*g
hz=lambda n:440*2**((n-69)/12)
BEAT=.6
def box(n,d=1.2):t=T(d);fq=hz(n);return (np.sin(2*np.pi*fq*t)+.35*np.sin(2*np.pi*fq*3.01*t)*np.exp(-t*6)+.2*np.sin(2*np.pi*fq*5.2*t)*np.exp(-t*12))*np.exp(-t*3.2)
def taiko(d=1.0,a=110,b=48):t=T(d);ph=2*np.pi*np.cumsum(b+(a-b)*np.exp(-t*25))/sr;return np.tanh(np.sin(ph)*np.exp(-t*5)*2.5)+f(rng.normal(0,1,len(t)),200,2000)*np.exp(-t*30)*.3
def string(n,d,att=.3):
    t=T(d);x=0
    for k in range(5):x=x+np.sign(np.sin(2*np.pi*hz(n)*(1+.004*(k-2))*t+k))*.2
    x=f(x,80,2500);return x*np.minimum(1,t/att)*np.minimum(1,(d-t)/.25)
def bass(n,d):t=T(d);x=np.sin(2*np.pi*hz(n)*t)+.3*np.sin(4*np.pi*hz(n)*t);return x*np.exp(-t*2.5)
MEL=[69,72,74,72,69,67,69,None, 69,72,74,76,74,72,69,None]      # motif de comptine (compose)
CH=[(45,57,60,64),(41,53,57,60),(43,55,59,62),(40,52,56,59)]     # Am F G E
CUT=54.08;POST=54.55
# 0-21 : boite a musique seule + nappe grave
t=0.;i=0
while t<CUT-.1:
    n=MEL[i%16]
    if n is not None:put(t,box(n+(12 if 29<t<36 else 0)),.22 if t<21 else .18,.15*np.sin(i))
    t+=BEAT/2;i+=1
for k,t0 in enumerate(np.arange(0,CUT,4*BEAT)):
    c=CH[k%4];d=min(4*BEAT,CUT-t0)
    for j,n in enumerate(c[1:]):put(t0,string(n,d,.6),.025 if t0<21 else .05 if t0<38.5 else .075,(j-1)*.4)
    put(t0,bass(c[0],1.5),.25 if t0>21 else .12)
# 21-36,7 : pulsation, tambours qui arrivent
for t0 in np.arange(21.29,36.6,BEAT):
    put(t0,taiko(.6,140,70),.12 if t0<29.3 else .25)
    if t0>29.3:put(t0+BEAT/2,taiko(.4,200,110),.1)
# 36,7-38,5 : tout se coupe (le mec a bouge)
out[int(36.7*sr):int(38.45*sr)]*=np.linspace(1,0,int(38.45*sr)-int(36.7*sr))[:,None]**3
# 38,5-50 : le grand theme
for t0 in np.arange(38.52,50.1,BEAT):
    put(t0,taiko(1.0,110,45),.4);put(t0+BEAT/2,taiko(.5,180,90),.15)
    if (round((t0-38.52)/BEAT))%4==0:put(t0,taiko(1.4,80,32),.4)
for k,t0 in enumerate(np.arange(38.52,50.1,4*BEAT)):
    c=CH[k%4]
    for j,n in enumerate(c[1:]):put(t0,string(n+12,4*BEAT,.15),.06,(j-1)*.5)
# 50-51,9 : creux (la nuit), puis montee jusqu'au noir
for t0 in np.arange(51.86,CUT,BEAT/2):put(t0,taiko(.5,150,70),.15+.25*(t0-51.86)/2.2)
r=T(CUT-50.1);put(50.1,f(rng.normal(0,1,len(r)),300,6000)*(r/r[-1])**2*.2)
out[int(CUT*sr):int(POST*sr)]=0
# affiche : impact et grand accord
put(POST,taiko(3,70,26),.9)
for j,n in enumerate((57,60,64,69)):put(POST,string(n,D-POST+.5,.05),.08,(j-1.5)*.4)
put(POST,bass(45,4),.4)
out[int(CUT*sr):int(POST*sr)]=0
o=out[:N];o=o/abs(o).max()*.9
e=np.minimum(1,(D-np.arange(N)/sr)/.6)[:,None];o*=e
wavfile.write('musique.wav',sr,(o*32767).astype(np.int16));print('musique ok')
