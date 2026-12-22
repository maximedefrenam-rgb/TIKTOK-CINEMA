// Variantes des decors de l'exemple, pour la video 01 Prison Break (mode plan : ./moteur W H a b s DECOR VARIANTE)
static void fx_cellule(float*,float*),fx_tribunal2(float*,float*),fx_m(float*,float*);
static void fx_parloir(float*im,float*dp,int f);
static v3 figL(const Fig*G,v3 w){float k=G->k>0?G->k:1;v3 p=mul(sub(w,G->pos),1/k);return V(p.x*G->cy+p.z*G->sy,p.y,-p.x*G->sy+p.z*G->cy);}
static float HX,HY;
static void shake(float t){HX=.012f*sinf(t*7.3f)+.008f*sinf(t*13.1f);HY=.010f*sinf(t*8.9f+1)+.007f*sinf(t*15.7f);}
static void dust(float*im,float*dp,v3 c,float s,int n,float I){float t=T;for(int i=0;i<n;i++){
 v3 p=V(c.x+s*(hash(i*7+1)*4-2+.15f*sinf(t*.8f+i)),c.y+s*(fmodf(hash(i*7+2)*3+t*.09f*(hash(i+99)-.3f)+3,3)-1.5f),c.z+s*(hash(i*7+3)*4-2+.1f*cosf(t*.7f+i*2)));
 splat(im,dp,p,.0035f*s*(1+2*hash(i+5)),I*hash(i*3+8)*(.6f+.4f*sinf(t*3+i)),1);}}
// --- hall, VAR1 : il lache l'arme, les billets retombent (plan 4)
static float REL=1.3f;
static void setup_sc0b(float T){shake(T);float a=.35f;F.cy=cosf(a);F.sy=sinf(a);
 float g=ss(REL+.15f,REL+1.2f,T),g2=ss(3.0f,3.55f,T);
 arms(1,mix3(mix3(V(.30f,1.12f,.06f),V(.32f,1.12f,.05f),g),V(.36f,1.22f,.05f),g2),mix3(mix3(V(.44f,.93f,.24f),V(.46f,.95f,.12f),g),V(.62f,1.15f,.10f),g2));
 arms(0,mix3(mix3(V(-.25f,1.13f,-.02f),V(-.3f,1.12f,.05f),g),V(-.36f,1.22f,.05f),g2),mix3(mix3(V(-.26f,.88f,.06f),V(-.46f,.95f,.12f),g),V(-.62f,1.15f,.10f),g2));
 F.gun=T<REL;F.bow=-.02f*g2;
 v3 h=nrm(sub(V(.44f,.93f,.24f),V(.30f,1.12f,.06f)));v3 g0=figW(&F,add(add(V(.44f,.93f,.24f),mul(h,.09f)),V(-.015f,.11f,0)));
 if(T>=REL){GON=1;float tf=T-REL,y0=g0.y-.02f,tl=sqrtf(y0/4.9f);GPOS=V(g0.x+.25f*mn(tf,tl),0,g0.z+.12f*mn(tf,tl));
  if(tf<tl){GPOS.y=g0.y-4.9f*tf*tf;GROT=1.9f*tf/tl;}else{float b=tf-tl;GPOS.y=.02f+.05f*fabsf(sinf(b*14))*expf(-b*9);GROT=1.5708f+.33f*expf(-b*7)*cosf(b*20);}}
 v3 o=mix3(V(-1.75f,.16f,-2.35f),V(-1.0f,.21f,-1.7f),eo(T/3.7f));o.x+=HX;o.y+=HY*.5f;
 cam(o,V(.2f+HX,mix(.62f,.95f,ss(.5f,3.6f,T)),.25f),-.06f+.03f*sinf(T*.9f),1.45f);
 LI(V(-1.4f,5.4f,19),V(0,1.5f,-1),.97f,.90f,430,540,1);amb=.05f;fogD=.075f;bgG=1.5f;}
static void notes(float*im,float*dp){for(int i=0;i<150;i++){float h1=hash(i+11),r=hash(i*3+5)*2.4f+.5f,an=hash(i*3+6)*6.28f;
 v3 p=V(.1f+cosf(an)*r,0,.25f+sinf(an)*r*.8f);if(p.z<-1.1f)p.z=-1.1f+hash(i+40)*.5f;float y=1.2f+4.2f*h1-.55f*T,sc=.078f;
 v3 A,B;if(y<=.012f){y=.012f;float q=i*2.1f;A=V(cosf(q)*sc,0,sinf(q)*sc);B=V(-sinf(q)*sc*.42f,0,cosf(q)*sc*.42f);}
 else{float q=i*1.7f+T*(1.5f+2*hash(i+3)),w=i*2.3f+T*2.2f;p.x+=.2f*sinf(w);A=V(cosf(q)*sc,sinf(w)*.03f,sinf(q)*sc);B=V(-sinf(q)*sc*.42f,cosf(w)*.03f,cosf(q)*sc*.42f);}
 p.y=y;v3 n=nrm(crs(A,B));quad(im,dp,p,A,B,.03f+.5f*powf(fabsf(dot(n,nrm(V(-.05f,.3f,1)))),2));}}
// --- route, VAR1 : il marche vers les phares et leve les mains (plan 5)
static void setup_sc1b(float T){shake(T);float z=mix(-2.9f,-.1f,ss(-.7f,3.5f,T));F.pos=V(0,0,z);F.wp=(z+2.9f)*6.8f;F.wa=.32f*(1-ss(3.0f,3.5f,T));
 float g=ss(3.0f,3.75f,T),sw=.05f*sinf(F.wp)*(1-g);
 arms(0,mix3(V(-.26f,1.13f,-.02f+sw),V(-.40f,1.52f,.02f),g),mix3(V(-.27f,.88f,.06f+2*sw),V(-.33f,1.80f,.0f),g));arms(1,mix3(V(.26f,1.13f,-.02f-sw),V(.40f,1.50f,.02f),g),mix3(V(.27f,.88f,.06f-2*sw),V(.34f,1.78f,.0f),g));
 cam(V(.38f+HX,.48f+HY+.1f*ss(3,4.9f,T),z-2.5f-.5f*ss(3.3f,5,T)),V(.05f,1.05f+.15f*g,z+3),.025f*sinf(T*1.7f),1.45f);
 float on=1+.7f*ss(3.7f,5.0f,T);LI(V(-1.15f,.72f,4.0f),V(0,1.1f,-1),.86f,.6f,20*on,8.5f*on,1);LI(V(1.15f,.72f,4.0f),V(0,1.1f,-1),.86f,.6f,20*on,8.5f*on,1);
 float b=sinf(T*17);cop[0]=ss(-.1f,.4f,b)+.05f;cop[1]=ss(-.1f,.4f,-b)+.05f;
 LI(V(-1.75f,1.75f,7.6f),V(0,1,-3),-2,-3,20*cop[0],3.2f*cop[0],0);LI(V(1.75f,1.75f,7.6f),V(0,1,-3),-2,-3,20*cop[1],3.2f*cop[1],0);
 fogD=.12f;amb=.03f;bgG=.05f;}
// --- cellule, VAR1 : une silhouette sort du noir juste derriere toi (plan 17)
static void setup_sc2b(float T){shake(T);gateX=0;F.pos=V(.02f,0,2.0f);F.cy=1;F.sy=0;F.bow=-.015f;
 F2.k=1.07f;float m=ss(.45f,2.4f,T);F2.pos=mix3(V(-.95f,0,.85f),V(-.3f,0,1.5f),m);F2.wa=.3f*(T>.3f)*(1-ss(2.0f,2.5f,T));F2.wp=m*9.5f;
 float tu=ss(2.0f,2.7f,T);v3 dr=nrm(mix3(V(.7f,0,.71f),V(.4f,0,.92f),tu));F2.sy=-dr.x;F2.cy=dr.z;F2.bow=.03f*tu;
 arms(0,V(-.25f,1.13f,-.02f),V(-.26f,.88f,.06f));
 {Fig s=F;F=F2;arms(0,V(-.27f,1.13f,-.02f),V(-.29f,.88f,.06f));arms(1,V(.27f,1.13f,-.02f),V(.29f,.88f,.06f));
  float h=ss(2.45f,2.85f,T);v3 tg=figL(&F,figW(&s,V(-.17f,1.44f,-.02f)));F.e[1]=mix3(F.e[1],mix3(V(.25f,1.2f,.12f),add(mul(tg,.5f),V(.18f,.0f,0)),.5f),h);F.w[1]=mix3(F.w[1],add(tg,V(.02f,.05f,-.04f)),h);
  F2=F;F=s;}
 float lo=1-ss(3.9f,4.5f,T);
 cam(V(.5f+HX*.5f,.95f+HY*.5f,mix(.12f,.42f,eo(T/4.5f))),V(-.08f,1.9f,3.0f),.02f*sinf(T*.7f),1.3f);
 LI(V(.75f,4.7f,8.6f),V(.0f,1.25f,1.0f),.985f,.95f,520*lo,260*lo,1);LI(V(-1.9f,2.6f,-2.9f),V(0,1.2f,.4f),.6f,.2f,2.4f*lo,.0f,1);fogD=.13f;amb=.05f*lo;bgG=1.3f*lo;TM=12;}
// --- dos : VAR1 tatouage sombre, VAR2 les lignes s'allument, VAR3 plongee dans le dessin (plans 11, 12, 13)
static void setup_sc3b(float T){shake(T);INK=.85f;float l0=1,l1=1,l2=1;
 if(VAR==1){tatt=0;v3 o=mix3(V(1.05f,1.45f,-2.4f),V(.32f,1.31f,-1.4f),eo(T/5.2f));o.x+=HX*.4f;o.y+=HY*.4f;cam(o,V(0,1.3f,0),-.04f,1.6f);
  float sw=ss(3.2f,4.9f,T);LI(V(1.5f,2.3f,1.1f),V(0,1.3f,0),.5f,.2f,5.5f,5,1);LI(V(-1.7f,1.9f,.75f),V(0,1.3f,0),.5f,.2f,4.5f,4,1);LI(V(mix(-1.6f,1.4f,sw),2.0f,-.85f),V(0,1.25f,0),.6f,.2f,2.0f+2.6f*sinf(sw*3.14159f),0,1);}
 else if(VAR==2){RVM=1;tatt=cl((T-.25f)/3.5f,0,1);v3 o=mix3(V(.25f,1.3f,-1.35f),V(.0f,1.25f,-1.08f),eo(T/4.3f));o.x+=HX*.3f;o.y+=HY*.3f;cam(o,mix3(V(0,1.3f,0),V(0,1.245f,0),ss(0,4.3f,T)),-.03f*(1-ss(0,4.3f,T)),1.6f);
  LI(V(1.5f,2.3f,1.1f),V(0,1.3f,0),.5f,.2f,5.5f,5,1);LI(V(-1.7f,1.9f,.75f),V(0,1.3f,0),.5f,.2f,4.5f,4,1);LI(V(-1.5f,2.1f,-.75f),V(0,1.2f,0),.6f,.2f,2.6f*(1-.5f*ss(1,4,T)),0,1);}
 else{RVM=1;tatt=1;float u=cl(T/2.5f,0,1),e=u*u*(3-2*u);l0=l1=l2=1-ss(.35f,.95f,u);
  cam(mix3(V(0,1.245f,-1.08f),V(0,1.242f,-.555f),e),V(0,1.242f,0),.0f,mix(1.6f,1.65f,e));
  LI(V(1.5f,2.3f,1.1f),V(0,1.3f,0),.5f,.2f,5.5f*l0,5*l0,1);LI(V(-1.7f,1.9f,.75f),V(0,1.3f,0),.5f,.2f,4.5f*l1,4*l1,1);LI(V(-1.5f,2.1f,-.75f),V(0,1.2f,0),.6f,.2f,1.3f*l2,0,1);}
 fogD=.10f;amb=.02f;TM=6;bgG=0;}
// --- maquette : VAR1 les murs sortent du dessin, VAR2 la lumiere trace le chemin et s'arrete, VAR3 ombre geante (plans 14, 15, 16)
static v3 routeAt(float q){q=cl(q,0,.999f);int i=q*nroute;return V(route[1+2*i]/50-6.8f,.25f,10.4f-route[2+2*i]/50);}
static float STOP=.62f,SHC;
static void setup_sc4b(float T){shake(T);float m=1,hdI=2.6f;v3 hd;
 if(VAR==1){wallH=.02f+.95f*eo((T-.4f)/1.9f);edgeG=mix(1.6f,.5f,ss(.2f,2.0f,T));routeP=0;m=ss(.3f,2.4f,T);
  float k=ss(1.0f,4.47f,T),an=mix(0,.6f,k),el=mix(1.569f,.80f,k),ds=mix(18.6f,11.5f,ss(0,4.47f,T));v3 ta=mix3(V(0,0,0),V(-.6f,0,1.2f),k);
  cam(add(ta,V(ds*cosf(el)*sinf(-an)+HX*k,ds*sinf(el),-ds*cosf(el)*cosf(an))),ta,.05f*k,1.65f);hd=routeAt(0);hdI=0;}
 else if(VAR==2){wallH=.97f;edgeG=.5f;float u=cl(T/2.63f,0,1);routeP=STOP*powf(u,1.08f);hd=routeAt(routeP);
  float k=hit(T,2.63f,5);v3 a=V(0,0,0),b=V(0,0,0);for(int j=0;j<6;j++){a=add(a,routeAt(routeP-.055f-.012f*j));b=add(b,routeAt(routeP+.004f*j-.01f));}a=mul(a,1/6.f);b=mul(b,1/6.f);
  v3 dir=sub(b,a);dir.y=0;dir=nrm(dir);v3 o=add(sub(a,mul(dir,1.2f)),V(HX*2+k*.12f*sinf(T*70),3.6f+HY+k*.1f*cosf(T*60),0));cam(o,add(b,V(0,-.4f,0)),.03f*sinf(T*.8f)+k*.03f*sinf(T*50),1.5f);
  if(T>2.63f){float t2=T-2.63f;hdI=2.6f*(1-.85f*ss(.0f,.08f,t2)*(1-ss(.12f,.25f,t2)))*mix(1,.4f,ss(.5f,1.5f,t2));}}
 else{wallH=.97f;edgeG=.5f;routeP=STOP;hd=routeAt(STOP);hdI=1.0f;
  float an=2.36f+.05f*T,el=1.2f,ds=13.5f;v3 ta=V(.4f,0,-.6f);cam(add(ta,V(ds*cosf(el)*sinf(-an)+HX,ds*sinf(el),-ds*cosf(el)*cosf(an))),ta,.04f,1.6f);
  F.pos=V(500,0,0);SHC=ss(.0f,2.9f,T);}
 LI(V(-9,9.5f,9),V(0,0,1),.955f,.90f,(VAR==2?260:420)*m,330*m,1);LI(hd,V(hd.x,-1,hd.z),-2,-3,hdI*(routeP>0),1.6f*(hdI>0),0);
 LI(V(10,12,6),V(0,0,0),.6f,.3f,75*m,0,1);fogD=.035f;amb=.02f;TM=40;bgG=0;}
static void fx_plan(float*im,float*dp,int f){
 if(SC==4&&VAR==3){float uh=mix(-2.0f,13.5f,SHC);
  #pragma omp parallel for
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float z=dp[y*W+x];if(z>=TM)continue;v3 q=add(ro,mul(ray(x+.5f,y+.5f),z));float X=q.x+8,Z=q.z-8;
   float u=(X-Z)*.7071f,v=(X+Z)*.7071f;float hd=len(V((u-uh)/1.55f,v/1.3f,0))-1,sh=len(V((u-uh+4.2f)/2.0f,v/4.6f,0))-1;if(u<uh-4.2f)sh=fabsf(v)/4.6f-1-(uh-4.2f-u)*.08f;
   float sd=mn(hd*1.3f,sh*2.0f+.0f);float n=mn(hd*1.3f,sh*2.0f);n=mn(n,mx(fabsf(v)-.75f,fabsf(u-uh+2.0f)-.9f));
   float k=ss(.25f,-.25f,n);im[y*W+x]*=1-.86f*k;}}
 if(SC==0&&VAR==1)notes(im,dp);
 if(SC==10)fx_parloir(im,dp,f);if(SC==11)dust(im,dp,V(0,2,2),1.6f,320,.5f);if(SC==12)dust(im,dp,V(0,2.5f,0),2.2f,380,.45f);if(SC==13)fx_cellule(im,dp);if(SC==14)fx_tribunal2(im,dp);if(SC>=15)fx_m(im,dp);}
