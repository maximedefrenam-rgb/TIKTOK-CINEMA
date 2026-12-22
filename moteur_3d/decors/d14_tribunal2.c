// DECOR 14 : tribunal "riche" (regle des 3 couches). Vu d'en bas, depuis les bancs du public.
// Fond : estrade et bureau du juge (taille normale, marteau normal), horloge, drapeau, deux hautes fenetres, lampes suspendues.
// Milieu : toi (accuse, mains dans le dos) devant ta table, un policier a casquette a cote.
// Devant : dossier du banc du public + epaule d'un spectateur, tout pres de la camera (flous).
// Le marteau tombe a H14 secondes ; ensuite la camera fonce vers l'accuse.
static float H14=2.38f;static Fig PUB[6],COP,COP2;static v3 MW14,MD14,GA14,BLK14;static float CLK;
static float flagw(v3 p){float u=cl((2.25f-p.x)/.8f,0,1);return .09f*u*sinf(p.x*6-T*2.6f)+.03f*u*sinf(p.y*7+p.x*3-T*1.7f);}
static float kepi(v3 p,const Fig*G){v3 h=figW(G,V(0,1.7f,G->bow)),f=V(-G->sy,0,G->cy);float k=G->k>0?G->k:1;
 float c=cap(p,add(h,V(0,.055f*k,0)),add(h,V(0,.125f*k,0)),.088f*k,.094f*k);c=mn(c,ell(p,add(add(h,V(0,.05f*k,0)),mul(f,.06f*k)),V(.1f*k,.012f*k,.1f*k)));return c;}
// casquette de policier : bandeau, dessus plat plus large, visiere
static float capFlic(v3 p,const Fig*G){v3 h=figW(G,V(0,1.7f,G->bow)),f=V(-G->sy,0,G->cy);float k=G->k>0?G->k:1;
 float c=cap(p,add(h,V(0,.04f*k,0)),add(h,V(0,.1f*k,0)),.092f*k,.1f*k);c=smin(c,ell(p,add(add(h,V(0,.125f*k,0)),mul(f,-.01f*k)),V(.14f*k,.03f*k,.145f*k)),.015f);
 c=mn(c,ell(p,add(add(h,V(0,.05f*k,0)),mul(f,.1f*k)),V(.085f*k,.012f*k,.065f*k)));return c;}
static float map_tribunal2(v3 p,int*mm){float d=1e9f;U(p.y,1);
 // salle (mur du fond en z 5.6, deux hautes fenetres)
 {float a=box(p,V(0,3.6f,-.2f),V(6,3.6f,5.8f),0);
  float ox=fabsf(fabsf(p.x)-3.0f),oy=p.y;float o=oy>5.4f?sqrtf(ox*ox+(oy-5.4f)*(oy-5.4f))-.7f:mx(ox-.7f,2.4f-oy);a=mn(a,mx(o,fabsf(p.z-5.7f)-.4f));
  a=mn(a,box(p,V(-3.7f,6.55f,5.7f),V(.45f,.45f,.25f),0));
  U(-a,p.y<2.3f?11:2);
  U(mx(mx(fabsf(p.z-5.68f)-.04f,mn(fabsf(rep(p.x,.3f))-.022f,fabsf(rep(p.y,.55f))-.022f)),o),4);
  {float px=fabsf(fabsf(p.x)-1.6f)-.16f;U(mx(mx(px,fabsf(p.z-5.55f)-.1f),p.y-6.8f),11);}}
 // estrade, bureau du juge, bloc du marteau, lampe de bureau, sceau
 U(box(p,V(0,.5f,4.6f),V(2.7f,.5f,1.0f),.02f),11);
 {float b=box(p,V(0,1.0f,3.6f),V(2.45f,1.0f,.08f),.01f);float g=fabsf(rep(p.x,.6f))-.012f;b=mx(b,-mx(mx(g,fabsf(p.y-1.0f)-.8f),3.52f-p.z));U(b,11);}
 U(box(p,V(0,2.02f,3.8f),V(2.55f,.035f,.33f),.01f),11);U(cap(p,V(BLK14.x,2.055f,BLK14.z),V(BLK14.x,BLK14.y,BLK14.z),.07f,.07f),11);
 U(cap(p,V(1.4f,2.05f,3.9f),V(1.4f,2.28f,3.9f),.012f,.012f),4);U(ell(p,V(1.34f,2.32f,3.87f),V(.14f,.05f,.07f)),4);
 // horloge
 {v3 q=sub(p,V(0,4.35f,5.55f));float r=sqrtf(q.x*q.x+q.y*q.y);U(mx(fabsf(r-.3f)-.03f,fabsf(q.z)-.06f),4);U(mx(r-.28f,fabsf(q.z)-.02f),13);
  for(int i=0;i<3;i++){float a=i==0?CLK*.0167f:i==1?CLK:CLK*60,L=i==0?.14f:i==1?.22f:.25f,w=i==2?.005f:.012f;a=-a*6.2832f;v3 e=V(sinf(a)*L,cosf(a)*L,-.04f);U(cap(q,V(0,0,-.04f),e,w,w),3);}}
 // drapeau
 U(cap(p,V(2.25f,1.0f,4.6f),V(2.25f,4.1f,4.6f),.025f,.025f),4);U(ell(p,V(2.25f,4.15f,4.6f),V(.05f,.06f,.05f)),4);
 if(p.x>1.3f&&p.x<2.35f&&p.y>2.9f){float f=mx(fabsf(p.z-4.6f-flagw(p))-.012f,mx(fabsf(p.x-1.83f)-.42f,fabsf(p.y-3.6f)-.45f));U(f*.7f,12);}
 // table de l'accuse + bancs du public (dossier tout pres de la camera)
 U(box(p,V(-.3f,.74f,3.0f),V(.85f,.03f,.3f),.01f),11);U(cap(p,V(-1.05f,0,2.8f),V(-1.05f,.72f,2.8f),.03f,.03f),11);U(cap(p,V(.45f,0,2.8f),V(.45f,.72f,2.8f),.03f,.03f),11);
 for(int r=0;r<2;r++){float z=.3f-1.2f*r;for(int s=-1;s<=1;s+=2){float cx=s*2.85f;
  U(box(p,V(cx,.45f,z),V(1.95f,.03f,.22f),.01f),11);U(box(p,V(cx,.72f,z-.24f),V(1.95f,.27f,.025f),.01f),11);U(box(p,V(cx,.25f,z),V(1.95f,.22f,.03f),.01f),11);}}
 // personnages
 U(figX(p,&F,2),3);U(figX(p,&COP,1),3);U(capFlic(p,&COP),3);U(figX(p,&COP2,1),3);U(capFlic(p,&COP2),3);
 {v3 l=figL(&F,p);float r=sqrtf(l.x*l.x+l.z*l.z),y=l.y-1.48f;float c=sqrtf((r-.078f)*(r-.078f)+y*y*3)-.02f;
  c=mn(c,box(V(fabsf(l.x),l.y,l.z),V(.03f,1.37f,.115f),V(.022f,.075f,.008f),.004f));if(c<.3f)U(c,13);}U(figX(p,&F2,0),3);
 for(int i=0;i<6;i++)U(figX(p,&PUB[i],3),3);
 U(cap(p,sub(MW14,mul(MD14,.03f)),add(MW14,mul(MD14,.3f)),.012f,.013f),11);{v3 c=add(MW14,mul(MD14,.31f));U(cap(p,sub(c,mul(GA14,.065f)),add(c,mul(GA14,.065f)),.034f,.034f),11);U(cap(p,sub(c,mul(GA14,.03f)),add(c,mul(GA14,.03f)),.037f,.037f),11);}
 return d;}
static float alb_tribunal2(v3 p,v3 n,int m,float al){
 if(m==12&&p.x>1.3f){float s=fmodf((4.05f-p.y)/.077f+20,2);if(p.x>1.85f&&p.y>3.62f)al=.12f+.06f*(fmodf(floorf(p.x*30)+floorf(p.y*30),2));else al=s<1?.55f:.14f;}
 if(m==11){float g=.82f+.18f*sinf(p.x*31+sinf(p.z*7)*3)*sinf(p.y*3+p.z*11);al=.20f*g;if(fabsf(n.y)<.5f&&p.y<2.3f&&p.y>2.2f)al=.3f;}
 if(m==13)al=p.y<3.0f?.75f:.42f;
 if(m==2)al*=.4f;
 if(m==11&&len(sub(p,MW14))<.42f)al=.06f;
 return al;}
static void setup_tribunal2(float T){shake(T);float H0=H14;CLK=(41+floorf(T))/60.f;
 // juge (taille normale) derriere son bureau, sur l'estrade
 F.k=1.0f;F.pos=V(0,1.0f,4.15f);F.cy=-1;F.sy=0;F.bow=.04f;
 arms(0,V(-.3f,.95f,.22f),V(-.2f,1.05f,.42f));
 float up=ss(1.45f,2.05f,T),dn=cl((T-(H0-.1f))/.1f,0,1);dn=dn*dn*dn;
 v3 e=mix3(V(.32f,1.0f,.16f),V(.34f,1.1f,.14f),up),w=mix3(V(.25f,1.2f,.3f),V(.27f,1.34f,.27f),up);
 e=mix3(e,V(.32f,1.0f,.16f),dn);w=mix3(w,V(.25f,1.2f,.3f),dn);if(T>H0){float b=hit(T,H0,9)*.025f;w.y+=b;}arms(1,e,w);
 MW14=figW(&F,F.w[1]);{v3 Dh=nrm(V(-.8f,-.13f,-.36f)),Du=nrm(V(-.45f,.8f,-.3f));float g=up*(1-dn);if(T>H0)g=hit(T,H0,9)*.12f;MD14=nrm(mix3(Dh,Du,g));
  v3 sd=nrm(crs(MD14,V(0,1,0)));GA14=nrm(crs(sd,MD14));if(GA14.y<0)GA14=mul(GA14,-1);
  v3 H=figW(&F,V(.25f,1.2f,.3f)),C=add(H,mul(Dh,.31f));BLK14=V(C.x,C.y-.065f-.034f,C.z);}
 float k=hit(T,H0,7);
 // toi : accuse, de dos, mains dans le dos
 {Fig s=F;memset(&F,0,sizeof F);F.cy=1;F.pos=V(-.3f,0,2.4f);F.bow=.03f*ss(H0,H0+.4f,T);arms(0,V(-.2f,1.05f,-.12f),V(-.06f,.92f,-.2f));arms(1,V(.2f,1.05f,-.12f),V(.06f,.92f,-.2f));F2=F;F=s;}
 // policier a cote, tourne la tete vers toi apres le coup
 memset(&COP,0,sizeof COP);{float a=-.25f-.5f*ss(H0+.2f,H0+1.2f,T);COP.pos=V(-1.05f,0,2.6f);COP.cy=cosf(a);COP.sy=sinf(a);COP.k=1.04f;
  COP.e[0]=V(-.25f,1.12f,.0f);COP.w[0]=V(-.22f,.9f,.12f);COP.e[1]=V(.26f,1.12f,.05f);COP.w[1]=V(.16f,.98f,.2f);}
 memset(&COP2,0,sizeof COP2);{float w=ss(H0+.1f,H0+1.0f,T);COP2.pos=V(mix(.6f,-.5f,w),.02f*fabsf(sinf(w*9.4f)),2.08f);}COP2.cy=cosf(.3f);COP2.sy=sinf(.3f);COP2.k=.97f;
  COP2.e[0]=V(-.25f,1.12f,.0f);COP2.w[0]=V(-.2f,.88f,.1f);COP2.e[1]=V(.25f,1.12f,.0f);COP2.w[1]=V(.2f,.88f,.1f);
 // public assis (premier rang), tetes qui bougent
 {float px[6]={-4.1f,-2.95f,-1.72f,1.55f,2.75f,3.95f};for(int i=0;i<6;i++){Fig*G=&PUB[i];memset(G,0,sizeof *G);
  float a=(px[i]<0?-.25f:.25f)+.12f*sinf(T*.9f+i*1.7f)+(i==2?.3f*ss(H0,H0+.6f,T):0);G->pos=V(px[i],-.42f,.35f+.05f*hash(i+3));G->cy=cosf(a);G->sy=sinf(a);G->bow=.02f*sinf(T*1.3f+i);
  G->e[0]=V(-.23f,1.08f,.12f);G->w[0]=V(-.1f,.98f,.3f);G->e[1]=V(.23f,1.08f,.12f);G->w[1]=V(.1f,.98f,.3f);G->k=.97f+.06f*hash(i+9);}}
 // camera : basse dans le public, regarde le juge d'en bas ; apres le marteau, fonce vers l'accuse puis continue de tourner
 float r=eo((T-H0-.05f)/1.0f)*(T>H0+.05f),m2=ss(H0+1.0f,5.9f,T);
 v3 o=mix3(V(-1.3f,1.0f,-.5f),V(-1.1f,1.08f,-.15f),ss(0,H0,T));o=mix3(o,V(-1.25f,1.5f,1.35f),r);o=add(o,V(.28f*m2,.05f*m2,.14f*m2));
 v3 ta=mix3(V(-.1f,2.25f,4.1f),V(.0f,2.35f,4.1f),ss(0,H0,T));ta=mix3(ta,V(.1f,2.35f,4.1f),r);
 cam(V(o.x+HX+k*.07f*sinf(T*90),o.y+HY+k*.06f*cosf(T*77),o.z),ta,-.04f+.03f*m2+k*.03f*sinf(T*55),mix(1.8f,2.0f,r)+.1f*ss(0,H0,T));
 NEARZ=mix(.6f,.45f,r);
 LI(V(-3.7f,6.55f,5.45f),V(.12f,2.3f,4.15f),.994f,.986f,900,600,1);LI(V(0,.3f,4.0f),V(0,2,4.0f),-2,-3,.6f,0,0);   // fenetre : seule lumiere principale
 LI(V(2.2f,4.4f,2.0f),V(2.2f,0,2.0f),-2,-3,1.0f,0,0);               // lampes suspendues
 LI(V(1.34f,2.26f,3.85f),V(1.0f,2.02f,3.75f),.3f,-.2f,.5f,0,0);                                                                 // lampe de bureau
 LI(add(BLK14,V(0,.15f,-.1f)),V(BLK14.x,BLK14.y+1,BLK14.z),-2,-3,2.0f*hit(T,H0,14),.5f*hit(T,H0,14),0);
 fogD=.04f;amb=.62f;bgG=1.25f;TM=30;}
static void fx_tribunal2(float*im,float*dp){
 for(int s=-1;s<=1;s+=2){v3 c=V(s*2.2f,4.32f,2.0f);splat(im,dp,c,.07f,.6f,1);}
 splat(im,dp,V(1.34f,2.28f,3.83f),.05f,.8f,1);
 dust(im,dp,V(0,2.6f,2.6f),2.0f,300,.35f);}
