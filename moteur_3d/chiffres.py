# python3 chiffres.py -> chiffres.f32 : 5 cases 300x400, distance au bord (px) des chiffres 1 a 5 en Anton
import numpy as np,cv2,os
from PIL import Image,ImageDraw,ImageFont
D=os.path.dirname(os.path.abspath(__file__));f=ImageFont.truetype(D+'/police/anton.ttf',370);out=np.zeros((400,1500),np.float32)
for i in range(5):
    im=Image.new('L',(300,400));d=ImageDraw.Draw(im);b=d.textbbox((0,0),str(i+1),font=f);d.text((150-(b[0]+b[2])/2,200-(b[1]+b[3])/2),str(i+1),font=f,fill=255)
    a=(np.array(im)>127).astype(np.uint8)*255;s=cv2.distanceTransform(255-a,cv2.DIST_L2,5)-cv2.distanceTransform(a,cv2.DIST_L2,5);out[:,i*300:i*300+300]=cv2.GaussianBlur(s.astype(np.float32),(0,0),1)
    print(i+1,b)
out.tofile(D+'/chiffres.f32')
