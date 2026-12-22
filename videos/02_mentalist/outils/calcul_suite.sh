#!/bin/bash
# Calcule les plans de la suite (outils/plans_suite.txt) en 720x1280, un MP4 par plan dans plans_720/
V=/home/user/TIKTOK-CINEMA/videos/02_mentalist;M=/home/user/TIKTOK-CINEMA/moteur_3d;cd $M;t0=$(date +%s)
grep -v "^#" $V/outils/plans_suite.txt | while read n sc v o a b; do
 s=$(date +%s);nf=$(python3 -c "import math;print(math.ceil(($b-$a)*30)+3)")
 d=$V/plans_720/i_$n;mkdir -p $d;TOFF=$o RED='#d1121b' GRAIN=.6 BLOOM=.5 python3 rendu.py 720 1280 0 $nf 1 $d "#6f8fa6" "" $sc $v 2>/dev/null
 ffmpeg -nostdin -loglevel error -y -framerate 30 -i $d/%04d.jpg -c:v libx264 -crf 14 -pix_fmt yuv420p $V/plans_720/$n.mp4 && rm -r $d
 echo "$n $nf images $(( $(date +%s)-s )) s"; done
echo "TOTAL $(( $(date +%s)-t0 )) s";echo FINI
