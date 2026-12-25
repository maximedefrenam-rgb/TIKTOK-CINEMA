# Pose accroche + sous-titres sur une image fixe : essai_st.py image temps sortie
import sys,subprocess
ENT,TPS,SOR=sys.argv[1:4]
import re
s=open('outils/soustitres.py').read();s=s[:s.index("rd=subprocess")].replace("src,out,FIN=sys.argv[1],sys.argv[2],float(sys.argv[3])","FIN=59.9")
exec(s)
fr=cv2.resize(cv2.imread(ENT),(W,H),interpolation=cv2.INTER_LANCZOS4).astype(np.float32);t=float(TPS);o=SOR
for a0,b0,ws in groups:
    if a0<=t<b0:a,z=render(ws,1);z=z[...,None];fr=fr*(1-z*.85);fr=fr*(1-a[...,3:4])+a[...,2::-1]*255*a[...,3:4]
if t<3:a,z=AC;r=fr[60:620]*(1-z[...,None]*.6);fr[60:620]=r*(1-a[...,3:4])+a[...,2::-1]*255*a[...,3:4]
cv2.imwrite(o,fr)
if o.endswith('st01.jpg'):print(' | '.join(' '.join(g[2]) for g in groups))
