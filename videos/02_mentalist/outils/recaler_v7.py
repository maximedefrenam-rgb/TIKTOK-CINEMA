# Recale la video deja montee (voix v6) sur la voix v7 sans recalculer la 3D.
# Ancrage : debut de chaque groupe de mots (v6 -> v7), noir et affiche. Images interpolees (fondu entre 2 images voisines, jamais a travers une coupe).
import json,numpy as np,subprocess,cv2
V='/home/user/TIKTOK-CINEMA/videos/02_mentalist'
a=json.load(open(V+'/son/v6/mots.json'));b=json.load(open(V+'/son/mots.json'))
A=[(0.,0.)]
for i,w in enumerate(a):
    if i and w[1]-a[i-1][2]>.15 and w[1]<58: A.append((w[1],b[i][1]))
A+= [(58.17,58.55),(58.72,59.09),(65.0,65.6)]
json.dump(A,open(V+'/son/carte_v7.json','w'))
FIN=65.6;W,H=1080,1920
o=np.array([x for x,_ in A]);n=np.array([y for _,y in A])
src=V+'/complet_sans_st.mp4'
rd=subprocess.Popen(['ffmpeg','-v','error','-i',src,'-f','rawvideo','-pix_fmt','bgr24','-'],stdout=subprocess.PIPE)
fr=[];
while True:
    x=rd.stdout.read(W*H*3)
    if len(x)<W*H*3:break
    fr.append(np.frombuffer(x,np.uint8).reshape(H,W,3))
print('images source',len(fr))
wr=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-crf','16','-preset','medium','-pix_fmt','yuv420p',V+'/plans_720/video_v7.mp4'],stdin=subprocess.PIPE)
sp=[]
for k in range(int(FIN*30)):
    t=k/30;u=float(np.interp(t,n,o))*30;i=min(int(u),len(fr)-1);j=min(i+1,len(fr)-1);al=u-i
    f0,f1=fr[i],fr[j]
    if al<.08 or np.abs(f0[::8,::8].astype(int)-f1[::8,::8]).mean()>18:img=f0 if al<.5 else f1
    else:img=cv2.addWeighted(f0,1-al,f1,al,0)
    wr.stdin.write(img.tobytes())
wr.stdin.close();wr.wait()
r=np.diff(o)/np.diff(n);print('vitesse min',r.min().round(2),'max',r.max().round(2))
