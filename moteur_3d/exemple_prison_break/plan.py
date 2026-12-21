# Dessine le plan de prison (tatouage + maquette) : plan.f32, rd.f32, rp.f32, route.f32
import numpy as np,cv2,math,random
from PIL import Image,ImageDraw,ImageFont
# plan: 680x1040 px -> .34 x .52 m on the back ; x20 for the 3D plan
W,H=680,1040
im=np.zeros((H,W),np.uint8)
def L(*p,w=7):
    for a,b in zip(p,p[1:]): cv2.line(im,a,b,255,w,cv2.LINE_8)
def R(a,b,c,d,w=7): L((a,b),(c,b),(c,d),(a,d),(a,b),w=w)
R(40,40,640,1000,w=10)
for x,y in((40,40),(640,40),(40,1000),(640,1000)):
    cv2.circle(im,(x,y),34,0,-1); cv2.circle(im,(x,y),34,255,8)
# cell block A (left) and B (right)
R(90,110,250,520)
for y in range(110,520,51): L((90,y),(160,y)); 
L((160,110),(160,520))
for y in range(135,520,51): cv2.rectangle(im,(156,y-9),(165,y+9),0,-1)
R(430,110,590,420)
for y in range(110,420,51): L((520,y),(590,y))
L((520,110),(520,420))
for y in range(135,420,51): cv2.rectangle(im,(515,y-9),(525,y+9),0,-1)
# round yard
cv2.circle(im,(340,300),78,255,7);cv2.circle(im,(340,300),46,255,5);cv2.circle(im,(340,300),14,255,-1)
for a in range(0,360,45):
    c,s=math.cos(math.radians(a)),math.sin(math.radians(a)); L((int(340+46*c),int(300+46*s)),(int(340+78*c),int(300+78*s)),w=5)
L((340,40),(340,222)); L((340,378),(340,560))
# lower part : infirmary, corridors, chapel
R(90,580,300,760); L((90,670),(200,670)); L((200,580),(200,760)); L((245,580),(245,690))
R(380,480,590,700); L((380,590),(480,590)); L((480,480),(480,640)); L((535,560),(590,560)); L((535,560),(535,700))
R(90,820,420,950); L((200,820),(200,890)); L((300,880),(300,950)); 
cv2.ellipse(im,(505,850),(80,90),0,0,360,255,7); cv2.ellipse(im,(505,850),(46,54),0,0,360,255,5); L((505,760),(505,796)); L((505,904),(505,1000))
L((300,640),(380,640)); L((340,560),(300,600)); L((300,720),(400,720),(400,820))
for x,y,w,h in((250,240,0,34),(430,300,0,34),(300,650,0,26),(380,650,0,26),(330,820,34,0),(170,520,34,0),(150,580,34,0)):
    cv2.rectangle(im,(x-7,y),(x+7+w,y+h+ (7 if w else 0)),0,-1)
def sdf(im):
    return (cv2.distanceTransform(255-im,cv2.DIST_L2,5)-cv2.distanceTransform(im,cv2.DIST_L2,5)).astype(np.float32)
s=cv2.GaussianBlur(sdf(im),(0,0),1.2); s.tofile('plan.f32')
# route distance + progress
pts=[(125,390),(200,390),(200,550),(170,560),(170,625),(270,625),(270,740),(340,740),(340,790),(330,850),(250,850),(250,985),(460,985),(610,985),(610,1040)]
n=[];
for a,b in zip(pts,pts[1:]):
    d=math.dist(a,b); n+= [(a[0]+(b[0]-a[0])*t/d,a[1]+(b[1]-a[1])*t/d) for t in np.arange(0,d,3)]
n=np.array(n,np.float32); np.concatenate([[len(n)],n.ravel()]).astype(np.float32).tofile('route.f32')
yy,xx=np.mgrid[0:H,0:W].astype(np.float32); best=np.full((H,W),1e9,np.float32);prog=np.zeros((H,W),np.float32)
for i,(x,y) in enumerate(n):
    d=np.hypot(xx-x,yy-y); m=d<best; best[m]=d[m]; prog[m]=i/len(n)
best.tofile('rd.f32');prog.tofile('rp.f32')
