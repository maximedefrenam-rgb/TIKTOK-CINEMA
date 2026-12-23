#!/bin/bash
# Assemble les plans 720p du debut, agrandit en 1080x1920, ajoute le son puis les sous-titres
V=/home/user/TIKTOK-CINEMA/videos/03_squid_game;cd $V
grep -v "^#" outils/plans_debut.txt | awk -v v=$V '{print "file \x27" v "/plans_720/" $1 ".mp4\x27"}' > plans_720/liste.txt
ffmpeg -nostdin -loglevel error -y -f concat -safe 0 -i plans_720/liste.txt -i son/mix_debut.wav -vf "scale=1080:1920:flags=lanczos,unsharp=5:5:0.4" -c:v libx264 -crf 16 -preset medium -pix_fmt yuv420p -c:a aac -b:a 256k -af loudnorm=I=-14:TP=-1.5 -t 22.5 debut_sans_st.mp4
python3 outils/soustitres.py debut_sans_st.mp4 squid_debut.mp4 22.45 > /dev/null
echo ASSEMBLE
