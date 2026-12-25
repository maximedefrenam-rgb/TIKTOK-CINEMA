#!/bin/bash
# Images fixes : outils/planche.sh LARGEUR HAUTEUR DOSSIER [plans...]  -> une image par plan + planche.jpg
W=$1;H=$2;D=$3;shift 3;V=/home/user/TIKTOK-CINEMA/videos/05_breaking_bad;mkdir -p $D;cd /home/user/TIKTOK-CINEMA/moteur_3d
grep -v "^#" $V/outils/plans.txt | while read n sc v a b t;do [ $# -gt 0 ] && [[ " $* " != *" $n "* ]] && continue
 f=$(python3 -c "print(round($t*30))");mkdir -p $D/$n;RED='#3fae49' GRAIN=.6 BLOOM=.5 python3 rendu.py $W $H $f $((f+1)) 1 $D/$n "#f2b632" "" $sc $v 2>&1 | grep -oE "[0-9.]+s$" | sed "s/^/$n /" ;mv $D/$n/*.jpg $D/$n.jpg;rm -r $D/$n;done
