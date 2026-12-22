#!/bin/bash
# Assemble l'extrait : 720p -> 1080p, son de la v4, et video avant/apres
D=/home/user/TIKTOK-CINEMA/videos/01_prison_break/test_3couches;V=$D/..;cd $D
t0=$(date +%s)
ffmpeg -nostdin -loglevel error -y -i plans_720/a_juge.mp4 -i plans_720/b_cellule.mp4 -i plans_720/c_derriere.mp4 \
 -filter_complex "[0:v][1:v]concat=n=2:v=1[v1];[v1]trim=end=7.7,setpts=PTS-STARTPTS[A];[2:v]trim=end=7.12,setpts=PTS-STARTPTS[B];[A][B]concat=n=2:v=1,scale=1080:1920:flags=lanczos,fps=30[v]" \
 -map "[v]" -c:v libx264 -crf 17 -preset slow -pix_fmt yuv420p video_seule.mp4
ffmpeg -nostdin -loglevel error -y -ss 18.15 -t 7.7 -i $V/prison_break.mp4 -ss 50.3 -t 7.12 -i $V/prison_break.mp4 \
 -filter_complex "[0:a][1:a]concat=n=2:v=0:a=1[a];[0:v][1:v]concat=n=2:v=1[v]" -map "[v]" -map "[a]" -c:v libx264 -crf 17 -pix_fmt yuv420p -c:a aac -b:a 192k ancien_extrait.mp4
ffmpeg -nostdin -loglevel error -y -i video_seule.mp4 -i ancien_extrait.mp4 -map 0:v -map 1:a -c:v copy -c:a copy -shortest extrait_3couches_1080p.mp4
ffmpeg -nostdin -loglevel error -y -i ancien_extrait.mp4 -i extrait_3couches_1080p.mp4 -filter_complex "[0:v][0:a][1:v][1:a]concat=n=2:v=1:a=1[v][a]" -map "[v]" -map "[a]" -c:v libx264 -crf 18 -pix_fmt yuv420p -c:a aac -b:a 192k avant_apres.mp4
echo "ASSEMBLAGE $(( $(date +%s)-t0 )) s";echo FINI2
