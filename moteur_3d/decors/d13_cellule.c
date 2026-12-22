// DECOR 13 : cellule "riche" (regle des 3 couches). Ta cellule, le couloir, la cellule d'en face.
// Ta cellule : x -1.35..1.35, z -0.16..3.05, fenetre a barreaux au fond (z 3.1), porte a barreaux coulissante (z -0.16).
// Couloir : z -2.6..-0.2. Cellule d'en face : z -5.8..-2.6 (barreaux fixes en z -2.6, un detenu y tient un barreau).
// Fond : lit superpose defait, lavabo + miroir, WC, tuyaux, traits graves (jours comptes), mirador derriere la fenetre.
// VAR 2 : la porte se ferme, vu depuis la cellule d'en face (premier plan flou : barreaux + main du detenu).
// VAR 1 : une silhouette arrive derriere toi, vu depuis l'interieur (premier plan flou : tuyau + chemise pendue).
static float bumpy(v3 p){return .022f*sinf(p.x*17+p.z*5)*sinf(p.z*13-p.x*4)+.012f*sinf(p.z*29+p.x*23);}
static float map_cellule(v3 p,int*mm){float d=1e9f;
 U(p.y,1);
 {// volumes d'air -> murs
  float a=box(p,V(0,1.375f,1.28f),V(1.35f,1.375f,1.77f),0);
  a=mn(a,box(p,V(0,1.7f,-1.4f),V(7,1.7f,1.2f),0));
  a=mn(a,box(p,V(0,1.375f,-4.2f),V(1.35f,1.375f,1.9f),0));
  a=mn(a,box(p,V(0,2.12f,3.2f),V(.42f,.3f,.3f),0));
  a=mn(a,mx(3.3f-p.z,-p.y-1));
  U(-a,2);}
 // porte de ta cellule (coulissante)
 {float x=p.x-gateX,z=p.z+.16f;float rx=rep(x,.155f);float b=sqrtf(rx*rx+z*z)-.0165f;b=mx(b,fabsf(x)-1.22f);
  U(mx(b,p.y-2.5f),4);U(box(V(x,p.y,z),V(0,1.12f,0),V(1.24f,.035f,.022f),.005f),4);U(box(V(x,p.y,z),V(0,2.35f,0),V(1.24f,.035f,.022f),.005f),4);
  U(box(V(x,p.y,z),V(0,.12f,0),V(1.24f,.035f,.022f),.005f),4);U(box(V(x,p.y,z),V(-1.05f,1.12f,-.03f),V(.1f,.13f,.05f),.01f),4);}
 // barreaux de la cellule d'en face + main du detenu agrippee
 if(p.z<-2.2f&&p.z>-3.4f){float z=p.z+2.6f,rx=rep(p.x,.155f);float b=sqrtf(rx*rx+z*z)-.0165f;b=mx(b,fabsf(p.x)-1.3f);U(mx(b,p.y-2.6f),4);
  U(box(p,V(0,1.12f,-2.6f),V(1.3f,.035f,.022f),.005f),4);U(box(p,V(0,2.35f,-2.6f),V(1.3f,.035f,.022f),.005f),4);
  v3 h=V(.31f,1.08f,-2.64f);U(smin(ell(p,h,V(.05f,.07f,.055f)),cap(p,add(h,V(.02f,-.02f,-.04f)),V(.5f,.82f,-3.3f),.045f,.06f),.03f),3);
  U(ell(p,V(.255f,1.13f,-2.62f),V(.03f,.05f,.04f)),3);}
 // fenetre : barreaux
 {float b=sqrtf(rep(p.x-.1f,.2f)*rep(p.x-.1f,.2f)+(p.z-3.1f)*(p.z-3.1f))-.018f;U(mx(b,mx(fabsf(p.y-2.12f)-.31f,fabsf(p.x)-.45f)),2);}
 // mirador dehors (silhouette contre le ciel)
 if(p.z>8){v3 q=sub(p,V(-2.9f,0,16));float l=mn(mn(cap(q,V(-.7f,0,-.7f),V(-.5f,5.2f,-.5f),.06f,.06f),cap(q,V(.7f,0,-.7f),V(.5f,5.2f,-.5f),.06f,.06f)),mn(cap(q,V(-.7f,0,.7f),V(-.5f,5.2f,.5f),.06f,.06f),cap(q,V(.7f,0,.7f),V(.5f,5.2f,.5f),.06f,.06f)));
  l=mn(l,box(q,V(0,5.8f,0),V(.9f,.6f,.9f),.02f));l=mn(l,box(q,V(0,6.55f,0),V(1.2f,.08f,1.2f),.02f));l=mn(l,box(q,V(0,5.25f,0),V(1.1f,.05f,1.1f),.01f));U(l,3);
  U(mx(fabsf(p.z-20)-.3f,p.y-3.2f),2);}
 // lit superpose : cadres, matelas, couverture defaite, oreiller
 U(box(p,V(-1.02f,.5f,2.0f),V(.33f,.04f,.95f),.02f),4);U(box(p,V(-1.02f,1.45f,2.0f),V(.33f,.04f,.95f),.02f),4);
 U(cap(p,V(-.7f,0,1.08f),V(-.7f,1.75f,1.08f),.022f,.022f),4);U(cap(p,V(-.7f,0,2.92f),V(-.7f,1.75f,2.92f),.022f,.022f),4);
 U(box(p,V(-1.02f,.6f,2.0f),V(.31f,.06f,.92f),.04f),12);U(box(p,V(-1.02f,1.55f,2.0f),V(.31f,.06f,.92f),.04f),12);
 {float c=box(p,V(-.98f,.69f,2.25f),V(.33f,.03f,.62f),.03f)+bumpy(p);c=mn(c,box(p,V(-.665f,.5f,2.35f),V(.018f,.2f,.42f),.015f)+bumpy(p)*.6f);
  c=mn(c,cap(p,V(-1.2f,.72f,1.7f),V(-.75f,.74f,1.95f),.07f,.06f)+bumpy(p));U(c,12);}
 U(ell(p,V(-1.06f,.72f,1.25f),V(.2f,.06f,.12f)),12);U(box(p,V(-1.0f,1.64f,2.2f),V(.3f,.025f,.6f),.03f)+bumpy(p)*.7f,12);
 // lavabo + miroir + WC
 {float s=box(p,V(1.16f,.82f,2.35f),V(.19f,.07f,.22f),.04f);s=mx(s,-box(p,V(1.14f,.88f,2.35f),V(.14f,.06f,.17f),.03f));U(s,4);
  U(cap(p,V(1.24f,0,2.35f),V(1.24f,.76f,2.35f),.07f,.06f),4);U(cap(p,V(1.33f,.97f,2.35f),V(1.21f,.97f,2.35f),.013f,.013f),4);
  U(box(p,V(1.34f,1.5f,2.35f),V(.012f,.22f,.17f),.006f),4);
  U(cap(p,V(1.1f,0,1.45f),V(1.1f,.38f,1.45f),.17f,.15f),4);U(box(p,V(1.3f,.55f,1.45f),V(.06f,.18f,.16f),.03f),4);}
 // tuyaux
 U(cap(p,V(1.27f,2.5f,-.1f),V(1.27f,2.5f,3.05f),.035f,.035f),4);U(cap(p,V(1.2f,2.62f,-.1f),V(1.2f,2.62f,3.05f),.024f,.024f),4);
 U(cap(p,V(1.29f,2.5f,2.6f),V(1.29f,.98f,2.6f),.02f,.02f),4);U(cap(p,V(-1.35f,2.64f,2.85f),V(1.35f,2.64f,2.85f),.04f,.04f),4);
 U(cap(p,V(.82f,0,.42f),V(.82f,2.62f,.42f),.03f,.03f),4);U(cap(p,V(.6f,0,.84f),V(.6f,2.62f,.84f),.028f,.028f),3);U(cap(p,V(.6f,2.62f,.84f),V(1.3f,2.62f,.84f),.028f,.028f),3);
 {float t=box(p,V(.6f,1.55f,.84f),V(.045f,.32f,.13f),.03f)+bumpy(p)*.5f;U(t,3);}U(cap(p,V(.82f,2.62f,.42f),V(1.2f,2.62f,.42f),.03f,.03f),4);
  // ampoule grillagee au-dessus de la porte
 U(cap(p,V(0,2.75f,.3f),V(0,2.66f,.3f),.012f,.012f),4);
 // toi et la silhouette
 U(person(p),3);if(VAR==1)U(fig(p,&F2),3);
 return d;}
static float alb_cellule(v3 p,v3 n,int m,float al){
 if(m==2&&n.y<-.6f)al*=.3f;   // plafond sombre (l'ampoule est juste dessous)
 if(m==2&&n.z<-.6f&&p.z>3.0f&&p.z<3.1f){float u=p.x-.52f,v=p.y-1.02f;if(u>0&&u<.66f&&v>0&&v<.78f){float r=floorf(v/.2f),vv=v-r*.2f,g=floorf(u/.13f),uu=u-g*.13f;
   int ng=(int)(4-r*.5f+hash(r*3+1)*1.5f);if(g<ng&&vv<.13f){float k=1e9f;for(int i=0;i<4;i++)k=mn(k,fabsf(uu-.012f-.022f*i));if(uu>.09f)k=1e9f;
    float dg=fabsf((uu-.0f)*.8f-(vv-.01f)*.6f);if(uu<.1f)k=mn(k,dg);if(k<.0045f)al*=2.6f;}}}
 return al;}
static void setup_cellule(float T){shake(T);NEARZ=0;
 if(VAR==2){// la porte se ferme : vu depuis la cellule d'en face
  F.pos=V(.0f,0,1.15f);F.cy=-1;F.sy=0;F.bow=.035f*(1-ss(.75f,1.2f,T));float Ts=T-.95f;float c=cl(Ts/.42f,0,1);gateX=2.6f*(1-c*c*c);if(Ts>.42f)gateX=.02f*expf(-(Ts-.42f)*9)*sinf((Ts-.42f)*60);
  float k=hit(Ts,.42f,8);float m=eo(T/1.9f);
  cam(V(.12f-.22f*m+HX+k*.05f*sinf(T*85),1.22f+HY+k*.04f*cosf(T*70),mix(-3.35f,-3.05f,m)),V(.02f,1.32f,1.2f),.02f+.03f*k*sinf(T*50),1.75f);
  NEARZ=1.15f;}
 else{// VAR 1 : quelqu'un arrive derriere toi (comme setup_sc2b)
  gateX=0;F.pos=V(.02f,0,2.0f);F.cy=1;F.sy=0;F.bow=-.015f;
  F2.k=1.07f;float m=ss(.45f,2.4f,T);F2.pos=mix3(V(-.6f,0,.75f),V(-.3f,0,1.5f),m);F2.wa=.3f*(T>.3f)*(1-ss(2.0f,2.5f,T));F2.wp=m*9.5f;
  float tu=ss(2.0f,2.7f,T);v3 dr=nrm(mix3(V(.7f,0,.71f),V(.4f,0,.92f),tu));F2.sy=-dr.x;F2.cy=dr.z;F2.bow=.03f*tu;
  arms(0,V(-.25f,1.13f,-.02f),V(-.26f,.88f,.06f));
  {Fig s=F;F=F2;arms(0,V(-.27f,1.13f,-.02f),V(-.29f,.88f,.06f));arms(1,V(.27f,1.13f,-.02f),V(.29f,.88f,.06f));
   float h=ss(2.45f,2.85f,T);v3 tg=figL(&F,figW(&s,V(-.17f,1.44f,-.02f)));F.e[1]=mix3(F.e[1],mix3(V(.25f,1.2f,.12f),add(mul(tg,.5f),V(.18f,.0f,0)),.5f),h);F.w[1]=mix3(F.w[1],add(tg,V(.02f,.05f,-.04f)),h);
   F2=F;F=s;}
  float u=eo(T/4.5f);
  cam(V(.58f+HX*.5f-.12f*u,1.05f+HY*.5f+.1f*u,mix(-.12f,.25f,u)),V(-.1f,1.6f,3.0f),.02f*sinf(T*.7f),1.18f);
  NEARZ=.8f;}
 float lo=VAR==1?1-.75f*ss(3.9f,4.5f,T):1;
 LI(V(.6f,5.5f,12),V(0,1.2f,1.4f),.985f,.955f,1100*lo,330*lo,1);                 // soleil par la fenetre (barreaux au sol)
 LI(V(0,2.25f,.3f),V(0,0,1.6f),-2,-3,(VAR==1?13:8)*lo,.3f*lo,1);LI(V(-.9f,2.3f,2.6f),V(.3f,0,1.0f),.2f,-.3f,(VAR==1?4.5f:2.5f)*lo,0,0);                         // ampoule de la cellule
 LI(V(-2.6f,2.95f,-1.4f),V(-2.6f,0,-1.4f),-2,-3,9*lo,.25f*lo,1);LI(V(2.8f,2.95f,-1.4f),V(2.8f,0,-1.4f),-2,-3,9*lo,.25f*lo,1); // neons du couloir
 fogD=.05f;amb=.15f*lo;bgG=1.15f*lo;TM=24;}
static void fx_cellule(float*im,float*dp){float lo=VAR==1?1-.75f*ss(3.9f,4.5f,T):1;
 splat(im,dp,V(0,2.6f,.3f),.03f,.9f*lo,1);splat(im,dp,V(0,2.6f,.3f),.12f,.08f*lo,1);
 for(int s=0;s<2;s++){v3 c=V(s?2.8f:-2.6f,3.0f,-1.4f);for(int k=-4;k<=4;k++)splat(im,dp,add(c,V(k*.08f,0,0)),.02f,.5f*lo,1);}
 dust(im,dp,V(0,1.8f,1.5f),1.4f,240,.4f*lo);}
