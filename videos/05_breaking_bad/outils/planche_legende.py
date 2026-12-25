# Planche legendee : planche_legende.py DOSSIER_IMAGES SORTIE.jpg  (une image par plan de plans.txt, numero, temps, phrase dite)
import sys,json,os
from PIL import Image,ImageDraw,ImageFont
S,out=sys.argv[1:3];V=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
P=[l.split() for l in open(V+'/outils/plans.txt') if l[0]!='#'];M=json.load(open(V+'/son/mots.json'))
F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',14);B=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',15)
w,h,nc,ca=270,480,7,66;C=[(p[0][1:],float(p[3]),float(p[4]),S+'/'+p[0]+'.jpg',None) for p in P]+[('noir',59.83,60.33,None,'(silence)'),('fin',60.33,62.4,V+'/couverture.jpg',None)]
R=(len(C)+nc-1)//nc;im=Image.new('RGB',(nc*(w+8)+8,R*(h+ca)+8),(18,18,18));d=ImageDraw.Draw(im)
for i,(n,a,b,f,t) in enumerate(C):
    x,y=8+i%nc*(w+8),8+i//nc*(h+ca)
    if f:
        q=Image.open(f).convert('RGB')
        if n=='fin':q=q.resize((w,int(q.height*w/q.width)))
        im.paste(q,(x,y+(h-q.height)//2))
    else:d.rectangle((x,y,x+w,y+h),fill=(0,0,0))
    if t is None:t=' '.join(m[0] for m in M if a-.06<=m[1]<b-.06)
    d.text((x+2,y+h+4),f'{n}  {a:.1f} s',font=B,fill=(255,196,40));L=['']
    for k in t.split():
        if d.textlength(L[-1]+' '+k,font=F)>w-6:L.append('')
        L[-1]=(L[-1]+' '+k).strip()
    for j,l in enumerate(L[:2]):d.text((x+2,y+h+23+17*j),l,font=F,fill=(230,230,230))
im.save(out,quality=88)
