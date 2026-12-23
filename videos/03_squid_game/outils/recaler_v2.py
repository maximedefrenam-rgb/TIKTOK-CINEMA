# Recale les plans 720p du debut (voix v1) sur la voix v2, sans recalculer la 3D.
# Coupes : meme ecart avant le mot qui suit. Dans chaque plan, ancrage sur le debut de chaque mot (deformation par morceaux, fondu entre images voisines).
import json,numpy as np,subprocess,cv2,os
V='/home/user/TIKTOK-CINEMA/videos/03_squid_game'
a=json.load(open(V+'/son/v1/mots.json'));b=json.load(open(V+'/son/mots.json'))
def nouv(t):
    k=int(np.argmin([abs(w[1]-t) for w in a]));return max(0,b[k][1]-(a[k][1]-t)) if t>0 else 0
EV={'cinquante-six','giflait','rond','triangle','carré','carte','métro'}
ANC=[k for k,w in enumerate(a) if (k and w[1]-a[k-1][2]>.12) or w[0] in EV]
L=[l.split() for l in open(V+'/outils/plans_debut.txt') if not l.startswith('#')]
cuts=[0]+[2.95 if l[0]=='p02' else nouv(float(l[4])) for l in L[:-1]]+[b[next(i for i,w in enumerate(a) if w[0]=='Ce')][1]-.0]
os.makedirs(V+'/plans_720/v2',exist_ok=True);W,H=720,1280;out=[]
for i,l in enumerate(L):
    a0,a1=float(l[3]),float(l[4]);n0,n1=cuts[i],cuts[i+1]
    n0f,n1f=round(n0*30),round(n1*30)
    A=[(a0,n0)]+[(a[k][1],b[k][1]) for k in ANC if a0+.15<a[k][1]<a1-.15 and n0+.1<b[k][1]<n1-.1]+[(a1,n1)]
    o=np.array([x for x,_ in A]);n=np.array([y for _,y in A])
    rd=subprocess.run(['ffmpeg','-v','error','-i',f'{V}/plans_720/{l[0]}.mp4','-f','rawvideo','-pix_fmt','bgr24','-'],capture_output=True).stdout
    fr=np.frombuffer(rd,np.uint8).reshape(-1,H,W,3)
    wr=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-crf','14','-pix_fmt','yuv420p',f'{V}/plans_720/v2/{l[0]}.mp4'],stdin=subprocess.PIPE)
    sp=[]
    for k in range(n0f,n1f):
        t=k/30;u=(float(np.interp(t,n,o))-a0)*30;u=min(max(u,0),len(fr)-1);i0=int(u);i1=min(i0+1,len(fr)-1);al=u-i0
        img=fr[i0] if al<.08 else cv2.addWeighted(fr[i0],1-al,fr[i1],al,0);wr.stdin.write(img.tobytes())
    wr.stdin.close();wr.wait();r=np.diff(o)/np.maximum(1e-3,np.diff(n))
    print(l[0],round(n0,2),round(n1,2),n1f-n0f,'vit',r.min().round(2),r.max().round(2));out.append([l[0],n0,n1])
json.dump(out,open(V+'/outils/debut_v2.json','w'))
