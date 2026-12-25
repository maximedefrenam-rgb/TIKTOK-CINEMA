#!/bin/bash
# Calcul complet : un MP4 720x1280 par plan dans plans_720/ (outils/plans.txt). Saute les plans deja faits. outils/calcul.sh [plans...]
V=/home/user/TIKTOK-CINEMA/videos/05_breaking_bad;cd /home/user/TIKTOK-CINEMA/moteur_3d;t0=$(date +%s);mkdir -p $V/plans_720
grep -v "^#" $V/outils/plans.txt | while read n sc v a b t; do [ $# -gt 0 ] && [[ " $* " != *" $n "* ]] && continue
 [ -s $V/plans_720/$n.mp4 ] && continue
 s=$(date +%s);nf=$(python3 -c "print(round($b*30)-round($a*30))");d=$V/plans_720/i_$n;rm -rf $d;mkdir -p $d
 RED='#3fae49' GRAIN=.6 BLOOM=.5 python3 rendu.py 720 1280 0 $nf 1 $d "#f2b632" "" $sc $v >/dev/null 2>$V/plans_720/erreur_$n.txt
 [ $(ls $d | wc -l) = $nf ] && ffmpeg -nostdin -loglevel error -y -framerate 30 -i $d/%04d.jpg -c:v libx264 -crf 14 -pix_fmt yuv420p $V/plans_720/tmp_$n.mp4 && mv $V/plans_720/tmp_$n.mp4 $V/plans_720/$n.mp4 && rm -r $d $V/plans_720/erreur_$n.txt || echo "ECHEC $n"
 echo "$n $nf images $(( $(date +%s)-s )) s"; done
echo "TOTAL $(( $(date +%s)-t0 )) s";echo FINI
