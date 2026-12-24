# Sous-titres Anton sur la video assemblee : python3 soustitres.py ENTREE.mp4 SORTIE.mp4 FIN_SOUS_TITRES
# 1 a 3 mots, cales sur mots.json ; blanc chaud, mots-cles dores (20 % plus gros) ; ombre douce, pas de fond.
import json,sys,subprocess,numpy as np,cv2
from PIL import Image,ImageDraw,ImageFont
src,out,FIN=sys.argv[1],sys.argv[2],float(sys.argv[3])
W,H=1080,1920;FONT='/home/user/TIKTOK-CINEMA/moteur_3d/police/anton.ttf';S=100
BL=(255,248,232);RED=(255,186,60);KEY={'oublié','noël','huit','pleine','personne','vœu','disparaissent','paradis','sautes','glace','gangsters','non','avion','paris','redresse','comprendre','camionnette','cambrioleurs','vides','belle','soir','21 heures','cacher','maison','peinture','fer','boules','plan','neige','tourne'}
mots=[m for m in json.load(open('son/mots.json')) if m[1]<FIN]
NUM=[(['Vingt','et','une','heures'],'21 heures'),(['vingt','et','une','heures'],'21 heures')]
i=0;mm=[]
while i<len(mots):
    for seq,rep_ in NUM:
        if [w[0] for w in mots[i:i+len(seq)]]==seq:mm.append([rep_,mots[i][1],mots[i+len(seq)-1][2]]);i+=len(seq);break
    else:mm.append(mots[i]);i+=1
mots=mm
# groupes : 3 mots max, coupe sur les pauses (> 0,22 s) et apres la ponctuation forte du texte
txt=open('son/texte.txt').read()
for seq,rep_ in NUM:txt=txt.replace(' '.join(seq),rep_)
import re
fin_phrase=set()
pos=0;clean=re.sub(r'\[[^\]]*\]','',txt)
for i,m in enumerate(mots):
    j=clean.find(m[0],pos);k=j+len(m[0])
    nxt=clean[k:k+3]
    if re.match(r'\s*[.…:,!?]',nxt):fin_phrase.add(i)
    pos=k
PET={'à','la','le','les','l','d','de','du','des','un','une','d\'un','en','et','ta','ton','tes','tu','te','t\'','a','qui','ce','sa','son','sur','pour','par','que','qu\'on','dans','c\'est','il','au'}
phr=[];cur=[]
for i,m in enumerate(mots):
    cur.append(i)
    gap=mots[i+1][1]-m[2] if i+1<len(mots) else 9
    if gap>.3 or i in fin_phrase:phr.append(cur);cur=[]
if cur:phr.append(cur)
CLE=set()
for ph in phr:
    c=[i for i in ph if mots[i][0].lower().strip("'") in KEY]
    if c:CLE.add(c[-1])
G=[]
for ph in phr:
    n=len(ph);best=[0]+[1e9]*n;bk=[0]*(n+1)
    for j in range(1,n+1):
        for L in (1,2,3):
            if j-L<0:continue
            last=mots[ph[j-1]][0].lower();c=(3 if (last in PET and j<n) else 0)+(1.5 if L==1 and n>1 else 0)+(.3 if L==3 else 0)+(4 if sum(len(mots[q][0])+1 for q in ph[j-L:j])>21 and L>1 else 0)
            if (mots[ph[j-1]][0].lower() not in KEY) and j<n and mots[ph[j]][0].lower() in KEY and L>=1:c+=0
            if best[j-L]+c<best[j]:best[j]=best[j-L]+c;bk[j]=L
    j=n;oo=[]
    while j>0:L=bk[j];oo.append(ph[j-L:j]);j-=L
    G+=oo[::-1]
groups=[]
for g in G:
    a=mots[g[0]][1]-.04;b=mots[g[-1]][2]+.25
    groups.append([a,b,[mots[i][0]+('*' if i in CLE else '') for i in g]])
for k in range(len(groups)-1):groups[k][1]=min(groups[k][1],groups[k+1][0])
f1=ImageFont.truetype(FONT,S);f2=ImageFont.truetype(FONT,int(S*1.2))
def render(words,sc,yr=.585):
    fs=[f2 if w.endswith('*') else f1 for w in words];ws=[w.strip('*').upper() for w in words]
    sp=int(S*.28);wid=[d.getbbox(w)[2] for d,w in zip(fs,ws)];tw=sum(wid)+sp*(len(ws)-1)
    img=Image.new('RGBA',(W,H),(0,0,0,0));sh=Image.new('L',(W,H),0);dr=ImageDraw.Draw(img);ds=ImageDraw.Draw(sh)
    x=(W-tw)//2;yb=int(H*yr)
    for w,fo,wd in zip(ws,fs,wid):
        col=RED if fo is f2 else BL;asc=fo.getmetrics()[0];y=yb-asc
        dr.text((x,y),w,font=fo,fill=col+(255,),stroke_width=5,stroke_fill=(24,14,2,255));ds.text((x,y),w,font=fo,fill=255);x+=wd+sp
    a=np.array(img).astype(np.float32)/255;s=np.array(sh).astype(np.float32)/255
    s=np.clip(cv2.GaussianBlur(s,(0,0),16)*1.3+cv2.GaussianBlur(s,(0,0),3.5)*.9,0,1)
    if sc!=1:
        M=cv2.getRotationMatrix2D((W/2,yb-S*.45),0,sc);a=cv2.warpAffine(a,M,(W,H));s=cv2.warpAffine(s,M,(W,H))
    return a,s
def accroche():
    # 0 a 3 s, en haut au centre : TROUVE LE FILM / AVANT LA FIN + sapin
    img=Image.new('RGBA',(W,H),(0,0,0,0));sh=Image.new('L',(W,H),0);d=ImageDraw.Draw(img);q=ImageDraw.Draw(sh);f=ImageFont.truetype(FONT,128)
    e=Image.new('RGBA',(136,128),(0,0,0,0));ImageDraw.Draw(e).text((0,0),'\U0001F384',font=ImageFont.truetype('/usr/share/fonts/truetype/noto/NotoColorEmoji.ttf',109),embedded_color=True);e=e.resize((128,120))
    for l,(tx,y) in enumerate((('TROUVE LE FILM',215),('AVANT LA FIN',365))):
        w=d.textlength(tx,font=f);x=(W-w-(l*150))/2
        d.text((x,y),tx,font=f,fill=(255,255,255,255),stroke_width=7,stroke_fill=(20,12,2,255));q.text((x,y),tx,font=f,fill=255,stroke_width=12)
        if l:img.alpha_composite(e,(int(x+w+24),y+38))
    a=np.array(img).astype(np.float32)/255;s=np.clip(cv2.GaussianBlur(np.array(sh).astype(np.float32)/255,(0,0),14)*.9,0,1);return a[60:620],s[60:620]
AC=accroche()
cache={}
rd=subprocess.Popen(['ffmpeg','-v','error','-i',src,'-f','rawvideo','-pix_fmt','bgr24','-'],stdout=subprocess.PIPE)
wr=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-i',src,'-map','0:v','-map','1:a?','-c:v','libx264','-crf','16','-preset','medium','-pix_fmt','yuv420p','-c:a','copy',out],stdin=subprocess.PIPE)
n=0
while True:
    b=rd.stdout.read(W*H*3)
    if len(b)<W*H*3:break
    fr=np.frombuffer(b,np.uint8).reshape(H,W,3).astype(np.float32);t=n/30
    for k,(a0,b0,ws) in enumerate(groups):
        if a0<=t<min(b0,FIN):
            age=t-a0;sc=1 if age>=.1 else .86+.14*(age/.1);al=min(1,age/.07)
            key=(k,round(sc,3))
            if key not in cache:
                if len(cache)>6:cache.clear()
                cache[key]=render(ws,sc,.585)
            a,s=cache[key];aa=a[...,3:4]*al;ss=s[...,None]*al
            fr=fr*(1-ss*.85);rgb=a[...,2::-1][...,:3]*255
            fr=fr*(1-aa)+rgb*aa;break
    if t<3:
        a,z=AC;r=fr[60:620];r=r*(1-z[...,None]*.6);fr[60:620]=r*(1-a[...,3:4])+a[...,2::-1]*255*a[...,3:4]
    wr.stdin.write(np.clip(fr,0,255).astype(np.uint8).tobytes());n+=1
wr.stdin.close();wr.wait();print('ok',n,'images',len(groups),'groupes')
for g in groups:print(round(g[0],2),round(g[1],2),' '.join(g[2]))
