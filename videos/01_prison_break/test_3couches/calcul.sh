#!/bin/bash
# Calcule l'extrait "3 couches" en 720p (un fichier par plan), chronometre
D=/home/user/TIKTOK-CINEMA/videos/01_prison_break/test_3couches;cd /home/user/TIKTOK-CINEMA/moteur_3d
t0=$(date +%s)
for x in "a_juge 14 0 1 175" "b_cellule 13 2 1 56" "c_derriere 13 1 0.638 213"; do set -- $x
 s=$(date +%s);GRAIN=.6 BLOOM=.5 TSCALE=$4 python3 rendu.py 720 1280 0 $5 1 $D/plans_720/$1.mp4 "#e84a0a" "" $2 $3 2>/dev/null
 echo "$1 $5 images $(( $(date +%s)-s )) s"; done
echo "TOTAL $(( $(date +%s)-t0 )) s";echo FINI
