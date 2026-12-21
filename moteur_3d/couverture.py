# python3 couverture.py IMAGE floue|nette DUREE LARGEUR HAUTEUR COULEUR SORTIE.mp4
#   floue : passage eclair dans la couleur du film, illisible (vers 5 s)
#   nette : la vraie couverture, en vraies couleurs, qui claque a la fin
import sys,os,subprocess,numpy as np,cv2
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));from couleur import table
src,mode,D,W,H,col,out=sys.argv[1],sys.argv[2],float(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]),sys.argv[6],sys.argv[7]
im=cv2.imread(src);assert im is not None,'image illisible : '+src
LUT=table(col);n=round(D*30);rng=np.random.default_rng(2);k=W/720
yy,xx=np.mgrid[0:H,0:W].astype(np.float32);vig=1-.5*np.clip(((xx/W-.5)**2*1.4+(yy/H-.5)**2)*2,0,1)
G=[rng.normal(0,1,(H//2,W//2)).astype(np.float32) for _ in range(4)]
def warp(a,s,dx,dy,rot=0,flags=cv2.INTER_AREA):
    h,w=a.shape[:2];M=cv2.getRotationMatrix2D((w/2,h/2),rot,s);M[0,2]+=W/2-w/2+dx;M[1,2]+=H/2-h/2+dy
    return cv2.warpAffine(a,M,(W,H),flags=cv2.INTER_LINEAR,borderMode=cv2.BORDER_CONSTANT)
h,w=im.shape[:2];fit=min(W*.80/w,H*.66/h);im=cv2.resize(im,None,fx=fit*1.12,fy=fit*1.12,interpolation=cv2.INTER_AREA if fit<1 else cv2.INTER_CUBIC);h,w=im.shape[:2]
e=subprocess.Popen(['ffmpeg','-y','-loglevel','error','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-crf','17','-preset','veryfast','-pix_fmt','yuv420p',out],stdin=subprocess.PIPE)
P=rng.random((130,5)).astype(np.float32)
if mode=='floue':
    g=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY).astype(np.float32)/255;g=(g-g.min())/(np.ptp(g)+1e-6)
    small=cv2.resize(g,(10,15),interpolation=cv2.INTER_AREA);bl=cv2.GaussianBlur(cv2.resize(small,(w,h),interpolation=cv2.INTER_CUBIC),(0,0),14*k)
for f in range(n):
    t=f/30;sh=np.exp(-t*9)*16*k;dx,dy=np.sin(t*95)*sh,np.cos(t*80)*sh;fl=max(0,1-f/4)
    if mode=='floue':
        L=warp(bl,1.75-.25*min(1,t/.5)+.12*t,dx,dy,2.5*np.sin(t*3))*.95+.03+.35*fl
        L=L*vig+cv2.resize(G[f%4],(W,H))*.02;o=LUT[np.clip(L*4095,0,4095).astype(int)]
    else:
        z=min(1,t/.2);s=(1/1.12)*(1+1.1*(1-z*z)+.022*t)
        a=warp(im,s,dx,dy);m=warp(np.full((h,w),255,np.uint8),s,dx,dy)
        q=cv2.resize(m,(W//4,H//4)).astype(np.float32)/255;gl=cv2.GaussianBlur(q,(0,0),7*k)*.75+cv2.GaussianBlur(q,(0,0),34*k)*1.25
        L=(cv2.resize(gl,(W,H))*(.62+.05*np.sin(t*2.3))+.5*fl)*vig
        for x,y,v,r,b in P:
            px=int((x+.02*np.sin(t+r*9))*W);py=int(((y-t*.05*(.3+v))%1)*H);cv2.circle(L,(px,py),max(1,int(2.2*r*k)),float(.35+.6*b),-1,cv2.LINE_AA)
        L+=cv2.resize(G[f%4],(W,H))*.014;o=LUT[np.clip(L*4095,0,4095).astype(int)]
        A=(m.astype(np.float32)/255)[...,None];o=o*(1-A)+(a.astype(np.float32)+90*fl)*A
    e.stdin.write(np.clip(o,0,255).astype(np.uint8).tobytes())
e.stdin.close();sys.exit(e.wait())
