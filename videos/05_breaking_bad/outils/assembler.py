# Assemble : plans_720/*.mp4 (ordre de plans.txt) + noir + affiche nette, 1080x1920, sous-titres, son.
# python3 outils/assembler.py  -> breaking_bad.mp4 (avec musique) et breaking_bad_sans_musique.mp4
import subprocess,os
V='/home/user/TIKTOK-CINEMA/videos/05_breaking_bad';P=V+'/plans_720';M='/home/user/TIKTOK-CINEMA/moteur_3d';os.chdir(V)
FIN=62.4;NOIR=(59.83,60.33);fr=lambda t:round(t*30);run=lambda c:subprocess.run(c,check=True);ff=['ffmpeg','-nostdin','-loglevel','error','-y']
L=[l.split() for l in open('outils/plans.txt') if l[0]!='#'];tot=0
for l in L:
    n=int(subprocess.run(['ffprobe','-v','error','-count_packets','-select_streams','v','-show_entries','stream=nb_read_packets','-of','csv=p=0',f'{P}/{l[0]}.mp4'],capture_output=True,text=True).stdout.strip().strip(','))
    assert n==fr(float(l[4]))-fr(float(l[3])),(l[0],n);tot+=n
assert tot==fr(NOIR[0]),tot
run(ff+['-f','lavfi','-i','color=black:s=720x1280:r=30','-frames:v',str(fr(NOIR[1])-fr(NOIR[0])),'-c:v','libx264','-crf','14','-pix_fmt','yuv420p',P+'/c_noir.mp4'])
open(P+'/liste.txt','w').write(''.join(f"file '{P}/{n}.mp4'\n" for n in [l[0] for l in L]+['c_noir']))
run(['python3',M+'/couverture.py',V+'/couverture.jpg','nette',str((fr(FIN)-fr(NOIR[1]))/30),'1080','1920','#f2b632',P+'/c_affiche.mp4'])
run(ff+['-f','concat','-safe','0','-i',P+'/liste.txt','-i',P+'/c_affiche.mp4','-i','son/mix_musique.wav','-filter_complex',
 '[0:v]scale=1080:1920:flags=lanczos,unsharp=5:5:0.4,setsar=1[a];[1:v]setsar=1[b];[a][b]concat=n=2:v=1[v];[2:a]loudnorm=I=-14:TP=-1.5,aresample=192000,alimiter=limit=0.75:level=false:attack=2:release=60,aresample=48000[s]','-map','[v]','-map','[s]','-c:v','libx264','-crf','14','-preset','medium','-pix_fmt','yuv420p','-c:a','aac','-b:a','256k','-ar','48000','-t',str(FIN),'sans_st.mp4'])
run(['python3','outils/soustitres.py','sans_st.mp4','breaking_bad.mp4',str(NOIR[0]-.02)])
run(ff+['-i','breaking_bad.mp4','-i','son/mix.wav','-map','0:v','-map','1:a','-c:v','copy','-af','loudnorm=I=-14:TP=-1.5,aresample=192000,alimiter=limit=0.75:level=false:attack=2:release=60,aresample=48000','-c:a','aac','-b:a','256k','-ar','48000','-t',str(FIN),'breaking_bad_sans_musique.mp4']);print('FINI')
