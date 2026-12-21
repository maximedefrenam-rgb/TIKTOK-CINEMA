# Assemble les images fixes en planche : python3 -I planche.py dossier sortie.jpg [colonnes] [filtre]
import sys,os,glob
from PIL import Image,ImageDraw
d,o=sys.argv[1],sys.argv[2];c=int(sys.argv[3]) if len(sys.argv)>3 else 8;flt=sys.argv[4] if len(sys.argv)>4 else ''
fs=sorted(f for f in glob.glob(d+'/*.jpg') if flt in os.path.basename(f));ims=[Image.open(f) for f in fs];w,h=ims[0].size
r=(len(ims)+c-1)//c;P=Image.new('RGB',(c*w,r*(h+18)),(20,20,20));D=ImageDraw.Draw(P)
for i,(f,im) in enumerate(zip(fs,ims)):x,y=i%c*w,i//c*(h+18);P.paste(im,(x,y+18));D.text((x+4,y+3),os.path.basename(f)[:-4],fill=(230,230,230))
P.save(o,quality=88);print(o,P.size)
