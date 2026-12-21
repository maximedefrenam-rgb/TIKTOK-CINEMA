#!/bin/bash
# v2 : accelere chaque plan deja rendu (plans/) a sa nouvelle duree (plans.txt) -> plans_v3/
V=$(cd "$(dirname "$0")/.." && pwd);M=$V/../../moteur_3d;cd $M
paste <(grep -v '^#' $V/plans_v1.txt) <(grep -v '^#' $V/plans.txt) | while read n dc va a b fr n2 dc2 va2 a2 b2 fr2; do
  i=$V/plans/$n.mp4;o=$V/plans_v3/$n.mp4;N=$((b2-a2));O=$((b-a))
  case $dc in
    C) python3 couverture.py $V/couverture.jpg $va $(python3 -c "print($N/30)") 1080 1920 "#e84a0a" $o </dev/null ;;
    *) ffmpeg -nostdin -loglevel error -y -i $i -vf "setpts=PTS*$N/$O,$( [ $N -gt $O ] && echo framerate=fps=30 || echo fps=30 )" -frames:v $N -c:v libx264 -crf 16 -preset veryfast -pix_fmt yuv420p -an $o ;;
  esac
  echo "$n $N $(ffprobe -v error -count_frames -select_streams v -show_entries stream=nb_read_frames -of csv=p=0 $o)"
done
