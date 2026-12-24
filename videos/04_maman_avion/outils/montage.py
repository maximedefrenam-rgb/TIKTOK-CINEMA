import cv2,sys,glob,os,numpy as np
D,o,c=sys.argv[1],sys.argv[2],int(sys.argv[3]);names=sys.argv[4:] or sorted(os.path.basename(f)[:-4] for f in glob.glob(D+'/p*.jpg'))
I=[]
for n in names:
    im=cv2.imread(f'{D}/{n}.jpg');cv2.putText(im,n[1:],(8,30),0,.8,(0,0,0),5);cv2.putText(im,n[1:],(8,30),0,.8,(255,255,255),2);I.append(im)
while len(I)%c:I.append(np.zeros_like(I[0]))
cv2.imwrite(o,np.vstack([np.hstack(I[i:i+c]) for i in range(0,len(I),c)]),[1,88])
