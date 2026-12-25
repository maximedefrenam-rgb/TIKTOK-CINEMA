// DECORS 15 a 18 (episode 02, Mentalist). Une seule lumiere principale par plan, 3 couches.
// SC 15 plateau tele : public en gradins, scene, fauteuil du presentateur, rampe de 6 projecteurs, cameras de tele.
//   VAR 0 la camera fonce entre les tetes vers la scene, les projecteurs s'allument un par un
//   VAR 1 contrechamp : toi dans ton fauteuil, en silhouette, cameras de tele autour (premier plan : une camera)
//   VAR 2 gros plan : ta main sur la tempe, le public se penche derriere (premier plan : l'oreille du fauteuil)
//   VAR 3 tres gros plan : ta manche, une carte glisse de sous le poignet de chemise
//   VAR 4 image "telediffusee" en paysage (texture de l'ecran du salon, ecran.f32)
// SC 16 salon : tele allumee (seule lumiere), fauteuil vu de dos, meuble, etageres, lampadaire eteint, fenetre a stores
//   VAR 0 vue de la piece, zoom brutal vers l'ecran      VAR 1 derriere le fauteuil, la main se crispe sur l'accoudoir
// SC 17 maison la nuit : facade, porche, porte entrouverte, boite aux lettres, arbres, phares d'une voiture qui arrive
// SC 18 interieur : couloir (horloge, escalier, portemanteau, photos), porte de la chambre, mur au smiley
//   VAR 0 couloir (travelling rapide puis lent)   VAR 1 ta main pousse la porte de la chambre   VAR 2 le smiley en grand
// Le smiley (smiley.f32, d'apres smiley_modele.png) est de la peinture sur le mur : eclaire par la scene,
// et sa couverture part dans un calque a part (RMK) que rendu.py colore en rouge.
static float*ld(const char*n,int*c);static float*SMI,*ECRAN;static int ECW=288,ECH=162;
static float LEAN,SPOT[6],CURL,CARD,DOORA,TVF,CLKS,ZB;
static float map_m2(v3,int*),paint_m2(v3),alb_m2(v3,v3,int,float),emis_m2(v3,v3,int),seated(v3,int*,v3,float);static void setup_m2(float),fx_m2(float*,float*);
static float map_b(v3,int*),paint_b(v3),alb_b(v3,v3,int,float),emis_b(v3,v3,int);static void setup_b(float),fx_b(float*,float*);
static float map_n(v3,int*),paint_n(v3),alb_n(v3,v3,int,float),emis_n(v3,v3,int);static void setup_n(float),fx_n(float*,float*);
static float map_s(v3,int*),paint_s(v3),alb_s(v3,v3,int,float),emis_s(v3,v3,int);static void setup_s(float),fx_s(float*,float*);
static Fig HOSTF,WATCH,YOU;static _Thread_local float HFT=1;static float HTEMP;
// main simple : paume + 4 doigts qui se replient (curl 0..1), poignet w, direction des doigts d, normale du dos de la main up
static float hand(v3 p,v3 w,v3 d,v3 up,float curl,float s){v3 sd=nrm(crs(d,up));
 v3 q0=sub(p,add(w,mul(d,.045f*s)));float h=ell(V(dot(q0,sd),dot(q0,up),dot(q0,d)),V(0,0,0),V(.045f*s,.02f*s,.048f*s));if(h>.25f*s)return h;
 for(int i=0;i<4;i++){float o=(i-1.5f)*.021f*s;v3 k=add(add(w,mul(d,.09f*s)),mul(sd,o));float L1=(.04f-.004f*fabsf(i-1.5f))*s,a=curl*1.3f;
  v3 d1=nrm(add(mul(d,cosf(a*.6f)),mul(up,-sinf(a*.6f))));v3 m=add(k,mul(d1,L1));v3 d2=nrm(add(mul(d,cosf(a*1.5f)),mul(up,-sinf(a*1.5f))));
  h=smin(h,mn(cap(p,k,m,.0095f*s*HFT,.009f*s*HFT),cap(p,m,add(m,mul(d2,L1*.85f)),.009f*s*HFT,.007f*s*HFT)),.006f*s);}
 h=smin(h,cap(p,add(w,mul(sd,-.035f*s)),add(add(w,mul(sd,-.055f*s)),mul(d,.06f*s)),.011f*s,.01f*s),.01f*s);
 return h;}
// presentateur assis (costume trois pieces : veste a revers, gilet boutonne, col de chemise ouvert, pas de cravate)
// repere : face vers -z, assis dans le fauteuil (0,.45,8.35). Materiaux : 3 tissu sombre, 13 chemise claire.
static float hostSeat(v3 p,int*mm){if(fabsf(p.x)>.7f||p.y>2.15f||p.y<.4f||p.z<7.6f||p.z>8.85f)return 1e9f;float d=1e9f;v3 m=V(fabsf(p.x),p.y,p.z);
 float y=p.y;float w=mix(.165f,.205f,ss(1.2f,1.6f,y));float tor=mx((sqrtf(p.x*p.x/(w*w)+(p.z-8.5f)*(p.z-8.5f)/(.115f*.115f))-1)*.11f,fabsf(y-1.4f)-.27f);
 tor=smin(tor,cap(m,V(0,1.64f,8.52f),V(.215f,1.62f,8.52f),.06f,.065f),.05f);           // epaules rembourrees
 float vo=mx(fabsf(p.x)-(.01f+.15f*ss(1.24f,1.64f,y)),mx(1.24f-y,8.41f-p.z));             // ouverture en V de la veste
 float jac=mx(tor,-mx(vo,-(p.z-8.375f)));
 float lap=mx(mx(fabsf(fabsf(p.x)-(.016f+.15f*ss(1.24f,1.64f,y)))-.03f,fabsf(y-1.5f)-.15f),fabsf(p.z-8.385f)-.012f);lap=mx(lap,tor-.012f);   // revers
 if(fabsf(fabsf(p.x)-(.04f+.13f*ss(1.3f,1.64f,y)))<.004f&&y>1.56f&&y<1.6f)lap+=.004f;  // cran du revers
 jac=mn(jac,lap);
 float vest=mx(tor+.012f,-mx(fabsf(p.x)-(.004f+.075f*ss(1.42f,1.62f,y)),mx(1.42f-y,8.42f-p.z)));   // gilet, plus ferme
 for(int i=0;i<4;i++)vest=mn(vest,ell(p,V(0,1.24f+i*.055f,8.395f),V(.008f,.008f,.005f)));
 float shirt=mx(tor+.018f,-.001f);shirt=mx(shirt,mx(fabsf(p.x)-.08f,1.42f-y));
 v3 col=V(fabsf(p.x),y,p.z);float collar=mn(cap(col,V(.0f,1.68f,8.43f),V(.075f,1.63f,8.42f),.012f,.009f),cap(col,V(.055f,1.71f,8.5f),V(.07f,1.66f,8.44f),.012f,.012f));
 collar=mn(collar,mx(mx(sqrtf(p.x*p.x+(p.z-8.5f)*(p.z-8.5f))-.066f,fabsf(y-1.7f)-.025f),p.z-8.5f));
 float fold=.004f*sinf(y*60+p.x*20)*ss(1.1f,1.3f,y)*ss(1.5f,1.35f,y);jac+=fold*(jac<.02f);
 U(jac,3);U(vest,3);U(mn(shirt,collar),13);
 {float nk=cap(p,V(0,1.68f,8.5f),V(0,1.8f,8.49f),.05f,.048f);float hd=ell(p,V(0,1.87f,8.48f),V(.085f,.11f,.1f));hd=smin(hd,ell(p,V(0,1.82f,8.43f),V(.065f,.065f,.07f)),.03f);
  float hr=ell(p,V(0,1.915f,8.5f),V(.098f,.085f,.108f))+.009f*sinf(p.x*95+2*sinf(p.z*80))*sinf(p.y*90+p.z*70);hr=mx(hr,-(p.y-1.84f+.3f*(8.43f-p.z)*(p.z<8.43f)));hd=smin(hd,hr,.015f);U(smin(nk,hd,.03f),3);}
 // jambes : cuisses sur l'assise, tibias jusqu'au sol de la scene, chaussures
 {float l=mn(cap(m,V(.1f,1.08f,8.4f),V(.11f,1.1f,8.0f),.085f,.075f),cap(m,V(.11f,1.08f,7.98f),V(.12f,.52f,7.93f),.06f,.05f));l=mn(l,ell(m,V(.12f,.5f,7.86f),V(.05f,.04f,.12f)));
  l+=.003f*sinf(p.z*50+p.y*30)*(l<.01f);U(l,3);}
 // bras
 for(int sd=0;sd<2;sd++){float sx=sd?1:-1;v3 sh=V(.2f*sx,1.6f,8.52f),el,wr,dir;
  if(sd&&HTEMP>0){el=mix3(V(.34f,1.3f,8.32f),V(.26f,1.5f,8.3f),HTEMP);wr=mix3(V(.34f,1.3f,8.02f),V(.1f,1.8f,8.38f),HTEMP);}
  else{el=V(.34f*sx,1.31f,8.33f);wr=V(.34f*sx,1.31f,8.03f);}
  dir=nrm(sub(wr,el));U(smin(smin(cap(p,sh,el,.068f,.062f),tor,.05f),cap(p,el,sub(wr,mul(dir,.03f)),.062f,.052f),.035f),3);
  U(cap(p,sub(wr,mul(dir,.03f)),wr,.04f,.04f),3);U(cap(p,sub(wr,mul(dir,.038f)),sub(wr,mul(dir,.03f)),.043f,.043f),13);
  v3 up=sd&&HTEMP>.5f?nrm(V(.9f,.1f,-.3f)):V(0,1,0);v3 fd=sd&&HTEMP>.5f?nrm(V(-.5f,.85f,.1f)):dir;
  HFT=.75f;float h=hand(p,add(wr,mul(dir,.005f)),fd,up,sd&&HTEMP>.5f?.2f:.35f,1.05f);HFT=1;U(h,3);}
 return d;}
// ---------------- SC 15 : plateau
static float audience(v3 p,float lean){if(getenv("NOAUD"))return 1e9f;if(p.z>4.9f||p.z<-1.2f||p.y>2.6f)return 1e9f;float d=1e9f;
 for(int r=0;r<2;r++){int row=(int)floorf((4.4f-p.z)/1.0f)+r;if(row<0||row>4)continue;float z0=4.4f-row*1.0f,y0=row*.24f;
  float ox=(row&1)*.31f;float cx=p.x+ox;float id=roundf(cx/.62f);if(fabsf(id*.62f-ox)>5.6f)continue;float x=cx-id*.62f;float hs=hash((unsigned)(id+40+row*37));
  float lz=lean*(.12f+.06f*hs),hy=y0+1.12f+.06f*hs;v3 q=V(x+.04f*(hs-.5f),p.y,p.z-z0);
  float b=ell(q,V(0,hy-.32f,lz*.4f),V(.2f,.22f,.13f));b=smin(b,ell(q,V(0,hy-.08f,lz*.7f),V(.055f,.07f,.055f)),.04f);b=smin(b,ell(q,V(0,hy+.06f,lz+.01f),V(.085f,.11f,.1f)),.03f);
  if(hs>.55f)b=smin(b,ell(q,V(0,hy+.12f,lz-.03f),V(.095f,.07f,.1f)),.02f);
  d=mn(d,b);}
 return d;}
static float camTV(v3 p,v3 c,float a){v3 q=sub(p,c);float ca=cosf(a),sa=sinf(a);q=V(q.x*ca-q.z*sa,q.y,q.x*sa+q.z*ca);
 float d=box(q,V(0,1.45f,0),V(.17f,.16f,.3f),.03f);d=mn(d,cap(q,V(0,1.43f,.3f),V(0,1.43f,.5f),.085f,.075f));d=mn(d,box(q,V(0,1.68f,-.12f),V(.1f,.07f,.14f),.01f));
 d=mn(d,cap(q,V(0,.15f,0),V(0,1.3f,0),.045f,.035f));for(int i=0;i<3;i++){float an=i*2.094f;d=mn(d,cap(q,V(0,.15f,0),V(.45f*cosf(an),.03f,.45f*sinf(an)),.025f,.02f));}
 d=mn(d,cap(q,V(.1f,1.4f,-.3f),V(.35f,1.25f,-.55f),.012f,.012f));return d;}
static float ABK=1;
static float armchair(v3 p,v3 c,float fz){v3 q=sub(p,c);q.z*=fz;
 float d=box(q,V(0,.42f,0),V(.42f,.1f,.38f),.06f);d=mn(d,box(q,V(0,.4f+.55f*ABK,.36f),V(.42f,.55f*ABK,.09f),.08f));
 d=mn(d,box(V(fabsf(q.x),q.y,q.z),V(.38f,.65f,.02f),V(.07f,.13f,.38f),.05f));d=mn(d,box(V(fabsf(q.x),q.y,q.z),V(.33f,.16f,-.3f),V(.03f,.16f,.03f),.01f));
 d=mn(d,box(V(fabsf(q.x),q.y,q.z),V(.33f,.16f,.3f),V(.03f,.16f,.03f),.01f));return d;}
static float map_studio(v3 p,int*mm){float d=1e9f;
 U(p.y,1);
 for(int r=1;r<5;r++){float z0=4.4f-r*1.0f;U(box(p,V(0,r*.24f*.5f,z0-.1f),V(6.5f,r*.24f*.5f,.55f),.0f),11);}
 U(box(p,V(0,.225f,8.3f),V(6.5f,.225f,3.3f),.01f),1);
 U(mx(11.6f-p.z,-p.y),2);U(7.2f-p.x,2);U(p.x+7.2f,2);
 {float px=rep(p.x,1.5f);U(box(V(px,p.y,p.z),V(0,3.2f,11.5f),V(.035f,2.6f,.06f),.01f),14);}
 {float t=mn(cap(p,V(-5.2f,5.2f,6.5f),V(5.2f,5.2f,6.5f),.04f,.04f),cap(p,V(-5.2f,5.45f,6.5f),V(5.2f,5.45f,6.5f),.04f,.04f));
  float zz=fabsf(rep(p.x,.5f));t=mn(t,mx(cap(V(zz,p.y,p.z),V(0,5.2f,6.5f),V(.25f,5.45f,6.5f),.015f,.015f),fabsf(p.x)-5.2f));U(t,4);
  for(int i=0;i<6;i++){float x=-3.75f+i*1.5f;v3 c=V(x,4.95f,6.5f);v3 dd=nrm(sub(V(x*.25f,1.0f,8.3f),c));U(cap(p,sub(c,mul(dd,.15f)),add(c,mul(dd,.18f)),.13f,.15f),4);U(cap(p,V(x,5.2f,6.5f),c,.02f,.02f),4);
   U(mx(cap(p,add(c,mul(dd,.18f)),add(c,mul(dd,.2f)),.12f,.12f),-1e9f),14);}}
 if(VAR!=3){ABK=.58f;U(armchair(p,V(0,.45f,8.35f),1),11);ABK=1;}
 if(VAR==6)U(figX(p,&WATCH,0),3);
 {float t=box(p,V(-.8f,.75f,7.75f),V(.25f,.02f,.25f),.01f);t=mn(t,cap(p,V(-.8f,.45f,7.75f),V(-.8f,.74f,7.75f),.03f,.03f));U(t,11);U(cap(p,V(-.75f,.77f,7.7f),V(-.75f,.88f,7.7f),.028f,.032f),4);}
 U(armchair(p,V(-1.6f,.45f,8.1f),1),11);
 U(camTV(p,V(-2.7f,0,4.9f),-.35f),4);if(VAR==2)U(camTV(p,V(.62f,-.15f,7.25f),-.3f),4);U(camTV(p,V(2.9f,0,5.0f),.4f),4);U(camTV(p,V(-.9f,0,3.9f),-.1f),4);
 U(audience(p,LEAN),3);
 if(VAR!=3&&VAR<5)U(hostSeat(p,mm),3);
 if(VAR==3){// manche, poignet de chemise, main, carte
  v3 e=V(.12f,1.05f,8.12f),w=V(.3f,.98f,7.78f);v3 dd=nrm(sub(w,e));
  U(cap(p,e,sub(w,mul(dd,.085f)),.05f,.047f),3);U(cap(p,sub(w,mul(dd,.09f)),sub(w,mul(dd,.03f)),.039f,.038f),3);
  HFT=.8f;U(hand(p,add(w,mul(dd,.005f)),dd,V(0,1,0),.5f,1),3);HFT=1;
  {v3 c=add(sub(w,mul(dd,.075f-CARD)),V(0,.036f,0));v3 sd=nrm(crs(dd,V(0,1,0)));v3 q=sub(p,c);v3 l=V(dot(q,sd),q.y,dot(q,dd));U(box(l,V(0,0,0),V(.032f,.0012f,.045f),.0015f),12);}}
 return d;}
// ---------------- SC 16 : salon
static float map_salon(v3 p,int*mm){float d=1e9f;
 U(p.y,1);U(-box(p,V(0,1.3f,3),V(3,1.3f,3),0),2);
 U(box(p,V(0,.3f,5.6f),V(1.05f,.3f,.3f),.02f),11);U(box(p,V(0,1.12f,5.68f),V(.82f,.48f,.05f),.02f),4);U(box(p,V(0,1.12f,5.62f),V(.76f,.43f,.012f),.0f),14);
 U(box(p,V(.35f,.64f,5.5f),V(.12f,.04f,.08f),.01f),4);
 {float s=1e9f;for(int i=0;i<4;i++)s=mn(s,box(p,V(2.1f,.5f+i*.45f,5.75f),V(.6f,.015f,.22f),.0f));s=mn(s,box(p,V(2.1f,1.2f,5.96f),V(.62f,.8f,.02f),0));U(s,11);
  if(p.x>1.5f&&p.x<2.7f&&p.y<2.0f&&p.z>5.55f){float bx=rep(p.x-1.5f,.07f),hb=hash((unsigned)floorf((p.x-1.5f)/.07f+.5f)+(unsigned)floorf(p.y/.45f)*31);
   float b=box(V(bx,fmodf(p.y-.515f+4.5f,.45f),p.z),V(0,.14f+.1f*hb,5.78f),V(.025f,.14f+.1f*hb,.15f),.003f);if(p.y>.5f)U(b,12);}}
 U(cap(p,V(-1.9f,0,4.9f),V(-1.9f,1.6f,4.9f),.018f,.018f),4);U(cap(p,V(-1.9f,1.55f,4.9f),V(-1.9f,1.78f,4.9f),.2f,.14f),12);U(cap(p,V(-1.9f,0,4.9f),V(-1.9f,.02f,4.9f),.17f,.17f),4);
 {float w=box(p,V(-3,1.45f,2.6f),V(.08f,.65f,.6f),0);float sl=fabsf(rep(p.y-1.45f,.07f))-.012f;U(mx(mx(sl,fabsf(p.x+2.93f)-.008f),box(p,V(-2.93f,1.45f,2.6f),V(.02f,.62f,.58f),0)),12);(void)w;}
 U(armchair(p,V(0,0,2.75f),-1),12);
 {float t=box(p,V(0,.42f,4.0f),V(.55f,.025f,.3f),.01f);t=mn(t,box(V(fabsf(p.x),p.y,fabsf(p.z-4.0f)),V(.5f,.2f,.25f),V(.02f,.2f,.02f),.0f));U(t,11);
  U(cap(p,V(.2f,.45f,4.05f),V(.2f,.7f,4.05f),.04f,.03f),4);U(cap(p,V(.2f,.7f,4.05f),V(.2f,.78f,4.05f),.013f,.013f),4);U(cap(p,V(-.15f,.45f,3.95f),V(-.15f,.55f,3.95f),.03f,.035f),4);}
 for(int i=0;i<3;i++){U(box(p,V(-1.2f+i*.55f,1.8f+.1f*(i&1),5.95f),V(.18f,.24f,.02f),.005f),11);}
 U(box(p,V(2.96f,1.6f,1.5f),V(.03f,.3f,.4f),.01f),11);
 U(figX(p,&WATCH,3),3);
 if(VAR>=1&&SC!=41){v3 w=V(.4f,.86f,3.0f);HFT=.85f;U(hand(p,w,V(0,-.08f,.99f),V(0,1,0),CURL,1.1f),3);HFT=1;U(cap(p,w,V(.4f,.84f,2.8f),.042f,.046f),3);}
 return d;}
// ---------------- SC 17 : maison la nuit
static float tree(v3 p,v3 c,float s){v3 q=sub(p,c);float t=cap(q,V(0,0,0),V(.1f,3.2f*s,0),.18f*s,.1f*s);
 float n=.25f*s*sinf(q.x*3.1f+q.y*2.3f)*sinf(q.z*2.7f-q.y*1.9f);t=mn(t,ell(q,V(0,4.3f*s,0),V(1.7f*s,1.6f*s,1.7f*s))+n);t=mn(t,ell(q,V(.9f*s,3.4f*s,.3f),V(1.0f*s,.9f*s,1.0f*s))+n);return t;}
static float map_maison(v3 p,int*mm){float d=1e9f;
 U(p.y,1);
 {float h=box(p,V(0,1.7f,11),V(4.5f,1.7f,3),.02f);float roof=mx(dot(V(fabsf(p.x),p.y,0),V(.55f,.835f,0))-3.75f*.835f-2.47f*.55f+.0f,mx(p.y-5.2f,mx(3.35f-p.y,fabsf(p.z-11)-3.2f)));
  float rr=mx((fabsf(p.x)*.6f+p.y)-(3.4f+4.8f*.6f),mx(3.4f-p.y,fabsf(p.z-11)-3.25f));
  float door=box(p,V(0,1.05f,8),V(.48f,1.05f,.2f),0);float win=box(V(fabsf(p.x),p.y,p.z),V(2.4f,1.65f,8),V(.55f,.62f,.12f),0);
  float inside=box(p,V(0,1.3f,9.5f),V(1.2f,1.3f,1.4f),0);if(VAR==1)inside=mn(inside,box(p,V(2.4f,1.3f,8.9f),V(.75f,1.25f,.8f),0));
  h=mx(h,-mn(mn(door,win),inside));U(mn(h,rr),2);(void)roof;
  float fr=mx(box(V(fabsf(p.x),p.y,p.z),V(2.4f,1.65f,7.99f),V(.6f,.67f,.05f),.0f),-box(V(fabsf(p.x),p.y,p.z),V(2.4f,1.65f,7.99f),V(.53f,.6f,.1f),0));
  fr=mn(fr,mx(box(V(fabsf(p.x),p.y,p.z),V(2.4f,1.65f,8.02f),V(.55f,.62f,.01f),0),mn(fabsf(rep(p.x,.55f))-.02f,fabsf(p.y-1.65f)-.02f)));U(fr,4);
  if(VAR!=1||p.x<0)U(box(V(fabsf(p.x),p.y,p.z),V(2.4f,1.65f,8.1f),V(.53f,.6f,.005f),0),12);
  if(VAR==1){U(box(p,V(2.4f,1.3f,9.72f),V(.8f,1.3f,.04f),0),14);U(figX(p,&YOU,0),3);U(box(p,V(2.0f,.4f,9.4f),V(.25f,.4f,.25f),.02f),11);}
  {float a=DOORA;v3 q=sub(p,V(-.46f,0,8.0f));q=V(q.x*cosf(a)-q.z*sinf(a),q.y,q.x*sinf(a)+q.z*cosf(a));float dd=box(q,V(.46f,1.03f,0),V(.45f,1.02f,.03f),.01f);
   dd=mx(dd,-box(V(q.x,fabsf(q.y-1.03f),q.z),V(.46f,.5f,-.03f),V(.3f,.35f,.012f),0));U(dd,11);U(ell(q,V(.82f,1.0f,-.05f),V(.025f,.025f,.025f)),4);}
  U(mx(box(p,V(0,1.1f,7.97f),V(.58f,1.15f,.06f),.01f),-box(p,V(0,1.05f,7.97f),V(.48f,1.05f,.2f),0)),11);}
 for(int i=0;i<3;i++)U(box(p,V(0,.09f+i*.18f*0+.0f,7.75f-i*.35f),V(1.1f,.09f*(3-i),.18f),.01f),11);
 U(box(p,V(0,3.0f,7.2f),V(1.5f,.06f,1.0f),.02f),11);U(cap(p,V(-1.3f,0,6.35f),V(-1.3f,3,6.35f),.06f,.06f),11);U(cap(p,V(1.3f,0,6.35f),V(1.3f,3,6.35f),.06f,.06f),11);
 U(cap(p,V(-3.0f,0,4.8f),V(-3.0f,1.0f,4.8f),.04f,.04f),4);U(box(p,V(-3.0f,1.12f,4.8f),V(.13f,.12f,.25f),.04f),4);
 {float f=mx(fabsf(p.z-5.4f)-.03f,p.y-.95f);f=mx(f,mx(fabsf(rep(p.x,.25f))-.035f,-(fabsf(p.x)-1.3f)));float rl=mx(fabsf(p.z-5.4f)-.025f,mx(fabsf(p.y-.75f)-.03f,1.3f-fabsf(p.x)));U(mn(mx(f,fabsf(p.x)-7),mx(rl,fabsf(p.x)-7)),11);}
 if(p.x<-3.5f||p.x>3.5f)U(mn(tree(p,V(-6.2f,0,9.5f),1.1f),tree(p,V(6.0f,0,10.5f),.95f)),3);
 if(VAR==1){v3 q=sub(p,V(3.35f,.0f,4.85f));float b=ell(q,V(0,.7f,0),V(.6f,.75f,.45f))+.06f*sinf(q.x*17+q.y*11)*sinf(q.z*15-q.y*13);b=mn(b,ell(q,V(-.6f,.4f,.3f),V(.5f,.5f,.4f))+.05f*sinf(q.x*19+q.z*13));U(b,3);}
 if(VAR==2){U(box(p,V(0,.95f,6.35f),V(1.3f,.025f,.004f),.0f),13);U(box(p,V(-.3f,.62f,6.33f),V(1.0f,.025f,.004f),.0f),13);U(figX(p,&YOU,0),3);
  {v3 q=sub(p,V(-3.6f,0,3.6f));float car=box(q,V(0,.6f,0),V(.9f,.22f,1.3f),.18f);car=smin(car,box(q,V(0,.95f,.1f),V(.78f,.2f,.7f),.14f),.1f);U(car,4);U(box(q,V(0,1.2f,.1f),V(.45f,.05f,.1f),.03f),4);}}
 {v3 q=sub(p,V(.95f,0,-.6f));float car=box(q,V(0,.62f,0),V(.95f,.2f,1.2f),.18f);car=smin(car,box(q,V(0,.95f,-.45f),V(.82f,.22f,.7f),.15f),.12f);U(car,4);
  U(ell(q,V(-1.0f,.97f,.5f),V(.05f,.07f,.1f)),4);}
 return d;}
// ---------------- SC 18 : couloir + chambre
static float map_couloir(v3 p,int*mm){float d=1e9f;
 U(p.y,1);
 {float a=box(p,V(-.25f,1.3f,3.6f),V(1.35f,1.3f,3.7f),0);a=mn(a,box(p,V(0,1.3f,9.5f),V(2.2f,1.3f,2.0f),0));a=mn(a,mx(p.z+.3f,-p.y-1));a=mn(a,box(p,V(.1f,1.05f,-.2f),V(.5f,1.05f,.25f),0));
  a=mn(a,box(p,V(-1.15f,2.6f,3.9f),V(.48f,1.3f,1.9f),0));
  float door=box(p,V(.0f,1.02f,7.4f),V(.44f,1.02f,.16f),0);a=mn(a,door);a=mn(a,box(p,V(-2.3f,1.5f,10.0f),V(.15f,.55f,.5f),0));a=mn(a,mx(p.x+2.4f,-p.y-1));
  U(-a,2);}
 U(mx(fabsf(rep(p.y-1.5f,.22f))-.006f,box(p,V(-2.3f,1.5f,10.0f),V(.02f,.55f,.5f),0)),11);   // store de la chambre
 {float st=1e9f;for(int i=0;i<14;i++){float z=2.0f+i*.25f,y=(i+1)*.185f;st=mn(st,box(p,V(-1.15f,y*.5f,z+.125f),V(.45f,y*.5f,.125f),.005f));}U(st,11);
  float bn=cap(p,V(-.66f,.95f,2.0f),V(-.66f,3.55f,5.5f),.025f,.025f);float zz=p.z-2.0f;float k=roundf(zz/.25f);if(k>=0&&k<14){float yb=(k+1)*.185f;bn=mn(bn,cap(p,V(-.66f,yb,2.0f+k*.25f),V(-.66f,yb+.9f,2.0f+k*.25f),.012f,.012f));}
  bn=mn(bn,cap(p,V(-.66f,0,2.0f),V(-.66f,1.05f,2.0f),.04f,.04f));U(bn,11);}
 {v3 c=V(1.08f,1.95f,5.6f);v3 q=sub(p,c);float r=sqrtf(q.y*q.y+q.z*q.z);U(mx(fabsf(r-.2f)-.025f,fabsf(q.x)-.03f),11);U(mx(r-.19f,fabsf(q.x)-.01f),13);
  float a=CLKS*6.2832f/60.f,b=(CLKS/3600.f+.27f)*6.2832f,mi=(CLKS/60.f+.6f)*6.2832f/60.f*60.f/60.f;v3 e=V(-.03f,cosf(a)*.17f,-sinf(a)*.17f);U(cap(q,V(-.025f,0,0),e,.003f,.003f),3);
  U(cap(q,V(-.025f,0,0),V(-.025f,cosf(b)*.09f,-sinf(b)*.09f),.007f,.006f),3);U(cap(q,V(-.025f,0,0),V(-.025f,cosf(mi*10)*.14f,-sinf(mi*10)*.14f),.005f,.004f),3);}
 U(box(p,V(.9f,.8f,4.6f),V(.18f,.025f,.5f),.01f),11);U(box(V(p.x,p.y,fabsf(p.z-4.6f)),V(.9f,.4f,.44f),V(.02f,.4f,.02f),0),11);
 U(cap(p,V(.92f,.83f,4.35f),V(.92f,1.2f,4.35f),.04f,.015f),4);U(cap(p,V(.92f,1.18f,4.35f),V(.92f,1.36f,4.35f),.14f,.09f),12);
 for(int i=0;i<3;i++)U(box(p,V(1.08f,1.5f+.15f*(i&1),4.25f+i*.32f),V(.015f,.12f,.1f),.004f),11);
 U(cap(p,V(.85f,0,.7f),V(.85f,1.85f,.7f),.02f,.02f),11);{v3 q=sub(p,V(.85f,1.78f,.7f));float c=cap(q,V(0,0,0),V(-.05f,-.85f,.04f),.08f,.2f)+.012f*sinf(q.y*25+q.z*9);U(c,12);U(ell(q,V(.08f,.03f,-.05f),V(.13f,.06f,.12f)),12);}
 {float a=DOORA;v3 q=sub(p,V(-.44f,0,7.35f));q=V(q.x*cosf(a)-q.z*sinf(a),q.y,q.x*sinf(a)+q.z*cosf(a));float dd=box(q,V(.44f,1.01f,0),V(.43f,1.0f,.025f),.01f);
  dd=mx(dd,-box(V(q.x,fabsf(q.y-1.0f),q.z),V(.44f,.48f,-.025f),V(.29f,.34f,.01f),0));U(dd,11);U(ell(q,V(.8f,1.0f,-.05f),V(.025f,.025f,.025f)),4);}
 if(VAR==3||VAR==5)U(figX(p,&YOU,VAR==5?0:3),3);
 if(VAR==4){v3 q=sub(p,V(0,0,11.22f));v3 m=V(fabsf(q.x),q.y,q.z);float b=cap(q,V(0,.16f,.02f),V(0,.62f,-.1f),.16f,.17f);b=smin(b,cap(m,V(.1f,.62f,-.1f),V(.2f,.6f,-.12f),.07f,.07f),.05f);
  float hd=ell(q,V(0,.71f,-.28f),V(.09f,.1f,.1f));hd=smin(hd,ell(q,V(0,.77f,-.26f),V(.1f,.07f,.11f))+.008f*sinf(q.x*90+q.z*70)*sinf(q.y*80),.02f);
  float lg=mn(cap(m,V(.1f,.12f,-.05f),V(.13f,.45f,-.38f),.08f,.065f),cap(m,V(.13f,.45f,-.38f),V(.14f,.05f,-.55f),.06f,.05f));lg=mn(lg,ell(m,V(.14f,.04f,-.62f),V(.045f,.04f,.1f)));
  float ar=mn(cap(m,V(.2f,.6f,-.12f),V(.17f,.5f,-.4f),.06f,.055f),cap(m,V(.17f,.5f,-.4f),V(.07f,.68f,-.33f),.052f,.045f));
  U(mn(smin(b,hd,.04f),mn(lg,ar)),3);U(hand(p,add(V(0,0,11.22f),V(.065f,.68f,-.33f)),nrm(V(-.3f,.6f,.2f)),V(.9f,.1f,-.4f),.3f,1.05f),3);U(hand(p,add(V(0,0,11.22f),V(-.065f,.68f,-.33f)),nrm(V(.3f,.6f,.2f)),V(-.9f,.1f,-.4f),.3f,1.05f),3);}
 if(VAR==6){U(seated(p,mm,V(.62f,0,9.6f),1.5708f),3);U(box(p,V(.3f,.26f,10.95f),V(.2f,.26f,.18f),.01f),11);U(box(p,V(.3f,.57f,10.92f),V(.07f,.05f,.035f),.01f),4);U(box(p,V(.37f,.57f,10.92f),V(.002f,.035f,.025f),0),14);}
 {float bd=box(p,V(1.35f,.3f,9.6f),V(.7f,.2f,1.0f),.03f);bd=mn(bd,box(p,V(1.35f,.55f,9.6f),V(.7f,.08f,1.0f),.06f)+.02f*sinf(p.x*9+p.z*7)*sinf(p.z*11));U(bd,12);U(box(p,V(1.35f,.7f,10.65f),V(.72f,.6f,.04f),.02f),11);}
 if(VAR==1){float a=DOORA;v3 dl=V(.5f,1.12f,-.06f);v3 w=add(V(-.44f,0,7.35f),V(dl.x*cosf(a)+dl.z*sinf(a),dl.y,-dl.x*sinf(a)+dl.z*cosf(a)));v3 fw=nrm(V(-.05f,.25f,.97f));w=sub(w,mul(fw,.1f));
  U(hand(p,w,V(.1f,.99f,0),V(0,0,-1),.12f,1.05f),3);v3 A=nrm(sub(V(.42f,.72f,5.7f),w));U(cap(p,add(w,mul(A,.13f)),V(.42f,.72f,5.7f),.047f,.06f),3);U(cap(p,add(w,mul(A,.06f)),add(w,mul(A,.13f)),.04f,.04f),12);}
 return d;}
static float map_m(v3 p,int*mm){return SC>=60?map_b(p,mm):SC>=40?map_n(p,mm):SC>=30?map_s(p,mm):SC>=20?map_m2(p,mm):SC==15?map_studio(p,mm):SC==16?map_salon(p,mm):SC==17?map_maison(p,mm):map_couloir(p,mm);}
// peinture du smiley : mur du fond de la chambre (z 11.5), centre (0, 1.45), hauteur 1.35 m
static float paint_m(v3 p){if(SC>=60)return paint_b(p);if(SC>=40)return paint_n(p);if(SC>=30)return paint_s(p);if(SC>=20)return paint_m2(p);
 if(SC==17&&VAR==3&&SMI&&p.x>-2.89f&&p.x<-2.8f){float h=.17f,w=h*500/683.f;float X=(p.z-4.8f+w*.5f)/w*500,Y=(1.13f+h*.5f-p.y)/h*683;if(X>0&&Y>0&&X<499&&Y<682)return tex(SMI,500,683,X,Y);return 0;}
 if(SC!=18||p.z<11.45f||!SMI)return 0;float h=1.35f,w=h*500/683.f;float X=(p.x+w*.5f)/w*500,Y=(1.45f+h*.5f-p.y)/h*683;
 if(X<0||Y<0||X>499||Y>682)return 0;return tex(SMI,500,683,X,Y);}
static float alb_m(v3 p,v3 n,int m,float al){if(SC>=60)return alb_b(p,n,m,al);if(SC>=40)return alb_n(p,n,m,al);if(SC>=30)return alb_s(p,n,m,al);if(SC>=20)return alb_m2(p,n,m,al);
 if(SC==17&&m==13&&VAR==2)al=fabsf(rep(p.x+p.y,.2f))<.05f?.1f:.9f;
 if(SC==17&&VAR==3){float c=paint_m(p);if(c>0)al=mix(al,.95f,c);}
 if(m==2){if(SC==16||SC==18){float s=fabsf(rep(p.x+p.z,.14f))<.035f?.88f:1;al=.26f*s;if(p.y<.9f)al=.2f+.04f*(fabsf(rep(p.x+p.z,.18f))<.01f?-1:0);}
  if(SC==17){al=.15f+.04f*(fabsf(rep(p.y,.2f))<.012f?-1:0);if(p.y>3.35f)al=.07f;}
  if(SC==15)al=.08f;}
 if(m==1){if(SC==17){float g=hash((unsigned)(floorf(p.x*90)*7919+floorf(p.z*60)*104729));al=.045f+.05f*g+.02f*sinf(p.x*3)*sinf(p.z*2.3f);
   if(fabsf(p.x)<.6f&&p.z>-1.f&&p.z<7.4f){al=.2f*(fabsf(rep(p.z,.6f))<.012f?.4f:1)*(fabsf(fabsf(p.x)-.6f)<.01f?.5f:1);}}if(SC==16||SC==18){float g=fabsf(rep(p.x*(SC==18?1:1)+0,.16f));al=.16f*(g<.006f?.6f:1);if(SC==18&&fabsf(p.x+.05f)<.55f&&p.z<6.8f)al=.1f;}if(SC==15)al=p.y>.4f?.05f:.04f;}
 if(SC==15&&m==11)al=.07f;
 if(SC==16&&VAR==2&&m==3&&p.y<1.0f)al=.14f;
 if(SC==18){float c=paint_m(p);if(c>0)al=mix(al,.95f,c);}
 return al;}
static float emis_m(v3 p,v3 r,int m){if(SC>=60)return emis_b(p,r,m);if(SC>=40)return emis_n(p,r,m);if(SC>=30)return emis_s(p,r,m);if(SC>=20)return emis_m2(p,r,m);
 if(SC==17&&m==14)return 2.2f;if(SC==18&&m==14)return 1.2f;
 if(SC==15&&m==2&&p.z>11.5f&&VAR!=4){float g=expf(-(p.x*p.x)/(2*2.2f*2.2f))*ss(.3f,1.6f,p.y)*ss(5.5f,2.2f,p.y);return .55f*g;}
 if(SC==15&&m==13&&p.y>1.2f)return .035f;
 if(m!=14)return 0;
 if(SC==15){if(p.z>11.4f)return .11f+.06f*sinf(p.y*1.3f+T*.7f);float best=0;for(int i=0;i<6;i++){float x=-3.75f+i*1.5f;if(fabsf(p.x-x)<.2f)best=SPOT[i]*14;}return best;}
 if(SC==16&&ECRAN){float X=(p.x+.76f)/1.52f*ECW,Y=(1.55f-p.y)/.86f*ECH;float v=tex(ECRAN,ECW,ECH,X,Y);float sl=.92f+.08f*sinf(Y*2.2f);return (.25f+v*2.2f)*TVF*sl;}
 return 0;}
static void setup_m(float T){shake(T);if(!SMI)SMI=ld("smiley.f32",0);if(!ECRAN){FILE*f=fopen("ecran.f32","rb");if(f){fclose(f);ECRAN=ld("ecran.f32",0);}}
 memset(&HOSTF,0,sizeof HOSTF);memset(&WATCH,0,sizeof WATCH);memset(&YOU,0,sizeof YOU);HOSTF.pos=V(0,1e3f,0);WATCH.pos=V(0,1e3f,0);YOU.pos=V(0,1e3f,0);HOSTF.k=1;WATCH.k=1;YOU.k=1;HTEMP=0;
 LEAN=0;CURL=0;CARD=0;DOORA=0;TVF=1;ZB=0;for(int i=0;i<6;i++)SPOT[i]=1;
 if(SC==15){HOSTF.pos=V(0,.03f,8.3f);HOSTF.cy=-1;HOSTF.sy=0;HOSTF.bow=.02f;
  HOSTF.e[0]=V(-.32f,1.05f,.12f);HOSTF.w[0]=V(-.36f,.86f,.42f);HOSTF.e[1]=V(.32f,1.05f,.12f);HOSTF.w[1]=V(.36f,.86f,.42f);
  float lo=1;
  if(VAR==0){for(int i=0;i<6;i++){float t0=.05f+.13f*i;SPOT[i]=ss(t0,t0+.04f,T);}
   float u=eo(T/1.05f);v3 o=V(.3f-.2f*u,1.15f+.25f*u,-.8f+4.4f*u);cam(V(o.x+HX*.6f,o.y+HY*.6f,o.z),V(0,1.55f,8.3f),.03f*sinf(T*3),1.55f);NEARZ=.9f;}
  if(VAR==1||VAR==4){float z=ss(0,.13f,T);v3 o=VAR==4?V(-.2f,1.6f,3.2f):V(-1.85f,1.0f,5.55f);v3 ta=VAR==4?V(0,1.3f,8.3f):V(0,1.25f,8.3f);
   if(VAR==1)o=add(o,V(.08f*T,0,.05f*T));cam(V(o.x+HX*.5f,o.y+HY*.5f,o.z),VAR==1?V(0,1.45f,8.35f):ta,VAR==4?0:-.02f,VAR==4?1.1f:mix(1.9f,2.25f,z));NEARZ=VAR==4?0:1.1f;}
  if(VAR==2){LEAN=ss(.1f,1.4f,T);HTEMP=ss(0,.5f,T);
   float a=-.25f+.22f*T;v3 c=V(0,1.7f,8.3f);cam(V(c.x+1.55f*sinf(a)+HX*.3f,1.35f+HY*.3f,c.z-1.55f*cosf(a)),V(.03f,1.62f,8.35f),.05f,1.75f);NEARZ=.75f;}
  if(VAR==5){for(int i=0;i<6;i++){float t0=.15f+.17f*(5-i);SPOT[i]=1-ss(t0,t0+.04f,T);}lo=1-.75f*ss(1.15f,1.4f,T);cam(V(.1f+HX*.2f,1.65f+HY*.2f,3.3f-.35f*T),V(0,1.3f,8.35f),0,1.35f);NEARZ=1.4f;}
  if(VAR==6){LEAN=.2f;WATCH.pos=V(.31f,.48f,2.4f);WATCH.cy=1;WATCH.sy=0;WATCH.e[0]=V(-.22f,1.1f,.05f);WATCH.w[0]=V(-.24f,.82f,.08f);WATCH.e[1]=V(.22f,1.1f,.05f);WATCH.w[1]=V(.24f,.82f,.08f);
   cam(V(.5f+HX*.2f,2.25f+HY*.2f,-.7f+.3f*T),V(.3f,1.75f,6),0,1.6f);NEARZ=1.6f;}
  if(VAR==3){CARD=.11f*ss(.15f,1.25f,T);HOSTF.pos=V(0,1e3f,0);
   cam(V(.62f-.03f*T+HX*.06f,1.22f+HY*.06f,7.62f),V(.27f,.98f,7.78f),-.1f,1.8f);NEARZ=0;}
  // lumiere : contre-jour depuis le fond de la scene (une seule source principale), projecteurs de la rampe = halos et rayons
  LI(V(0,4.2f,11.2f),V(0,1.2f,7.5f),.94f,.86f,(VAR==3?150:VAR==2?160:VAR==6?220:170)*lo,(VAR==0?30:VAR==3?20:11)*lo,1);
  for(int i=0;i<((VAR==1||VAR==2)?3:VAR==5?0:4);i++){int s=i+1;float x=-3.75f+s*1.5f;LI(V(x,4.85f,6.45f),V(x*.25f,1.0f,8.3f),.992f,.982f,40*SPOT[s],28*SPOT[s],0);}
  LI(V(0,3.0f,2.0f),V(0,1.4f,0),-2,-3,VAR==2?.15f:VAR==1?.25f:.8f,0,0);if(VAR==1||VAR==2)LI(V(-2.2f,2.2f,6.8f),V(0,1.5f,8.4f),.985f,.96f,7,0,0);
  fogD=.05f;amb=.07f;bgG=0;TM=30;}
 if(SC==16){WATCH.pos=V(0,.06f,2.72f);WATCH.cy=1;WATCH.sy=0;WATCH.bow=.03f;WATCH.e[0]=V(-.34f,.92f,.12f);WATCH.w[0]=V(-.4f,.76f,.3f);WATCH.e[1]=V(.34f,.92f,.12f);WATCH.w[1]=V(.4f,.76f,.3f);
  TVF=.85f+.15f*sinf(T*23)*sinf(T*7.1f)+.1f*(sinf(T*3.3f)>.6f);
  if(VAR==0){float z=ss(.9f,1.03f,T);v3 o=V(-1.05f+.1f*T,1.3f+HY*.4f,.55f+.25f*T+1.6f*z);cam(V(o.x+HX*.4f,o.y,o.z),V(0,1.12f,5.6f),.02f,mix(1.35f,1.55f,z));NEARZ=.7f;}
  if(VAR==1){v3 o=V(-.2f+.05f*T+HX*.15f,1.97f+HY*.15f,1.7f+.07f*T);cam(o,V(.12f,1.15f,5.6f),-.04f,1.6f);NEARZ=.9f;}
  if(VAR==2){CURL=ss(.15f,1.0f,T);v3 o=V(.8f+HX*.05f,1.04f+HY*.05f,3.42f-.02f*T);cam(o,V(.41f,.86f,3.02f),-.05f,2.2f);NEARZ=.0f;}
  LI(V(0,1.12f,5.5f),V(0,1.0f,2.0f),.3f,-.4f,7.5f*TVF,1.0f*TVF,1);LI(V(-4.5f,1.9f,2.6f),V(0,.3f,2.6f),.95f,.85f,1.2f,.3f,1);
  fogD=.06f;amb=.08f;bgG=0;TM=14;}
 if(SC==17){float u=ss(0,1.4f,T);DOORA=.38f;
  v3 o=V(-.55f+.1f*u,1.3f,-2.2f+1.6f*eo(T/1.4f));float yaw=-.12f*(1-u);if(VAR==0)cam(V(o.x+HX*.4f*(1-u)+(T>1.45f?.012f*hit(T,1.45f,9)*sinf(T*70):0),o.y+HY*.3f,o.z),V(sinf(yaw)*8+.1f,1.45f,8),.0f,1.45f);NEARZ=1.6f;
  float sw=-.35f*(1-u);v3 hl=add(o,V(.9f,-.55f,.5f));v3 tg=V(8*sinf(sw)+.2f,1.5f,8);
  if(VAR==0){LI(add(hl,V(-.6f,0,0)),tg,.975f,.93f,190,45,1);LI(add(hl,V(.6f,0,0)),add(tg,V(.6f,0,0)),.975f,.93f,190,45,1);}
  if(VAR==1){YOU.pos=V(2.4f,0,8.75f);YOU.cy=-1;YOU.sy=0;YOU.e[0]=V(-.22f,1.1f,.05f);YOU.w[0]=V(-.24f,.82f,.08f);YOU.e[1]=V(.22f,1.1f,.05f);YOU.w[1]=V(.24f,.82f,.08f);
   cam(V(3.0f-.06f*T+HX*.2f,1.5f+HY*.2f,5.4f+.12f*T),V(2.4f,1.6f,8.2f),.02f,2.0f);NEARZ=.9f;LI(V(2.4f,1.9f,9.4f),V(2.6f,.3f,4.5f),.6f,.3f,30,6,1);}
  if(VAR==2){DOORA=.38f;YOU.pos=V(-.15f,0,2.3f+.55f*T);YOU.cy=1;YOU.sy=0;YOU.wa=.45f;YOU.wp=T*7.5f;YOU.e[0]=V(-.22f,1.1f,.05f);YOU.w[0]=V(-.24f,.82f,.08f);YOU.e[1]=V(.22f,1.1f,.05f);YOU.w[1]=V(.24f,.82f,.08f);
   cam(V(.25f+HX*.3f,1.05f+HY*.3f,.6f+.45f*T),V(-.1f,1.35f,8),0,1.35f);NEARZ=.0f;float a=T*4.6f;v3 lp=V(-3.6f,1.25f,3.7f);LI(lp,add(lp,V(5*cosf(a),-.4f,5*sinf(a))),.93f,.85f,160,35,1);LI(V(0,2.9f,7.2f),V(0,.5f,6.5f),.5f,.2f,14,3,1);}
  if(VAR==3){cam(V(-2.3f+HX*.05f,1.22f+HY*.05f,4.3f+.04f*T),V(-2.88f,1.12f,4.82f),.03f,1.9f);NEARZ=.0f;LI(V(-1.2f,2.8f,3.6f),V(-2.9f,1.1f,4.8f),.92f,.85f,40,8,1);}
  fogD=.035f;amb=.05f;bgG=.12f;TM=40;}
 if(SC>=60){setup_b(T);return;}if(SC>=40){setup_n(T);return;}if(SC>=30){setup_s(T);return;}
 if(SC>=20){setup_m2(T);return;}
 if(SC==18){CLKS=floorf(T+.0f)+20;
  if(VAR==0){float u=T<.9f?eo(T/.9f)*.8f:.8f+.2f*ss(.9f,3.2f,T);v3 o=V(.25f,1.55f,.1f+3.1f*u);cam(V(o.x+HX*.4f,o.y+HY*.4f,o.z),V(-.05f,1.35f,7.4f),.01f*sinf(T),1.45f);NEARZ=.8f;
   LI(V(.2f,.9f,-7),V(0,1.0f,5),.985f,.95f,600,140,1);}
  if(VAR==1){DOORA=-1.15f*ss(.3f,2.6f,T);v3 o=V(.3f+HX*.2f,1.4f+HY*.2f,6.2f+.2f*T);cam(o,V(-.05f,1.2f,9.5f),.0f,1.45f);NEARZ=.5f;
   LI(V(.2f,.9f,-7),V(0,1.0f,5),.985f,.95f,220,70,1);}
  if(VAR==3){DOORA=-1.3f;YOU.pos=V(-.02f,0,7.0f+.3f*ss(0,1.4f,T));YOU.cy=1;YOU.sy=0;YOU.bow=.02f;YOU.e[0]=V(-.22f,1.1f,.05f);YOU.w[0]=V(-.24f,.82f,.08f);YOU.e[1]=V(.22f,1.12f,.08f);YOU.w[1]=V(.25f,.86f,.18f);
   v3 o=V(.3f+HX*.2f,1.15f+HY*.2f,10.0f-.15f*T);cam(o,V(-.05f,1.25f,7.3f),.03f,1.4f);NEARZ=.0f;LI(V(.2f,.9f,-7),V(0,1.0f,5),.985f,.95f,320,90,1);}
  if(VAR==4){DOORA=-1.3f;cam(V(.3f+HX*.2f,.5f+HY*.2f,9.55f+.12f*T),V(0,1.05f,11.4f),.02f,1.45f);NEARZ=.0f;}
  if(VAR==5){YOU.pos=V(-.05f,0,1.6f+1.1f*T);YOU.cy=1;YOU.sy=0;YOU.wa=.55f;YOU.wp=T*8;YOU.e[0]=V(-.22f,1.1f,.05f);YOU.w[0]=V(-.24f,.82f,.08f);YOU.e[1]=V(.22f,1.1f,.05f);YOU.w[1]=V(.24f,.82f,.08f);
   cam(V(.1f+HX*.4f,1.5f+HY*.4f,6.6f),V(0,1.2f,0),.0f,1.45f);NEARZ=.0f;LI(V(.2f,.9f,-7),V(0,1.0f,5),.985f,.95f,600,140,1);}
  if(VAR==6){cam(V(1.9f+HX*.15f,1.25f+HY*.15f,9.0f+.05f*T),V(-2.3f,1.35f,10.05f),.0f,1.35f);NEARZ=.0f;}
  if(VAR==2){float z=ss(.48f,.6f,T);DOORA=-1.3f;v3 o=V(.0f+HX*(1+3*hit(T,.5f,5)),1.42f+HY*(1+3*hit(T,.5f,5)),9.75f+.05f*T);cam(o,V(0,1.43f,11.5f),.0f,mix(1.3f,1.5f,z));NEARZ=0;}
  {float sw=VAR==2?sinf(T*.6f)*.35f:0;if(VAR==6){LI(V(-3.5f,1.5f,10.0f),V(1.0f,1.0f,9.6f),.9f,.8f,160,40,1);}else{LI(V(-6.0f,1.6f,8.0f+sw),V(0,1.4f,11.5f),.95f,.89f,VAR==2?220:200,VAR==2?35:30,1);}}
  fogD=getenv("FOG0")?0:.045f;amb=.06f;bgG=0;TM=24;}
}
static void fx_m(float*im,float*dp){if(SC>=60){fx_b(im,dp);return;}if(SC>=40){fx_n(im,dp);return;}if(SC>=30){fx_s(im,dp);return;}if(SC>=20){fx_m2(im,dp);return;}
 if(getenv("FOG0"))return;
 if(SC==15){for(int i=0;i<6;i++){float x=-3.75f+i*1.5f;v3 c=V(x,4.95f,6.5f);v3 dd=nrm(sub(V(x*.25f,1.0f,8.3f),c));if(SPOT[i]>0)splat(im,dp,add(c,mul(dd,.2f)),.1f,.8f*SPOT[i],1);}dust(im,dp,V(0,2.4f,6),3.0f,320,.4f);}
 if(SC==16)dust(im,dp,V(0,1.3f,3.5f),1.8f,220,.35f);
 if(SC==17)dust(im,dp,V(0,1.4f,4),3.0f,160,.25f);
 if(SC==18)dust(im,dp,V(0,1.5f,VAR==2?10.5f:4),1.6f,200,.35f);
}
