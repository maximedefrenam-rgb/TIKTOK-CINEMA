# Recale les plans 720p deja calcules sur la voix v5 (plus rapide) : fenetre source + vitesse, nombre d'images exact
import subprocess
V='/home/user/TIKTOK-CINEMA/videos/02_mentalist'
B=[0,29,45,62,107,125,161,189,206,251,290,330,369,419]   # limites en images (30 i/s)
S=[('p01',0,1.4),('p02',0,.85),('p03',.1,.9),('p04',0,1.5),('p05',0,.6),('p06',.4,1.4),('p07a',0,1.37),('p07b',.1,1.0),('p08',0,1.5),('p09',0,1.5),('p10a',0,1.5),('p10b',.1,1.5),('p11',.22,1.87)]
L=[]
for k,(n,a,b) in enumerate(S):
    nf=B[k+1]-B[k];d=nf/30;sp=(b-a)/d
    o=f'{V}/plans_720/r_{n}.mp4'
    subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-y','-i',f'{V}/plans_720/{n}.mp4','-vf',f'trim={a}:{b+.2},setpts=(PTS-STARTPTS)/{sp:.4f},fps=30','-frames:v',str(nf),'-c:v','libx264','-crf','14','-pix_fmt','yuv420p',o],check=True)
    L.append(f"file '{o}'");print(n,nf,'images, vitesse',round(sp,2))
open(f'{V}/plans_720/liste_r.txt','w').write('\n'.join(L)+'\n')
