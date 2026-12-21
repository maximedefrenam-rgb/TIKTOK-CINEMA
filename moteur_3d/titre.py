# python3 titre.py "PRISON" "BREAK"   -> title.f32 (texture lue par la scene "titre" du moteur), 1 a 3 lignes
import sys,os,numpy as np,cv2
from PIL import Image,ImageDraw,ImageFont
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'police','anton.ttf')
L=sys.argv[1:];N=1000;t=Image.new('L',(N,N));d=ImageDraw.Draw(t);gap=70;hmax=(N-80-gap*(len(L)-1))/len(L)
R=[]
for s in L:
    b=d.textbbox((0,0),s,font=ImageFont.truetype(P,400));k=min(900/(b[2]-b[0]),hmax/(b[3]-b[1]))
    f=ImageFont.truetype(P,int(400*k));R.append((s,f,d.textbbox((0,0),s,font=f)))
y=(N-sum(b[3]-b[1] for _,_,b in R)-gap*(len(L)-1))/2
for s,f,b in R:
    d.text(((N-(b[2]-b[0]))/2-b[0],y-b[1]),s,font=f,fill=255);y+=b[3]-b[1]+gap
a=(np.array(t)>127).astype(np.uint8)*255
s=(cv2.distanceTransform(255-a,cv2.DIST_L2,5)-cv2.distanceTransform(a,cv2.DIST_L2,5)).astype(np.float32)
cv2.GaussianBlur(s,(0,0),1.0).tofile('title.f32');print('title.f32 ok')
