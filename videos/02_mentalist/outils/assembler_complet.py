# Assemble la video complete : debut valide (r_*.mp4) + suite (plans_suite.txt) + noir + affiche, son, sous-titres
# python3 outils/assembler_complet.py
import subprocess,math,numpy as np,cv2,os
V='/home/user/TIKTOK-CINEMA/videos/02_mentalist';P=V+'/plans_720';M='/home/user/TIKTOK-CINEMA/moteur_3d'
FIN=65.0;NOIR=(58.20,58.72)
run=lambda c:subprocess.run(c,check=True)
fr=lambda t:round(t*30)
# arrets sur image + cercle lumineux : plan -> (temps local du gel, x, y, rayon) en fraction de l'image
CERCLE={'s17a':(1.0,.57,.45,.10),'s17b':(.95,.44,.47,.14),'s17c':(.95,.49,.48,.11)}
L=[l.split() for l in open(V+'/outils/plans_suite.txt') if l.strip() and not l.startswith('#')]
liste=[l.strip() for l in open(P+'/liste_r.txt') if l.strip()]
t_prev=13.97
for n,sc,v,o,a,b in L:
    a=max(float(a),t_prev);b=float(b);nf=fr(b)-fr(a);t_prev=b;out=f'{P}/c_{n}.mp4'
    if n=='s21b':   # ralenti avant le choc, puis on repart d'un coup
        vf=f"[0:v]trim=0:0.7,setpts=(PTS-STARTPTS)/0.61[x];[0:v]trim=0.7:1.4,setpts=PTS-STARTPTS[y];[x][y]concat=n=2:v=1[z];[z]fps=30"
        run(['ffmpeg','-nostdin','-loglevel','error','-y','-i',f'{P}/{n}.mp4','-filter_complex',vf,'-frames:v',str(nf),'-c:v','libx264','-crf','14','-pix_fmt','yuv420p',out])
    else:
        run(['ffmpeg','-nostdin','-loglevel','error','-y','-i',f'{P}/{n}.mp4','-vf','fps=30','-frames:v',str(nf),'-c:v','libx264','-crf','14','-pix_fmt','yuv420p',out])
    if n in CERCLE:
        tg,cx,cy,r=CERCLE[n];cap=cv2.VideoCapture(out);F=[]
        while True:
            ok,im=cap.read()
            if not ok:break
            F.append(im)
        k0=fr(tg);H,W=F[0].shape[:2];yy,xx=np.mgrid[0:H,0:W].astype(np.float32);R=np.sqrt((xx-cx*W)**2+(yy-cy*H)**2)
        tmp=out[:-4]+'_c.mp4';e=subprocess.Popen(['ffmpeg','-y','-loglevel','error','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-crf','14','-pix_fmt','yuv420p',tmp],stdin=subprocess.PIPE)
        for i in range(len(F)):
            if i<k0:e.stdin.write(F[i].tobytes());continue
            j=i-k0;g=F[k0].astype(np.float32)/255;rr=r*W*(1+.35*max(0,1-j/4))      # image figee, cercle qui se resserre en 4 images
            ring=np.exp(-((R-rr)/(2.2*W/720))**2);glow=np.exp(-((R-rr)/(14*W/720))**2)*.35
            dim=np.clip(1-.45*np.clip((R-rr)/(.25*W),0,1),.55,1)[...,None]
            col=np.array([246,241,235],np.float32)[None,None,:]/255                # blanc teinte bleu-gris (BGR)
            o=g*dim+(ring+glow)[...,None]*col*min(1,(j+1)/2);e.stdin.write((np.clip(o,0,1)*255).astype(np.uint8).tobytes())
        e.stdin.close();e.wait();os.replace(tmp,out)
    liste.append(f"file '{out}'");print(n,nf,'images')
# noir
nb=fr(NOIR[1])-fr(NOIR[0]);run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','lavfi','-i',f'color=black:s=720x1280:r=30','-frames:v',str(nb),'-c:v','libx264','-crf','14','-pix_fmt','yuv420p',P+'/c_noir.mp4'])
liste.append(f"file '{P}/c_noir.mp4'")
open(P+'/liste_complet.txt','w').write('\n'.join(liste)+'\n')
# affiche nette en 1080x1920
na=fr(FIN)-fr(NOIR[1]);run(['python3',M+'/couverture.py',V+'/couverture.jpg','nette',str(na/30),'1080','1920','#6f8fa6',P+'/c_affiche.mp4'])
# 720 -> 1080, + affiche, + son
run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','concat','-safe','0','-i',P+'/liste_complet.txt','-i',P+'/c_affiche.mp4','-i',V+'/son/mix.wav','-filter_complex',
     '[0:v]scale=1080:1920:flags=lanczos,unsharp=5:5:0.4,setsar=1[a];[1:v]setsar=1[b];[a][b]concat=n=2:v=1[v];[2:a]loudnorm=I=-14:TP=-1.5[s]','-map','[v]','-map','[s]',
     '-c:v','libx264','-crf','16','-preset','medium','-pix_fmt','yuv420p','-c:a','aac','-b:a','256k','-ar','48000','-t',str(FIN),V+'/complet_sans_st.mp4'])
os.chdir(V);run(['python3','outils/soustitres.py','complet_sans_st.mp4','mentalist.mp4','58.17'])
print('FINI')
