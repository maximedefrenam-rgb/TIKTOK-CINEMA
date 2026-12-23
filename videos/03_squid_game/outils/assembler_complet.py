# Assemble la video complete : debut recale (plans_720/v2) + suite (plans_suite.txt) + noir + affiche nette, son, sous-titres
# python3 outils/assembler_complet.py   -> squid_game.mp4 (avec musique) et squid_game_sans_musique.mp4
import subprocess,json
V='/home/user/TIKTOK-CINEMA/videos/03_squid_game';P=V+'/plans_720';M='/home/user/TIKTOK-CINEMA/moteur_3d'
FIN=61.7;NOIR=(54.08,54.55)
run=lambda c:subprocess.run(c,check=True)
fr=lambda t:round(t*30)
liste=[f"file '{P}/v2/{n}.mp4'" for n,a,b in json.load(open(V+'/outils/debut_v2.json'))]
for l in open(V+'/outils/plans_suite.txt'):
    if l.startswith('#') or not l.strip():continue
    liste.append(f"file '{P}/{l.split()[0]}.mp4'")
nb=fr(NOIR[1])-fr(NOIR[0]);run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','lavfi','-i','color=black:s=720x1280:r=30','-frames:v',str(nb),'-c:v','libx264','-crf','14','-pix_fmt','yuv420p',P+'/c_noir.mp4'])
liste.append(f"file '{P}/c_noir.mp4'");open(P+'/liste_complet.txt','w').write('\n'.join(liste)+'\n')
na=fr(FIN)-fr(NOIR[1]);run(['python3',M+'/couverture.py',V+'/couverture.jpg','nette',str(na/30),'1080','1920','#1f9e74',P+'/c_affiche.mp4'])
for son,sortie in (('mix_musique.wav','complet_sans_st.mp4'),('mix.wav','complet_sans_st_sm.mp4')):
    run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','concat','-safe','0','-i',P+'/liste_complet.txt','-i',P+'/c_affiche.mp4','-i',V+'/son/'+son,'-filter_complex',
     '[0:v]scale=1080:1920:flags=lanczos,unsharp=5:5:0.4,setsar=1[a];[1:v]setsar=1[b];[a][b]concat=n=2:v=1[v];[2:a]loudnorm=I=-14:TP=-1.5[s]','-map','[v]','-map','[s]',
     '-c:v','libx264','-crf','16','-preset','medium','-pix_fmt','yuv420p','-c:a','aac','-b:a','256k','-ar','48000','-t',str(FIN),V+'/'+sortie])
import os;os.chdir(V);run(['python3','outils/soustitres.py','complet_sans_st.mp4','squid_game.mp4','54.05'])
run(['ffmpeg','-nostdin','-loglevel','error','-y','-i','squid_game.mp4','-i','complet_sans_st_sm.mp4','-map','0:v','-map','1:a','-c','copy','squid_game_sans_musique.mp4'])
print('FINI')
