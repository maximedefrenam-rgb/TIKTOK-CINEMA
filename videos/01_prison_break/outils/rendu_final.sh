#!/bin/bash
# Rend chaque plan en 1080x1920 dans plans/ (saute les plans deja faits)
V=$(cd "$(dirname "$0")/.." && pwd);M=$V/../../moteur_3d;cd $M
grep -v '^#' $V/plans.txt | while read n dc va a b fr; do
  [ -z "$n" ] && continue; o=$V/plans/$n.mp4; [ -s $o ] && continue; N=$((b-a))
  case $dc in
    C) python3 couverture.py $V/couverture.jpg $va $(python3 -c "print($N/30)") 1080 1920 "#e84a0a" $o ;;
    N) ffmpeg -nostdin -loglevel error -y -f lavfi -i color=c=black:s=1080x1920:r=30 -frames:v $N -c:v libx264 -crf 17 -preset veryfast -pix_fmt yuv420p $o ;;
    *) python3 rendu.py 1080 1920 0 $N 1 $o.tmp.mp4 "#e84a0a" "" $dc $va 2>/dev/null && mv $o.tmp.mp4 $o ;;
  esac
  echo "$n $(date +%T)"
done
echo FINI
