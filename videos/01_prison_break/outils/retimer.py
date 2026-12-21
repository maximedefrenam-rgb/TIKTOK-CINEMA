# v2 : nouvelles bornes des plans a partir de la voix resserree -> plans.txt (v2) + carte.json (ancien temps -> nouveau)
import json,numpy as np
o=json.load(open('son/phrases_v1.json'));n=json.load(open('son/phrases.json'))
A=[0.0];B=[0.0]
used=set()
for p in o:  # on n'ancre que les phrases du script d'origine (les phrases ajoutees s'etalent entre deux ancres)
    q=next((q for q in n if q['texte']==p['texte'] and q['n'] not in used),None)
    if q is None:continue
    used.add(q['n'])
    for (w,t0),(_,t1) in zip(p['mots'],q['mots']):A.append(t0);B.append(t1)
    A.append(p['fin']);B.append(q['fin'])
M=lambda t:float(np.interp(t,A,B))
L=[l.split() for l in open('plans_v1.txt') if l.strip() and not l.startswith('#')]
from scipy.io import wavfile;_r,_w=wavfile.read('son/voix_calee.wav');END=round(len(_w)/_r*30)
pr=[w for q in n for w in q['mots'] if w[0]=='Prison'][0][1]
p19=round((pr-(61.947-61.733))*30)
nb=[0]
for k,l in enumerate(L[:-1]):
    b=int(l[4])
    nb.append(p19-16 if l[0]=='p17_derriere' else p19 if l[0]=='p18_noir' else p19+68 if l[0]=='p19_titre' else round(M(b/30)*30))
nb.append(END)
out=['# nom decor variante image_debut image_fin(global, 30 i/s) | images fixes (locales)  -- v2 resserree']
carte=[]
for k,l in enumerate(L):
    a0,b0,a1,b1=int(l[3]),int(l[4]),nb[k],nb[k+1]
    out.append(f"{l[0]:<15}{l[1]:>3} {l[2]:>5} {a1:5d} {b1:5d}  {l[5] if len(l)>5 else 0}")
    carte.append(dict(n=l[0],a0=a0/30,b0=b0/30,a1=a1/30,b1=b1/30))
    print(f"{l[0]:<15} {(b0-a0)/30:5.2f}s -> {(b1-a1)/30:5.2f}s  x{(b0-a0)/max(1,b1-a1):.2f}")
open('plans.txt','w').write('\n'.join(out)+'\n');json.dump(carte,open('son/carte.json','w'),indent=1)
