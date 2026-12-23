// DECORS 32 et 33 (episode 03, Squid Game, la suite). Une seule lumiere principale par plan, 3 couches.
// SC 32 escaliers-labyrinthe : volees d'escaliers croisees a plusieurs hauteurs, paliers, rambardes, murs pastel (tons differents),
//   une file de joueurs en survetement qui monte, encadree par des gardes roses (combinaison a capuche, masque noir, symbole rose).
//   VAR 0 plan large en plongee, la file qui monte   VAR 1 plus pres, epaule d'un garde rose floue au premier plan, la file passe
//   VAR 2 en contre-plongee sur le palier : vue d'ensemble des volees qui se croisent
//   VAR 3 rangee de gardes immobiles, armes a la main, vus d'en bas
//   VAR 4/5/6 tres gros plan sur un masque : rond / triangle / carre
// SC 33 terrain de sable sous un faux ciel peint : murs-ciel avec nuages, sable, foule alignee, poupee geante devant un arbre mort, gardes sur les cotes.
//   VAR 0 plan large derriere les joueurs alignes   VAR 1 la poupee vue d'en bas, de dos, devant l'arbre
//   VAR 2 au ras du sol au milieu de la foule qui court   VAR 3 la tete de la poupee tourne vers nous   VAR 4 ses yeux s'allument
//   VAR 5 PLAN A PARTAGER : vue de dessus, tout le monde fige, une silhouette tremble   VAR 6 la silhouette tombe en contre-jour, toi (456) au premier plan
//   VAR 7 vue de dessus qui descend jusqu'au 456, un corps au sol
static Fig GU[8];static int GN,GSY[8];static float DOLLA,EYES,RUNA,TREMB,FALLA,MSYM;static int TREMI;static v3 FALLP;
static float vn(float x,float y){int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);
 float a=hash(i*57+j*131),b=hash(i*57+57+j*131),c=hash(i*57+(j+1)*131),d=hash(i*57+57+(j+1)*131);return mix(mix(a,b,u),mix(c,d,u),v);}
static float fbm2(float x,float y){return .5f*vn(x,y)+.25f*vn(x*2.1f,y*2.1f)+.125f*vn(x*4.3f,y*4.3f);}
// garde : corps de base, capuche, masque plat devant le visage
static float guard(v3 p,const Fig*G,int*mm){float d=1e9f;float b=fig(p,G);if(b>.25f)return b;float k=G->k>0?G->k:1;v3 l=figL(G,p);
 U(smin(b,ell(l,V(0,1.66f,-.015f),V(.13f,.15f,.13f))*k,.04f),19);
 U(ell(l,V(0,1.645f,.1f),V(.09f,.112f,.03f))*k,18);return d;}
static float maskSym(int s,float u,float v){float w=.0075f,c=0;
 if(s==0){float r=sqrtf(u*u+v*v);c=ss(w,w*.4f,fabsf(r-.042f));}
 if(s==1){float y=v+.012f;float tr=mx(fabsf(u)*.866f+y*.5f,-y)-.026f;c=ss(w,w*.4f,fabsf(tr));}
 if(s==2){float sq=mx(fabsf(u),fabsf(v))-.036f;c=ss(w,w*.4f,fabsf(sq));}return c;}
static float guards(v3 p,int*mm){float d=1e9f;for(int i=0;i<GN;i++){if(fabsf(p.x-GU[i].pos.x)>1.2f||fabsf(p.z-GU[i].pos.z)>1.2f){d=mn(d,mx(fabsf(p.x-GU[i].pos.x),fabsf(p.z-GU[i].pos.z))-.9f);continue;}UM(guard(p,&GU[i],&m_));}return d;}
static float guardPaint(v3 p){for(int i=0;i<GN;i++){if(fabsf(p.x-GU[i].pos.x)>1||fabsf(p.z-GU[i].pos.z)>1)continue;if(fig(p,&GU[i])>.3f)continue;
  int m=0;float d=guard(p,&GU[i],&m);if(d>.03f)continue;if(m==19)return 1;v3 l=figL(&GU[i],p);return maskSym(GSY[i],l.x,l.y-1.645f);}return 0;}
// ---------------- SC 32 : escaliers
#define RISE .2f
#define RUN .32f
static float flight(v3 q,int n,float w){float k=cl(floorf(q.z/RUN),0,n-1);float top=(k+1)*RISE;
 float d=mx(mx(q.y-top,fabsf(q.x)-w),mx(-q.z,q.z-n*RUN));d=mx(d,(q.z*RISE/RUN-.45f)-q.y);return d*.7f;}
typedef struct{v3 o;int n,ax;float w;}Fl;
static const Fl FLS[7]={{{-1.2f,0,0},14,0,.75f},{{-1.2f,2.8f,4.48f},10,1,.75f},{{2.0f,0,1.5f},18,0,.6f},{{-4.5f,1.6f,6.0f},12,0,.7f},{{1.2f,3.6f,7.5f},12,1,.7f},{{-3.0f,4.8f,-2.0f},14,0,.6f},{{3.8f,2.0f,-1.0f},10,0,.6f}};
static float stairsAll(v3 p,int*mm,float*hand){float d=1e9f;*hand=1e9f;
 for(int i=0;i<7;i++){Fl f=FLS[i];v3 q=sub(p,f.o);if(f.ax)q=V(-q.z,q.y,q.x);float e=flight(q,f.n,f.w);if(e<d){d=e;if(mm)*mm=20+(i%3);}
  // rambardes : montants + main courante inclinee
  float zz=cl(q.z,0,f.n*RUN),yy=zz*RISE/RUN+RISE+.9f;float r=len(V(fabsf(q.x)-f.w,q.y-yy,0))-.025f;r=mx(r,mx(-q.z,q.z-f.n*RUN));
  float pz=rep(q.z,.64f);float po=mx(mx(len(V(fabsf(q.x)-f.w,pz,0))-.012f,q.y-yy),-q.y);po=mx(po,mx(-q.z,q.z-f.n*RUN));*hand=mn(*hand,mn(r,po));}
 // paliers
 {float e=box(p,V(-1.2f,2.7f,4.48f+.55f),V(.75f,.1f,.55f),.0f);if(e<d){d=e;if(mm)*mm=21;}}
 {float e=box(p,V(2.0f,3.5f,7.5f+.4f),V(1.3f,.1f,.6f),.0f);if(e<d){d=e;if(mm)*mm=22;}}
 {float e=box(p,V(-3.0f,4.7f,-2.6f),V(.8f,.1f,.6f),.0f);if(e<d){d=e;if(mm)*mm=20;}}
 return d;}
static Fig LN[14];static int LNN;
static float map_escaliers(v3 p,int*mm){float d=1e9f;
 U(p.y+2.0f,1);U(-box(p,V(0,6,3),V(9,8,13),0),2);
 {float h;int sm=0;float s=stairsAll(p,&sm,&h);if(s<d){d=s;if(mm)*mm=sm;}U(h,4);}
 // piliers et portes peintes au fond
 {float x=rep(p.x,4.5f);U(box(V(x,p.y,p.z),V(0,3,15.6f),V(.25f,9,.25f),.02f),11);}
 for(int i=0;i<LNN;i++)U(player(p,&LN[i]),15);
 UM(guards(p,&m_));
 return d;}
// ---------------- SC 33 : terrain
static float doll(v3 p,int*mm){float d=1e9f;v3 c=V(0,0,30);v3 q=sub(p,c);if(len(q)>9)return len(q)-8;
 float S=1.75f;q=mul(q,1/S);float a=3.14159f*DOLLA*.85f;float ca=cosf(a),sa=sinf(a);v3 l=V(q.x*ca-q.z*sa,q.y,q.x*sa+q.z*ca);   // corps : tourne un peu
 float ah=3.14159f*DOLLA;float ch=cosf(ah),sh=sinf(ah);v3 h=V(q.x*ch-q.z*sh,q.y,q.x*sh+q.z*ch);                                  // tete : tourne en entier
 float ax=fabsf(l.x);
 U(cap(V(ax,l.y,l.z),V(.18f,0,0),V(.16f,1.1f,0),.12f,.11f)*S,17);                                                         // jambes
 U(cap(V(ax,l.y,l.z),V(.18f,.02f,.05f),V(.18f,.04f,.2f),.09f,.08f)*S,18);                                                 // chaussures
 {float y=l.y;float r=mix(.62f,.3f,ss(1.0f,2.3f,y));float e=mx(len(V(l.x,0,l.z*1.15f))-r,fabsf(y-1.65f)-.62f);U(e*S*.8f,17);}  // robe
 U(ell(l,V(0,2.45f,0),V(.3f,.32f,.24f))*S,17);                                                                              // buste
 U(cap(V(ax,l.y,l.z),V(.3f,2.62f,0),V(.42f,1.8f,.05f),.08f,.06f)*S,17);                                                   // bras
 U(cap(l,V(0,2.7f,0),V(0,2.95f,0),.07f,.07f)*S,17);
 {float e=ell(h,V(0,3.2f,0),V(.32f,.34f,.31f));U(e*S,17);                                                                   // tete
  float hr=ell(h,V(0,3.27f,-.03f),V(.34f,.33f,.32f));hr=mx(hr,-(h.z-.06f+.35f*(h.y-3.38f)));U(hr*S,18);                  // cheveux (frange)
  U(ell(V(fabsf(h.x),h.y,h.z),V(.33f,3.1f,-.05f),V(.09f,.2f,.09f))*S,18);                                                   // couettes
  U(ell(V(fabsf(h.x),h.y,h.z),V(.11f,3.2f,.27f),V(.055f,.045f,.03f))*S,16);}                                               // yeux
 return d;}
static float arbre(v3 p){v3 q=sub(p,V(0,0,37));if(len(V(q.x,0,q.z))>6&&q.y<9)return len(V(q.x,0,q.z))-5.5f;
 float d=cap(q,V(0,0,0),V(.2f,5.5f,0),.55f,.25f);d=mn(d,cap(q,V(.1f,3.2f,0),V(2.6f,6.2f,.4f),.22f,.06f));d=mn(d,cap(q,V(.15f,4.2f,0),V(-2.4f,7.0f,-.5f),.2f,.05f));
 d=mn(d,cap(q,V(.2f,5.3f,0),V(.9f,8.2f,.3f),.15f,.04f));d=mn(d,cap(q,V(1.6f,5.0f,.25f),V(3.6f,5.6f,1.0f),.08f,.03f));d=mn(d,cap(q,V(-1.4f,5.6f,-.3f),V(-3.2f,6.4f,.6f),.08f,.03f));return d;}
static float body(v3 p){if(FALLA<=0)return 1e9f;v3 q=sub(p,FALLP);if(len(q)>2.4f)return len(q)-2;float a=FALLA*1.45f;float c=cosf(a),s=sinf(a);
 v3 l=V(q.x,q.y*c+q.z*s,-q.y*s+q.z*c);Fig G;memset(&G,0,sizeof G);G.cy=1;G.k=1;G.e[0]=V(-.24f,1.12f,-.05f);G.w[0]=V(-.4f,1.0f,-.1f);G.e[1]=V(.24f,1.12f,-.05f);G.w[1]=V(.42f,1.05f,-.1f);return player(l,&G);}
static float map_terrain(v3 p,int*mm){float d=1e9f;
 U(p.y,1);U(-box(p,V(0,9,12),V(16,9,30),0),2);
 {float e=1e9f;int mmm=0;e=doll(p,&mmm);if(e<d){d=e;if(mm)*mm=mmm;}}
 U(arbre(p),4);
 U(crowd(p),15);
 if(HERO.pos.y<100)U(player(p,&HERO),15);
 for(int i=0;i<4;i++)if(EXF[i].pos.y<100){Fig G=EXF[i];if(i==TREMI&&TREMB>0){G.pos.x+=TREMB*.012f*sinf(T*71);G.pos.z+=TREMB*.008f*sinf(T*53);}U(player(p,&G),15);}
 U(body(p),15);
 UM(guards(p,&m_));
 return d;}
static float map_s2(v3 p,int*mm){return SC==32?map_escaliers(p,mm):map_terrain(p,mm);}
static float paint_s2(v3 p){return guardPaint(p);}
static float alb_s2(v3 p,v3 n,int m,float al){
 if(m==19)return .45f;if(m==18)return .035f;
 if(SC==32){if(m>=20&&m<=22){al=m==20?.5f:m==21?.34f:.22f;if(n.y<.5f)al*=.75f;}if(m==2)al=.3f+.08f*(fmodf(floorf(p.x/4.5f)+40,2));if(m==1)al=.1f;if(m==4)al=.6f;if(m==11)al=.18f;}
 if(SC==33){if(m==1)al=.4f*(.85f+.15f*sinf(p.z*7+2.5f*sinf(p.x*.9f))*.5f+.12f*fbm2(p.x*3.1f+.37f,p.z*3.1f+.71f));if(m==2){float c=fbm2(p.x*.12f+p.z*.12f,p.y*.22f);al=.42f+.4f*ss(.45f,.75f,c);}
  if(m==17)al=.55f;if(m==18&&p.y>4)al=.06f;if(m==4)al=.12f;}
 {float c=paint_s2(p);if(c>0&&m==18)al=mix(al,.95f,c);}
 return al;}
static float emis_s2(v3 p,v3 r,int m){if(SC==33&&m==2){float c=fbm2(p.x*.12f+p.z*.12f,p.y*.22f);return .05f+.12f*ss(.45f,.75f,c);}
if(m==18){float c=paint_s2(p);if(c>0)return c*.5f;}
 if(SC==33&&m==16)return EYES*3.0f;return 0;}
#define GARDE(i,P,A,S) {GU[i].pos=P;GU[i].cy=cosf(A);GU[i].sy=sinf(A);GU[i].k=1.02f;GU[i].gun=1;GU[i].e[0]=V(-.22f,1.12f,.12f);GU[i].w[0]=V(.0f,1.12f,.3f);GU[i].e[1]=V(.22f,1.12f,.1f);GU[i].w[1]=V(.08f,1.2f,.32f);GSY[i]=S;}
static void setup_s2(float T){GN=0;LNN=0;DOLLA=0;EYES=0;RUNA=0;TREMB=0;FALLA=0;TREMI=-1;FALLP=V(0,1e3f,0);
 if(SC==32){
  // la file : sur la grande volee 0 puis sur la 2
  float mv=T*.55f;for(int i=0;i<12;i++){float s=fmodf(i*1.15f+mv,14*RUN*1.0f+3.4f);Fig*G=&LN[LNN++];memset(G,0,sizeof(Fig));G->k=.97f;G->wa=.25f;G->wp=T*6+i*1.7f;
   if(s<14*RUN){float k=floorf(s/RUN);G->pos=V(-1.2f+.18f*sinf(i*2.3f),(k+1)*RISE,s);G->cy=1;G->sy=0;}else{float u=s-14*RUN;G->pos=V(-1.2f+.2f*sinf(i),2.8f+.0f,4.48f+.4f+u*.3f);G->cy=1;G->sy=0;}
   G->e[0]=V(-.22f,1.1f,.05f);G->w[0]=V(-.24f,.82f,.08f);G->e[1]=V(.22f,1.1f,.05f);G->w[1]=V(.24f,.82f,.08f);}
  if(VAR<=2){GARDE(0,V(-2.25f,4*RISE,4*RUN),1.5708f,0);GARDE(1,V(-2.25f,10*RISE,10*RUN),1.5708f,1);GARDE(2,V(-.1f,2.8f,5.3f),-1.2f,2);GN=3;}
  if(VAR==0){float u=T/2.4f;cam(V(5.5f-1.0f*u+HX*.3f,8.0f+HY*.3f,-4.5f+1.2f*u),V(-.8f,2.0f,4.0f),.04f,1.3f);NEARZ=0;}
  if(VAR==1){GARDE(3,V(.15f,13*RISE,.6f),1.5708f,0);GN=4;float u=T/1.3f;cam(V(.95f+HX*.15f,4.1f+HY*.15f,-.35f+.25f*u),V(-1.2f,2.2f,2.7f),.0f,1.5f);NEARZ=1.1f;}
  if(VAR==2){cam(V(-1.0f+HX*.2f,.7f+HY*.2f,-2.2f+.3f*T),V(-.5f,4.5f,6.5f),.05f,1.25f);NEARZ=0;}
  if(VAR==3){LNN=0;for(int i=0;i<6;i++){GARDE(i,V(-2.5f+i*1.0f,0,5.0f+.15f*(i&1)),3.14159f,i%3);}GN=6;cam(V(.0f+HX*.2f,.35f+HY*.2f,1.6f-.15f*T),V(0,2.2f,5.0f),.0f,1.45f);NEARZ=0;
   for(int i=0;i<6;i++)GU[i].bow=-.02f;}
  if(VAR>=4){LNN=0;int s=VAR-4;GARDE(0,V(0,0,5.0f),3.14159f,s);GARDE(1,V(-1.2f,0,6.0f),3.14159f,(s+1)%3);GARDE(2,V(1.3f,0,6.4f),3.14159f,(s+2)%3);GN=3;
   float z=.06f*hit(T,.0f,9);cam(V(.03f*(s-1)+HX*.02f,1.665f+HY*.02f,5.0f-.36f+z+.03f*T),V(0,1.645f,5.0f),.03f*(s-1),1.6f);NEARZ=0;}
  // lumiere principale : une grande lampe haute, derriere la scene (contre-jour), une petite lampe pour lire le masque
  if(VAR<=2)LI(V(-1.0f,11.5f,13.0f),V(-.5f,1.5f,3.0f),.85f,.6f,1500,70,1);
  if(VAR==3)LI(V(.5f,6.0f,9.5f),V(0,1.0f,5.0f),.85f,.6f,500,60,1);
  if(VAR>=4){LI(V(-.9f,2.6f,6.3f),V(0,1.64f,5.0f),.9f,.75f,14,3,1);LI(V(.6f,1.9f,4.2f),V(0,1.64f,5.0f),.95f,.85f,.55f,0,0);}
  LI(V(0,8,-6),V(0,2,4),-2,-3,.6f,0,0);
  fogD=.03f;amb=.07f;bgG=0;TM=45;}
 if(SC==33){CROWD=1;CCS=1.3f;CDEN=.62f;CR0=V(-11,0,-8);CR1=V(11,0,16);CYAW=0;CYAWS=.35f;
  if(VAR==0){HERO.pos=V(.65f,0,-2.2f);HERO.cy=1;HERO.sy=0;ARMS(HERO);for(int i=0;i<4;i++){GARDE(i,V(i<2?-13.5f:13.5f,0,2+(i&1)*9.f),i<2?1.5708f:-1.5708f,i%3);}GN=4;
   float u=T/1.5f;cam(V(.4f+HX*.3f,3.4f-.6f*u+HY*.3f,-8.5f+2.0f*u),V(0,2.5f,22),.0f,1.35f);NEARZ=0;}
  if(VAR==1){CROWD=0;cam(V(1.0f+HX*.2f,.5f+HY*.2f,26.2f+.25f*T),V(0,3.8f,30),.04f,1.25f);NEARZ=0;}
  if(VAR==2){RUNA=.55f;HERO.pos=V(.5f,0,2.0f+2.4f*T);HERO.cy=1;HERO.sy=0;HERO.wa=.55f;HERO.wp=T*10;ARMS(HERO);
   cam(V(-.35f+HX*.3f+.03f*sinf(T*20),.45f+HY*.3f+.04f*fabsf(sinf(T*10)),-.3f+2.4f*T),V(.2f,1.0f,8+2.4f*T),.05f*sinf(T*5),1.3f);NEARZ=0;}
  if(VAR==3){DOLLA=ss(.1f,.85f,T);CROWD=1;CR1=V(11,0,12);cam(V(.4f+HX*.2f,1.3f+HY*.2f,19.5f+.5f*T),V(0,5.0f,30),.0f,1.7f+.2f*T);NEARZ=0;}
  if(VAR==4){CROWD=0;DOLLA=1;EYES=ss(.1f,.25f,T);float z=.12f*ss(.1f,.24f,T);cam(V(.0f+HX*.05f,5.62f+HY*.05f,27.3f+.1f*T),V(0,5.62f,30),.0f,1.9f*(1+z));NEARZ=0;}
  if(VAR>=5){HERO.pos=V(.65f,0,4.0f);HERO.cy=1;HERO.sy=0;ARMS(HERO);TREMI=0;EXF[0].pos=V(1.75f,0,4.9f);EXF[0].cy=1;EXF[0].sy=0;ARMS(EXF[0]);EXF[0].wp=287;
   for(int i=0;i<4;i++){GARDE(i,V(i<2?-13.5f:13.5f,0,2+(i&1)*9.f),i<2?1.5708f:-1.5708f,i%3);}GN=4;}
  if(VAR==5){TREMB=ss(.4f,.9f,T);DOLLA=1;float u=T/1.8f;cam(V(.5f+HX*.1f,15.0f-1.5f*u,3.0f+.3f*u),V(.7f,0,4.6f),.1f*u,1.25f);NEARZ=0;}
  if(VAR==6){DOLLA=1;EXF[0].pos.y=1e3f;FALLP=V(1.75f,0,4.9f);FALLA=eo(cl((T-.08f)/.55f,0,1));
   cam(V(.4f+HX*(1+4*hit(T,.08f,8)),1.55f+HY*(1+4*hit(T,.08f,8)),2.4f),V(1.4f,1.0f,7.0f),.0f,1.5f+.1f*hit(T,.08f,10));NEARZ=1.9f;}
  if(VAR==7){DOLLA=1;EXF[0].pos.y=1e3f;FALLP=V(1.75f,0,4.9f);FALLA=1;float u=eo(T/1.4f);cam(V(.62f+HX*.1f,mix(14.0f,2.6f,u),4.05f-.25f*u),V(.65f,0,4.1f),.2f+.3f*u,1.3f);NEARZ=0;}
  // lumiere principale : un soleil artificiel haut, derriere la poupee (contre-jour, longues ombres vers la camera)
  {float I=VAR==4?60:VAR==1?900:2600;LI(V(0,17,40),V(0,0,4),.8f,.45f,I,VAR==4?8:60,1);}
  if(VAR==4)LI(V(.9f,7.0f,28.0f),V(0,5.6f,30),.95f,.85f,2.5f,0,0);
  LI(V(0,9,-14),V(0,1,8),-2,-3,.9f,0,0);
  fogD=VAR==4?.02f:.016f;amb=.09f;bgG=0;TM=70;}
}
static void fx_s2(float*im,float*dp){if(getenv("FOG0"))return;
 if(SC==32)dust(im,dp,VAR>=4?V(0,1.65f,4.8f):V(-.5f,3,3),VAR>=4?.25f:3.0f,200,.3f);
 if(SC==33){if(VAR==2||VAR==6)dust(im,dp,V(.5f,.3f,VAR==6?4.5f:2+2.4f*T),1.4f,260,.45f);else dust(im,dp,V(0,3,VAR==4?28:10),VAR==4?1.5f:6,240,.3f);}}
