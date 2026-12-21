# Rend les images fixes de test de chaque plan (petit format) : python3 -I fixes.py W H [plan...]
import sys,os,subprocess
R=os.path.dirname(os.path.abspath(__file__));V=os.path.dirname(R);M=os.path.join(os.path.dirname(os.path.dirname(V)),'moteur_3d')
W,H=sys.argv[1],sys.argv[2];only=sys.argv[3:];out=os.path.join(V,'fixes');os.makedirs(out,exist_ok=True)
for l in open(os.path.join(V,'plans.txt')):
    if l.startswith('#') or not l.strip():continue
    n,dc,va,a,b,fr=l.split()
    if only and n not in only:continue
    if dc in('C','N'):continue
    for f in fr.split(','):
        d=os.path.join(out,n+'_'+f);os.makedirs(d,exist_ok=True)
        f=int(f);r=subprocess.run(['python3','rendu.py',W,H,str(f),str(f+1),'1',d,'#e84a0a','',dc,va],cwd=M,capture_output=True,text=True)
        if r.returncode:print(n,f,'ERREUR',r.stderr[-300:]);continue
        os.replace(os.path.join(d,f'{f:04d}.jpg'),os.path.join(out,f'{n}_{f:03d}.jpg'));os.rmdir(d)
        print(n,f,r.stderr.strip().split()[-1],flush=True)
