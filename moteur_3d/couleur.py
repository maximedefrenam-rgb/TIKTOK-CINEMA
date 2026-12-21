# Une seule couleur par film : noir -> couleur -> presque blanc
import numpy as np
def table(hexa,n=4096):
    c=np.array([int(hexa.lstrip('#')[i:i+2],16) for i in(0,2,4)],float);w=np.array([255,250,240.])
    m=lambda k:c+(w-c)*k
    st=[(0,np.array([5,5,8.])),(.10,c*.09+3),(.28,c*.40),(.52,c),(.72,m(.36)),(.88,m(.70)),(1,m(.94))]
    x=np.linspace(0,1,n);return np.stack([np.interp(x,[s[0] for s in st],[s[1][k] for s in st]) for k in(2,1,0)],1).astype(np.float32)
