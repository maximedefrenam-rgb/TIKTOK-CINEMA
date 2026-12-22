// DECORS 20 a 22 (episode 02, Mentalist, la suite). Une seule lumiere principale par plan, 3 couches.
// SC 20 bureau de police la nuit : grandes fenetres a stores au fond (lumiere de la ville = lumiere principale),
//   bureaux, lampes, ecrans, classeurs, machine a cafe, canape en cuir. Policiers en silhouette.
//   VAR 0 gros plan : l'insigne pose sur un bureau      VAR 1 plongee : toi allonge sur le canape, tasse de the, flics autour
//   VAR 2 gros plan : dossiers fermes + tasse de the, la cuillere tourne   VAR 3 un inconnu parmi les flics, pres des fenetres
//   VAR 4 toi sur le canape, vu de loin entre les pieds des bureaux, quelqu'un te regarde depuis la fenetre
//   VAR 5 toi assis sur le canape, une silhouette juste derriere toi tourne la tete ; petit smiley rouge sur la vitre
// SC 21 salle d'interrogatoire : table, deux chaises, lampe suspendue (lumiere principale), miroir sans tain, camera, porte.
//   VAR 0 l'alliance qu'on tourne   VAR 1 la main qui tremble   VAR 2 le regard qui fuit (la tete se detourne)
//   VAR 3 par-dessus l'epaule du suspect : toi en face   VAR 4 vue de la camera de surveillance
//   VAR 5 le suspect craque (s'effondre sur la table)   VAR 6 toi, renverse dans ta chaise, calme
// SC 22 mur d'indices : photos, coupures de journaux, plan, punaises, fils rouges qui dessinent un smiley geant.
//   VAR 0 une seule photo, la camera recule vite   VAR 1 le mur entier, ta silhouette devant   VAR 2 le smiley sur une photo
static float HEADY,PITCH,TREM,RING,SPOON;static Fig COPS[4],STR;
// --- personnage assis (repere du presentateur : face -z, assise (0,.45,8.35), sol a .45) place en O, tourne de a
static v3 toSeat(v3 p,v3 O,float a){v3 q=sub(p,O);float c=cosf(a),s=sinf(a);return V(q.x*c-q.z*s,q.y+.45f,q.x*s+q.z*c+8.35f);}
static float seated(v3 p,int*mm,v3 O,float a){v3 l=toSeat(p,O,a);
 if(PITCH>0&&l.y>1.1f){float c=cosf(PITCH),s=sinf(PITCH);float y=l.y-1.1f,z=l.z-8.47f;l.y=1.1f+y*c-z*s;l.z=8.47f+y*s+z*c;}
 if(HEADY!=0&&l.y>1.72f){float c=cosf(HEADY),s=sinf(HEADY);float x=l.x,z=l.z-8.48f;l.x=x*c-z*s;l.z=8.48f+x*s+z*c;}
 return hostSeat(l,mm);}
static float chairL(v3 p,v3 O,float a){v3 l=toSeat(p,O,a);l.y-=.45f;l.z-=8.35f;
 float d=box(l,V(0,.55f,.05f),V(.25f,.025f,.24f),.01f);d=mn(d,box(l,V(0,.95f,.3f),V(.24f,.3f,.02f),.01f));
 d=mn(d,box(V(fabsf(l.x),l.y,fabsf(l.z-.05f)),V(.22f,.27f,.2f),V(.018f,.27f,.018f),.0f));return d;}
// --- toi allonge sur le canape (la tete vers +x), bras croises, tasse posee sur la poitrine
static float lying(v3 p,int*mm,v3 O){v3 q=sub(p,O);if(fabsf(q.x)>1.1f||q.y>.6f||fabsf(q.z)>.45f)return 1e9f;float d=1e9f;
 float tor=ell(q,V(.25f,.17f,0),V(.33f,.11f,.19f));tor=smin(tor,cap(q,V(-.1f,.13f,0),V(.55f,.15f,0),.12f,.13f),.06f);
 float hd=ell(q,V(.78f,.2f,0),V(.11f,.1f,.09f));hd=smin(hd,ell(q,V(.8f,.24f,-.01f),V(.115f,.08f,.1f))+.008f*sinf(q.x*90+q.z*80)*sinf(q.y*95),.02f);
 v3 m=V(q.x,q.y,fabsf(q.z));float lg=mn(cap(m,V(-.12f,.12f,.1f),V(-.6f,.18f,.1f),.085f,.07f),cap(m,V(-.6f,.18f,.1f),V(-1.0f,.12f,.11f),.06f,.05f));
 lg=mn(lg,ell(m,V(-1.04f,.18f,.11f),V(.04f,.07f,.045f)));
 float ar=mn(cap(m,V(.5f,.17f,.2f),V(.28f,.25f,.18f),.06f,.055f),cap(m,V(.28f,.25f,.18f),V(.38f,.31f,.02f),.055f,.05f));
 U(smin(smin(tor,hd,.04f),ar,.03f),3);U(lg,3);
 {float col=mx(cap(m,V(.6f,.22f,.05f),V(.64f,.26f,.08f),.014f,.012f),-1);U(col,13);}
 {v3 c=V(.36f,.36f,0);float cup=mx(cap(q,c,add(c,V(0,.07f,0)),.04f,.045f),-(cap(q,add(c,V(0,.015f,0)),add(c,V(0,.09f,0)),.034f,.04f)));
  cup=mn(cup,mx(fabsf(len(sub(q,add(c,V(0,.035f,.055f))))-.022f)-.005f,fabsf(q.x-c.x)-.005f));U(cup,13);
  U(mx(ell(q,add(c,V(0,-.005f,0)),V(.08f,.008f,.08f)),-1),13);}
 return d;}
// --- carte de police : ecusson + etui en cuir
static float badge(v3 p,v3 c){if(len(sub(p,c))>.2f)return len(sub(p,c))-.15f;v3 q=sub(p,c);float w=box(q,V(.0f,.004f,0),V(.06f,.004f,.09f),.004f);
 float s=mx(box(q,V(0,.012f,-.02f),V(.035f,.004f,.04f),.0f),len(V(q.x,0,q.z+.0f))-.055f);s=mn(s,mx(len(V(q.x,0,q.z+.055f))-.036f,fabsf(q.y-.012f)-.004f));
 return mn(w,s);}
// --- fils rouges du mur d'indices (dans le plan du mur z = 3.98) : un smiley geant + quelques fils entre photos
static int NP;static float PX[64],PY[64];static int SA[96],SB[96],NS;
static void initPins(void){if(NP)return;float cx=0,cy=1.62f,R=1.02f;
 for(int i=0;i<18;i++){float a=i*6.2832f/18;PX[NP]=cx+R*cosf(a)*.92f;PY[NP]=cy+R*sinf(a);NP++;}
 for(int i=0;i<18;i++){SA[NS]=i;SB[NS]=(i+1)%18;NS++;}
 int e0=NP;PX[NP]=-.32f;PY[NP]=2.02f;NP++;PX[NP]=-.3f;PY[NP]=1.78f;NP++;PX[NP]=.3f;PY[NP]=2.02f;NP++;PX[NP]=.32f;PY[NP]=1.78f;NP++;
 SA[NS]=e0;SB[NS]=e0+1;NS++;SA[NS]=e0+2;SB[NS]=e0+3;NS++;
 int m0=NP;for(int i=0;i<9;i++){float a=3.55f+i*(2.31f/8);PX[NP]=cx+.62f*cosf(a);PY[NP]=cy+.06f+.6f*sinf(a);NP++;}
 for(int i=0;i<8;i++){SA[NS]=m0+i;SB[NS]=m0+i+1;NS++;}
 (void)m0;}
static float threads(float x,float y){float d=1e9f;for(int k=0;k<NS;k++){float ax=PX[SA[k]],ay=PY[SA[k]],bx=PX[SB[k]],by=PY[SB[k]];
  float vx=bx-ax,vy=by-ay,h=cl(((x-ax)*vx+(y-ay)*vy)/(vx*vx+vy*vy),0,1);float dx=x-ax-vx*h,dy=y-ay-vy*h;d=mn(d,dx*dx+dy*dy);}return sqrtf(d);}
static float photoAt(float x,float y,float*al){// renvoie la distance au bord d'une photo (<0 dedans), al = teinte
 float best=1e9f;*al=0;
 for(int i=0;i<NP;i++){float hw=.075f+.02f*hash(i*7),hh=.06f+.02f*hash(i*13);float dx=fabsf(x-PX[i]-.0f)-hw,dy=fabsf(y-PY[i]+.07f)-hh;float e=mx(dx,dy);if(e<best){best=e;*al=.35f+.35f*hash(i*31);}}
 for(int k=0;k<40;k++){float px=-2.5f+5.0f*hash(k*17+3),py=.5f+2.3f*hash(k*29+5);float hw=.07f+.06f*hash(k*41),hh=.05f+.07f*hash(k*43);float e=mx(fabsf(x-px)-hw,fabsf(y-py)-hh);if(e<best){best=e;*al=(k&3)==0?.6f:.3f+.3f*hash(k*7);}}
 return best;}
static float map_bureau(v3 p,int*mm){float d=1e9f;
 U(p.y,1);{float a=box(p,V(0,1.5f,4),V(4.2f,1.5f,5.2f),0);float win=box(V(rep(p.x,1.6f),p.y,p.z),V(0,1.75f,9.2f),V(.7f,.85f,.4f),0);if(fabsf(p.x)<3.9f)a=mn(a,win);U(-a,2);}
 // stores (lattes horizontales) devant les fenetres
 if(fabsf(p.x)<3.9f&&p.z>8.9f&&p.z<9.3f){float sl=mx(fabsf(rep(p.y-1.75f,.075f))-.006f,box(V(rep(p.x,1.6f),p.y,p.z),V(0,1.75f,9.12f),V(.7f,.85f,.012f),0));U(sl,11);}
 // fond de ville derriere les fenetres (emissif)
 U(9.62f-p.z+0*p.x,14);
 // bureaux (2 rangees), ecrans, lampes, papiers, chaises
 for(int r=0;r<2;r++){float z0=2.6f+r*2.3f;float px=fabsf(p.x)-1.8f;v3 q=V(px,p.y,p.z-z0);
  U(box(q,V(0,.74f,0),V(.75f,.025f,.4f),.01f),11);U(box(V(q.x,q.y,fabsf(q.z)),V(-.7f,.36f,.35f),V(.025f,.36f,.025f),0),11);U(box(V(q.x,q.y,fabsf(q.z)),V(.7f,.36f,.35f),V(.025f,.36f,.025f),0),11);
  U(box(q,V(.2f,1.0f,.28f),V(.22f,.15f,.015f),.01f),4);U(cap(q,V(.2f,.77f,.28f),V(.2f,.86f,.28f),.02f,.02f),4);
  U(cap(q,V(-.55f,.77f,.2f),V(-.55f,1.05f,.1f),.01f,.01f),4);U(cap(q,V(-.55f,1.05f,.1f),V(-.45f,1.02f,-.02f),.04f,.06f),4);
  U(box(q,V(-.2f,.77f,-.1f),V(.12f,.006f,.16f),.002f),13);U(box(q,V(.05f,.775f,-.15f),V(.1f,.012f,.13f),.002f),12);
  U(box(q,V(.1f,.48f,-.65f),V(.22f,.03f,.22f),.02f),12);U(box(q,V(.1f,.8f,-.85f),V(.22f,.28f,.03f),.02f),12);U(cap(q,V(.1f,.05f,-.65f),V(.1f,.45f,-.65f),.025f,.025f),4);}
 // classeurs a gauche, machine a cafe, tableau en liege
 {float c=box(V(p.x,p.y,rep(p.z-1.5f,.65f)),V(-3.85f,.65f,0),V(.3f,.65f,.3f),.01f);if(p.z>.8f&&p.z<4.6f)U(c,4);
  if(p.z>.8f&&p.z<4.6f){float dr=fabsf(rep(p.y-.33f,.32f))-.006f;U(mx(dr,box(V(p.x,p.y,rep(p.z-1.5f,.65f)),V(-3.54f,.65f,0),V(.01f,.62f,.28f),0)),11);}}
 U(box(p,V(3.85f,1.1f,1.5f),V(.25f,.35f,.22f),.02f),4);U(box(p,V(3.95f,1.6f,3.2f),V(.04f,.55f,.9f),.01f),11);
 // canape en cuir (le long des fenetres, face a la piece)
 {v3 q=sub(p,V(-2.3f,0,7.75f));float s=box(q,V(0,.32f,0),V(1.05f,.14f,.42f),.08f);s=mn(s,box(q,V(0,.66f,.36f),V(1.05f,.3f,.12f),.1f));
  s=mn(s,box(V(fabsf(q.x),q.y,q.z),V(1.07f,.5f,0),V(.12f,.28f,.42f),.08f));s+=.004f*sinf(q.x*14)*(s<.01f);U(s,12);}
 // policiers / inconnu
 for(int i=0;i<4;i++)if(COPS[i].pos.y<100)U(figX(p,&COPS[i],3),3);
 if(STR.pos.y<100)U(figX(p,&STR,0),3);
 if(VAR==1||VAR==4)U(lying(p,mm,V(-2.3f,.46f,7.6f)),3);
 if(VAR==5)U(seated(p,mm,V(-2.3f,-.1f,7.45f),0),3);
 if(VAR==0){{v3 q=sub(p,V(1.7f,.77f,2.55f));float w=box(q,V(0,.004f,0),V(.06f,.004f,.09f),.004f);U(w,12);
  float sh=mx(box(q,V(0,.011f,-.02f),V(.034f,.003f,.04f),.0f),len(V(q.x,0,q.z+.0f))-.055f);U(sh,13);U(mx(len(V(q.x,0,q.z+.0f))-.016f,fabsf(q.y-.0145f)-.0015f),4);}U(box(p,V(1.95f,.79f,2.5f),V(.11f,.02f,.15f),.004f),12);U(cap(p,V(1.5f,.775f,2.4f),V(1.62f,.775f,2.62f),.006f,.006f),4);
  {v3 c=V(2.2f,.765f,2.75f);U(mx(cap(p,c,add(c,V(0,.1f,0)),.04f,.045f),-cap(p,add(c,V(0,.02f,0)),add(c,V(0,.12f,0)),.034f,.04f)),13);}}
 if(VAR==2){// dossiers fermes + tasse et soucoupe, cuillere qui tourne
  for(int i=0;i<6;i++)U(box(p,V(-1.55f+.01f*sinf(i*2.f),.785f+i*.022f,4.7f+.012f*sinf(i*3.f)),V(.17f,.009f,.12f),.002f),i&1?12:13);
  v3 c=V(-1.95f,.77f,4.75f);U(mx(ell(p,c,V(.09f,.008f,.09f)),-1),13);float cup=mx(cap(p,add(c,V(0,.01f,0)),add(c,V(0,.08f,0)),.04f,.046f),-cap(p,add(c,V(0,.02f,0)),add(c,V(0,.1f,0)),.035f,.041f));U(cup,13);
  U(mx(ell(p,add(c,V(0,.065f,0)),V(.037f,.003f,.037f)),-1),12);
  {float a=SPOON;v3 b=add(c,V(.018f*cosf(a),.06f,.018f*sinf(a)));U(cap(p,b,add(b,V(.03f*cosf(a)+.01f,.13f,.03f*sinf(a))),.004f,.004f),4);}}
 return d;}
// ---------------- SC 21 : salle d'interrogatoire
static float map_interro(v3 p,int*mm){float d=1e9f;
 U(p.y,1);U(-box(p,V(0,1.3f,2.2f),V(2.2f,1.3f,2.25f),0),2);
 U(box(p,V(2.18f,1.35f,2.2f),V(.02f,.7f,1.4f),.0f),4);                                   // miroir sans tain
 U(box(p,V(2.15f,1.35f,2.2f),V(.05f,.75f,1.46f),.01f),11);
 U(box(p,V(-1.1f,1.0f,4.43f),V(.45f,1.0f,.03f),.0f),11);U(ell(p,V(-.75f,1.0f,4.39f),V(.03f,.03f,.03f)),4);  // porte
 U(box(p,V(1.95f,2.45f,4.25f),V(.12f,.07f,.14f),.02f),4);U(cap(p,V(1.95f,2.45f,4.1f),V(1.95f,2.45f,4.0f),.03f,.025f),4);   // camera
 U(box(p,V(0,.74f,2.2f),V(.62f,.025f,.42f),.01f),11);U(box(V(fabsf(p.x),p.y,fabsf(p.z-2.2f)),V(.56f,.36f,.36f),V(.025f,.36f,.025f),0),4);  // table
 U(cap(p,V(0,2.6f,2.2f),V(0,2.25f,2.2f),.008f,.008f),4);{float sh=mx(mx(cap(p,V(0,2.2f,2.2f),V(0,2.32f,2.2f),.2f,.06f),-(cap(p,V(0,2.17f,2.2f),V(0,2.3f,2.2f),.19f,.05f))),2.21f-p.y);U(sh,4);}
 U(box(p,V(-.3f,.775f,2.05f),V(.15f,.01f,.11f),.002f),13);U(box(p,V(-.28f,.79f,2.07f),V(.14f,.004f,.1f),.002f),12);   // dossier ouvert, photos
 {v3 c=V(.35f,.765f,2.1f);U(mx(cap(p,c,add(c,V(0,.11f,0)),.035f,.042f),-cap(p,add(c,V(0,.015f,0)),add(c,V(0,.13f,0)),.03f,.037f)),13);}
 U(chairL(p,V(0,0,2.85f),0),11);U(chairL(p,V(0,0,1.55f),3.14159f),11);
 U(seated(p,mm,V(0,0,2.85f),0),3);
 if(VAR==3||VAR==6||VAR==4){float sv=PITCH;(void)sv;U(hostSeat(toSeat(p,V(0,0,1.55f),3.14159f),mm),3);}
 if(VAR==0||VAR==1){v3 w=V(.1f+TREM,.79f,2.5f);U(hand(p,w,V(-.05f,0,-.99f),V(0,1,0),.15f,1.05f),3);U(cap(p,w,V(.15f,.8f,2.75f),.042f,.046f),3);
  if(VAR==0){v3 r=add(w,V(.012f,.002f,-.115f));v3 q=sub(p,r);float a=RING;q=V(q.x,q.y*cosf(a)-q.z*sinf(a),q.y*sinf(a)+q.z*cosf(a));U(mx(fabsf(sqrtf(q.x*q.x+q.y*q.y)-.0115f)-.0028f,fabsf(q.z)-.004f),4);
   v3 w2=V(-.05f,.82f,2.45f);U(hand(p,w2,V(.6f,-.1f,-.8f),V(0,1,0),.6f,1.0f),3);U(cap(p,w2,V(-.25f,.84f,2.7f),.042f,.046f),3);}}
 return d;}
// ---------------- SC 22 : mur d'indices
static float map_mur(v3 p,int*mm){float d=1e9f;initPins();
 U(p.y,1);U(-box(p,V(0,1.4f,1.8f),V(3.0f,1.4f,2.2f),0),2);
 {float ph=1e9f;if(p.z>3.9f){float al;ph=photoAt(p.x,p.y,&al);U(mx(ph,3.996f-p.z),13);(void)al;}
  (void)ph;}
 for(int i=0;i<NP;i++)U(ell(p,V(PX[i],PY[i],3.985f),V(.012f,.012f,.012f)),4);
 U(box(p,V(1.9f,.4f,3.4f),V(.6f,.4f,.35f),.02f),11);U(box(p,V(1.8f,.82f,3.4f),V(.2f,.02f,.15f),.004f),13);       // bureau, papiers
 U(box(p,V(-2.2f,.75f,3.3f),V(.35f,.02f,.4f),.01f),11);U(box(V(p.x,p.y,fabsf(p.z-3.3f)),V(-2.2f,.37f,.35f),V(.3f,.37f,.02f),0),11);
 {float sw=.12f*sinf(T*1.3f);v3 b=V(.0f+sw,2.62f,2.2f);U(cap(p,V(0,2.8f,2.2f),b,.006f,.006f),4);U(ell(p,b,V(.03f,.04f,.03f)),14);}
 if(YOU.pos.y<100)U(figX(p,&YOU,0),3);
 return d;}
static float map_m2(v3 p,int*mm){return SC==20?map_bureau(p,mm):SC==21?map_interro(p,mm):map_mur(p,mm);}
static float paint_m2(v3 p){
 if(SC==22){if(p.z<3.95f)return 0;initPins();float t=threads(p.x,p.y);float c=ss(.007f,.003f,t);
  if(VAR==2&&SMI){float h=.15f,w=h*500/683.f,cx=.18f,cy=1.95f;float X=(p.x-cx+w*.5f)/w*500,Y=(cy+h*.5f-p.y)/h*683;if(X>0&&Y>0&&X<499&&Y<682)c=mx(c,tex(SMI,500,683,X,Y));}
  return c;}
 if(SC==20&&VAR==5&&SMI&&p.z>9.1f){float h=.3f,w=h*500/683.f,cx=-1.25f,cy=1.75f;float X=(p.x-cx+w*.5f)/w*500,Y=(cy+h*.5f-p.y)/h*683;if(X>0&&Y>0&&X<499&&Y<682)return tex(SMI,500,683,X,Y)*.9f;}
 return 0;}
static float alb_m2(v3 p,v3 n,int m,float al){
 if(SC==22&&m==13&&p.z>3.9f){float a;photoAt(p.x,p.y,&a);al=a;float lx=fabsf(rep(p.y*1.0f,.018f));if(a>.55f)al*=lx<.004f?.4f:1;else al*=.6f+.4f*ss(-.5f,.5f,sinf(p.x*40+p.y*23)*sinf(p.y*31));}
 if(m==2)al=SC==21?.22f:.17f;
 if(m==1)al=SC==21?.12f:.09f;
 if(SC==20&&m==12)al=.12f;
 float c=paint_m2(p);if(c>0)al=mix(al,.95f,c);
 return al;}
static float emis_m2(v3 p,v3 r,int m){if(m!=14)return 0;
 if(SC==20){float b=.55f+.25f*sinf(p.x*.7f+1.3f);float bx=rep(p.x,.23f),by=rep(p.y,.19f);float wnd=(fabsf(bx)<.07f&&fabsf(by)<.05f&&hash((unsigned)(floorf(p.x/.23f)*31+floorf(p.y/.19f)*17))>.55f)?.6f:0;
  return (b*ss(3.4f,.2f,p.y)+wnd)*.7f;}
 if(SC==22)return 2.5f;
 return 0;}
static void setup_m2(float T){initPins();HEADY=0;PITCH=0;TREM=0;RING=0;SPOON=0;for(int i=0;i<4;i++){memset(&COPS[i],0,sizeof(Fig));COPS[i].pos=V(0,1e3f,0);COPS[i].k=1;}memset(&STR,0,sizeof STR);STR.pos=V(0,1e3f,0);STR.k=1;
 if(SC==20){
  v3 cp[4]={V(-1.45f,0,6.85f),V(-3.1f,0,6.75f),V(-2.25f,0,6.35f),V(-.9f,0,7.6f)};
  if(VAR==1||VAR==4)for(int i=0;i<3;i++){COPS[i].pos=cp[i];v3 dv=nrm(sub(V(-2.3f,0,7.6f),cp[i]));COPS[i].cy=dv.z;COPS[i].sy=-dv.x;COPS[i].e[0]=V(-.22f,1.1f,.05f);COPS[i].w[0]=V(-.24f,.82f,.08f);COPS[i].e[1]=V(.22f,1.1f,.05f);COPS[i].w[1]=V(.24f,.82f,.08f);}
  if(VAR==0){float u=eo(T/1.5f);cam(V(1.5f+.06f*u+HX*.05f,1.02f-.04f*u+HY*.05f,2.3f+.05f*u),V(1.71f,.77f,2.56f),-.05f,2.4f);NEARZ=.0f;
   LI(V(1.2f,1.05f,2.45f),V(1.7f,.77f,2.55f),.85f,.7f,.5f,.05f,1);}
  if(VAR==1){float u=T;cam(V(-.55f-.12f*u+HX*.3f,1.55f-.05f*u+HY*.3f,7.35f+.05f*u),V(-2.4f,.75f,7.4f),.04f,1.35f);NEARZ=.0f;}
  if(VAR==2){SPOON=T*9;cam(V(-1.62f+HX*.05f,.98f+HY*.05f,4.35f+.04f*T),V(-1.85f,.8f,4.75f),.03f,1.9f);NEARZ=.0f;LI(V(-1.2f,1.2f,4.5f),V(-1.85f,.8f,4.75f),.8f,.6f,.5f,.05f,1);}
  if(VAR==3){for(int i=0;i<3;i++){v3 q=V(-1.2f+i*1.3f,0,1.2f+.5f*(i&1));COPS[i].pos=q;COPS[i].cy=1;COPS[i].sy=.25f*(i-1);COPS[i].e[0]=V(-.22f,1.1f,.05f);COPS[i].w[0]=V(-.24f,.82f,.08f);COPS[i].e[1]=V(.22f,1.1f,.05f);COPS[i].w[1]=V(.24f,.82f,.08f);}
   STR.pos=V(.55f,0,8.3f);float a=3.14159f*(1-ss(.4f,1.4f,T)*.9f);STR.cy=cosf(a);STR.sy=sinf(a);STR.e[0]=V(-.2f,1.12f,.02f);STR.w[0]=V(-.22f,.85f,.05f);STR.e[1]=V(.2f,1.12f,.02f);STR.w[1]=V(.22f,.85f,.05f);
   cam(V(.1f+HX*.3f,1.55f+HY*.3f,-.4f+.25f*T),V(.45f,1.35f,8.3f),0,1.6f);NEARZ=1.6f;}
  if(VAR==4){STR.pos=V(-2.0f,0,8.6f);STR.cy=-1;STR.sy=0;STR.e[0]=V(-.2f,1.12f,.02f);STR.w[0]=V(-.22f,.85f,.05f);STR.e[1]=V(.2f,1.12f,.02f);STR.w[1]=V(.22f,.85f,.05f);
   for(int i=0;i<3;i++)COPS[i].pos=V(0,1e3f,0);cam(V(.4f+.12f*T+HX*.2f,.55f+HY*.2f,1.7f+.15f*T),V(-2.1f,.8f,7.9f),0,1.5f);NEARZ=1.2f;}
  if(VAR==5){HEADY=0;STR.pos=V(-1.95f,0,8.05f);float a=3.14159f+(1-ss(.2f,1.6f,T))*1.2f;STR.cy=cosf(a);STR.sy=sinf(a);STR.e[0]=V(-.2f,1.12f,.02f);STR.w[0]=V(-.22f,.85f,.05f);STR.e[1]=V(.2f,1.12f,.02f);STR.w[1]=V(.22f,.85f,.05f);
   cam(V(-1.35f+HX*.15f,1.4f+HY*.15f,5.4f+.12f*T),V(-2.15f,1.3f,8.0f),.02f,1.45f);NEARZ=.0f;}
  LI(V(0,1.9f,9.45f),V(0,.4f,4.5f),.6f,.3f,VAR==0||VAR==2?40:520,VAR==0||VAR==2?4:30,1);LI(V(0,2.5f,2),V(0,1,6),-2,-3,.7f,0,0);
  fogD=.04f;amb=.06f;bgG=0;TM=22;}
 if(SC==21){float sw=.04f*sinf(T*1.1f);
  if(VAR==0){RING=T*5;cam(V(.32f+HX*.04f,.92f+HY*.04f,2.26f+.02f*T),V(.1f,.8f,2.42f),.1f,2.3f);NEARZ=.0f;}
  if(VAR==1){TREM=.004f*sinf(T*47)+.003f*sinf(T*31);cam(V(-.18f+HX*.04f,.95f+HY*.04f,2.18f+.03f*T),V(.1f,.79f,2.5f),-.08f,2.1f);NEARZ=.0f;}
  if(VAR==2){HEADY=ss(.1f,.9f,T)*1.1f;cam(V(.75f+HX*.06f,1.42f+HY*.06f,2.35f),V(0,1.32f,2.95f),0,2.0f);NEARZ=.0f;}
  if(VAR==3){cam(V(.35f+.04f*T+HX*.15f,1.25f+HY*.15f,3.55f-.05f*T),V(0,1.05f,1.5f),.02f,1.5f);NEARZ=.9f;}
  if(VAR==4){cam(V(1.95f-.05f*T,2.35f,4.05f-.05f*T),V(0,.8f,2.2f),.0f,1.25f+.1f*T);NEARZ=.0f;}
  if(VAR==5){PITCH=1.05f*ss(.35f,.75f,T);cam(V(1.3f+HX*(1+3*hit(T,.75f,6)),1.0f+HY*(1+3*hit(T,.75f,6)),2.95f),V(0,.95f,2.75f),0,1.6f);NEARZ=.0f;}
  if(VAR==6){cam(V(.1f+HX*.1f,.95f+HY*.1f,2.55f+.05f*T),V(0,1.25f,1.5f),0,1.55f);NEARZ=.6f;}
  LI(V(sw,2.16f,2.2f),V(sw*.5f,.7f,2.2f),.6f,.3f,45,5,1);LI(V(2.1f,1.6f,2.2f),V(0,1.1f,2.2f),.3f,0,3,.3f,0);LI(V(0,2.4f,.2f),V(0,1,3),-2,-3,.6f,0,0);
  fogD=.05f;amb=.05f;bgG=0;TM=14;}
 if(SC==22){
  if(VAR==0){float u=eo(T/1.4f);v3 tg=V(PX[4],PY[4]-.07f,3.99f);cam(V(tg.x+.05f+HX*.2f,tg.y+.02f+HY*.2f,3.75f-2.0f*u),V(tg.x*(1-u),tg.y*(1-u)+1.4f*u,3.99f),0,1.6f);NEARZ=.0f;}
  if(VAR==1){YOU.pos=V(.35f,0,1.45f+.05f*T);YOU.cy=1;YOU.sy=0;YOU.e[0]=V(-.22f,1.1f,.05f);YOU.w[0]=V(-.24f,.82f,.08f);YOU.e[1]=V(.22f,1.1f,.05f);YOU.w[1]=V(.24f,.82f,.08f);
   cam(V(.6f+HX*.2f,1.55f+HY*.2f,.5f-.25f*T),V(0,1.6f,3.99f),0,1.1f);NEARZ=.9f;}
  if(VAR==2){cam(V(.18f+HX*.03f,1.95f+HY*.03f,3.6f+.06f*T),V(.18f,1.95f,3.99f),0,1.6f+.2f*T);NEARZ=.0f;}
  LI(V(.12f*sinf(T*1.3f),2.51f,2.2f),V(0,1.6f,4),.2f,-.5f,VAR==1?7:5,VAR==1?1.5f:.6f,1);
  fogD=.05f;amb=.05f;bgG=0;TM=14;}
}
static void fx_m2(float*im,float*dp){if(getenv("FOG0"))return;
 if(SC==20)dust(im,dp,V(-1,1.5f,6),2.5f,200,.3f);if(SC==21)dust(im,dp,V(0,1.6f,2.2f),1.2f,220,.45f);if(SC==22)dust(im,dp,V(0,1.6f,2.8f),1.5f,180,.35f);}
