# python3 smiley.py MODELE.png -> smiley.f32 (500 x 683, couverture de la peinture 0..1, lue par le decor 15-18)
import sys,cv2,numpy as np
im=cv2.imread(sys.argv[1],cv2.IMREAD_UNCHANGED).astype(np.float32)/255
a=im[...,3] if im.shape[2]==4 else 1-cv2.cvtColor(im[...,:3],cv2.COLOR_BGR2GRAY)
red=np.clip((im[...,2]-im[...,1])*1.6,0,1)
c=a*np.maximum(red,.0);c=np.clip(c/c.max(),0,1)
c=cv2.resize(c,(500,683),interpolation=cv2.INTER_AREA)
c=cv2.copyMakeBorder(c,0,0,0,0,cv2.BORDER_CONSTANT)
c.astype(np.float32).tofile('smiley.f32');print('smiley.f32 ok',c.shape,round(float(c.mean()),3))
