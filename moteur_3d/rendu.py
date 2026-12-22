# python3 rendu.py LARGEUR HAUTEUR IMAGE_DEBUT IMAGE_FIN PAS SORTIE COULEUR [COUPES] [DECOR VARIANTE]
#   DECOR VARIANTE : mode plan (images comptees depuis le debut du plan), ex. "" 10 0
#   SORTIE : fichier .mp4 (video d'un plan) ou dossier existant (images fixes .jpg)
#   COULEUR : ex. "#e84a0a"      COUPES : numeros d'image des changements de plan, ex. "72,135,186"
import sys, os, subprocess, numpy as np, cv2
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from couleur import table
W,H,a,b,s=map(int,sys.argv[1:6]);out=sys.argv[6]
LUT=table(sys.argv[7]);REDC=os.environ.get('RED');LUTR=table(REDC) if REDC else None
yy,xx=np.mgrid[0:H,0:W].astype(np.float32);vig=1-.42*np.clip(((xx/W-.5)**2*1.5+(yy/H-.5)**2*1.25)*1.9,0,1)
rng=np.random.default_rng(3);GR=[cv2.GaussianBlur(rng.normal(0,1,(H,W)).astype(np.float32),(0,0),.7)*1.6 for _ in range(6)]
BLOOM=float(os.environ.get('BLOOM','1'));GRAIN=float(os.environ.get('GRAIN','1'))   # 0.5 = moitie moins de halo
CUT=[int(v) for v in sys.argv[8].split(',')] if len(sys.argv)>8 and sys.argv[8] else []
def grade(L,f,M=None):
    L=np.nan_to_num(np.minimum(L,6.)).astype(np.float32)
    q=cv2.resize(L,(W//4,H//4),interpolation=cv2.INTER_AREA);k=W/720
    hi=np.maximum(q-.55,0)
    bl=cv2.GaussianBlur(hi,(0,0),3*k)*.30+cv2.GaussianBlur(hi,(0,0),11*k)*.20+cv2.GaussianBlur(q,(0,0),32*k)*.09
    bl*=BLOOM
    L=(L+cv2.resize(bl,(W,H),interpolation=cv2.INTER_LINEAR))*vig
    for c in CUT:            # flash on each cut
        if 0<=f-c<4: L=L*(1+.9*(1-(f-c)/4))+.22*(1-(f-c)/4)**2
    x=1-np.exp(-L*1.55)
    x=x+GR[f%6]*(.009+.013*np.sqrt(np.clip(x,0,1)))*GRAIN
    i=np.clip(x*4095,0,4094).astype(np.int32)
    if M is not None:            # peinture rouge (smileys, fils) : meme lumiere, autre couleur
        m=np.clip(cv2.GaussianBlur(M,(0,0),.6),0,1)[...,None];ir=np.clip(np.minimum(x*1.15,.56)*4095,0,4094).astype(np.int32)   # rouge sature : on ne monte pas vers le blanc
        return np.clip(LUT[i]*(1-m)+LUTR[ir]*m,0,255).astype(np.uint8)
    return np.clip(LUT[i],0,255).astype(np.uint8)
p=subprocess.Popen(['./moteur']+[str(v) for v in(W,H,a,b,s)]+sys.argv[9:11],stdout=subprocess.PIPE)
if out.endswith('.mp4'):
    e=subprocess.Popen(['ffmpeg','-y','-loglevel','error','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-crf','17','-preset','veryfast','-pix_fmt','yuv420p',out],stdin=subprocess.PIPE)
for f in range(a,b,s):
    L=np.frombuffer(p.stdout.read(W*H*4),np.float32).reshape(H,W)
    M=np.frombuffer(p.stdout.read(W*H*4),np.float32).reshape(H,W) if REDC else None
    im=grade(L,f,M)
    if out.endswith('.mp4'): e.stdin.write(im.tobytes())
    else: cv2.imwrite(f'{out}/{f:04d}.jpg',im,[1,92])
code=0
if out.endswith('.mp4'): e.stdin.close();code=e.wait()
sys.exit(code or p.wait())
