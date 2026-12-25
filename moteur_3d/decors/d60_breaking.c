// DECORS 60 a 75 (episode Breaking Bad). Vert (RMK) = les cinq chiffres et la fumee du camping-car seulement.
// SC 60 desert : route de sable, camping-car, mesas, poteaux.  VAR 0 il est seul, un pantalon vole  1 il titube de profil  2 de dos, la police a l'horizon
//   3 rembobinage  4 chiffre 4 vu du ciel  5 le camping-car efface le 4  6 le camping-car roule  7 recul, fumee verte  8 chiffre 5 dans la poussiere  9 de dos (plan 30)  10 l'arme vers le sol  11 entre ses jambes, la police arrive
// SC 61 lunettes en gros plan, gyrophares dans les verres (0, 1)     SC 62 classe : 0 du fond  1 avions en papier
// SC 63 dominos : 0 le premier tombe  1 le dernier vacille           SC 64 medecin : 0 chiffre 1 sur la radio  1 lui assis de dos  2 la tache
// SC 65 maison : 0 sa femme a la fenetre  1 factures  2 diner vu du dehors   SC 66 porte : 0 chiffre 2, elle explose  1 son ombre monte  2, 3 face a face  4 il domine
// SC 68 arriere de voiture : 0, 1 il hoche la tete                   SC 69 maison de l'eleve : 0 il saute  1 face a face  2 chiffre 3 dans les phares  3 le beau-frere
// SC 70 telephone decroche   SC 71 enveloppe sur le capot   SC 72 liasses   SC 73 l'ombre au chapeau   SC 74 deux hommes devant la porte   SC 75 photo de famille fissuree
static float*CHI;static Fig PR,EL,CO,CO2,FE;static v3 RVP;static float RVA,RVTI,RVPI,PANX,BQ[8],DAY,EXPL,B1,B2;static v3 SUND;static int OUTF;
static float dig(int n,float u,float v){float o=mx(fabsf(u)-.4f,fabsf(v)-.58f);if(o>0)return o+.06f;return tex(CHI,1500,400,(n-1)*300+cl(150+u*320,2,297),200-v*320)/320;}   // distance au chiffre n, hauteur 1, centre 0
static v3 rotY(v3 q,float a){float c=cosf(a),s=sinf(a);return V(q.x*c+q.z*s,q.y,-q.x*s+q.z*c);}
static void pers(Fig*G,v3 pos,float yaw,float k){memset(G,0,sizeof*G);G->pos=pos;G->cy=cosf(yaw);G->sy=sinf(yaw);G->k=k;G->e[0]=V(-.25f,1.13f,-.02f);G->w[0]=V(-.26f,.88f,.06f);G->e[1]=V(.25f,1.13f,-.02f);G->w[1]=V(.26f,.88f,.06f);}
static void bras(Fig*G,int s,v3 e,v3 w){G->e[s]=e;G->w[s]=w;}
// tete du prof : cheveux courts, moustache, lunettes ; masque a gaz releve sur le front
static float tete(v3 l,float bz,int masque){v3 q=sub(l,V(0,0,bz));v3 m=V(fabsf(q.x),q.y,q.z);
 float d=mx(ell(q,V(0,1.748f,-.016f),V(.091f,.086f,.106f)),1.7f-q.y+.55f*q.z)+.003f*sinf(q.x*110)*sinf(q.z*90);
 d=mn(d,ell(q,V(0,1.656f,.094f),V(.04f,.014f,.02f)));d=mn(d,ell(q,V(0,1.683f,.102f),V(.013f,.022f,.018f)));
 float x=m.x-.034f,y=q.y-1.708f;float r=fabsf(len(V(mx(fabsf(x)-.012f,0),mx(fabsf(y)-.006f,0),0))-.016f);d=mn(d,mx(r-.003f,fabsf(q.z-.104f)-.004f));d=mn(d,cap(m,V(.062f,1.712f,.1f),V(.084f,1.7f,.0f),.0035f,.0035f));
 if(masque){d=mn(d,ell(q,V(0,1.8f,.07f),V(.074f,.045f,.055f)));d=mn(d,cap(q,V(0,1.79f,.11f),V(0,1.775f,.16f),.026f,.024f));d=mn(d,mx(fabsf(ell(q,V(0,1.745f,-.01f),V(.097f,.095f,.112f)))-.006f,fabsf(q.y-1.77f+.35f*q.z)-.012f));}
 return d;}
static float prof(v3 p,const Fig*G,int slip,int*mm){float d=1e9f;if(G->pos.y>100)return d;float k=G->k;v3 l=figL(G,p);{float b=cap(l,V(0,.2f,0),V(0,1.7f,0),.75f,.75f);if(b>.3f)return b*k;}
 if(!slip){U(figX(p,G,3),3);U(smin(tete(l,G->bow,0)*k,1e3f,.01f),3);
  {v3 m=V(fabsf(l.x),l.y,l.z);U(cap(m,V(.02f,1.44f,.09f),V(.075f,1.18f,.125f),.012f,.016f)*k,3);}return d;}
 float b=fig(p,G);b+=.02f*k*ss(.8f,.68f,l.y)*ss(.1f,.2f,l.y);int bm=l.y>1.44f?3:l.y<.72f?41:l.y<.99f?42:41;if(fabsf(l.x)>.19f)bm=3;if(l.y>.99f&&(l.z<.05f||fabsf(l.x)>.12f))bm=44;U(b,bm);
 {float r=sqrtf(l.x*l.x+l.z*l.z*1.9f),h=cl((1.42f-l.y)/.75f,0,1);float w=.02f*sinf(atan2f(l.z,l.x)*7+T*9)*h;float R=mix(.17f,.27f,h*h)+w;float sh=mx(fabsf(r-R)-.008f,mx(l.y-1.44f,.70f+.05f*sinf(atan2f(l.z,l.x)*3+T*11)-l.y));
  sh=mx(sh,-mx(-l.z,fabsf(l.x)-(.045f+.1f*h)));U(sh*.6f*k,44);
  for(int s=0;s<2;s++){U(cap(l,V(s?.19f:-.19f,1.41f,0),G->e[s],.075f,.07f)*k,44);U(cap(l,G->e[s],mix3(G->e[s],G->w[s],.8f),.066f,.055f)*k,44);}
  v3 m=V(fabsf(l.x),l.y,l.z);U(cap(m,V(.03f,1.49f,.05f),V(.09f,1.43f,.07f),.014f,.018f)*k,44);
  U(mx(mx((sqrtf(l.x*l.x+l.z*l.z*2.2f)-.186f)*.7f,fabsf(l.y-.88f)-.1f),-1)*k,42);}
 U(tete(l,G->bow,1)*k,3);return G->wa>0?d*.55f:d;}
// l'eleve : bonnet, sweat large a capuche, jean trop grand
static float jeune(v3 p,const Fig*G){if(G->pos.y>100)return 1e9f;float d=fig(p,G);if(d>.4f)return d-.12f;float k=G->k;v3 l=figL(G,p);v3 m=V(fabsf(l.x),l.y,l.z);float e=1e9f;
 e=smin(ell(l,V(0,1.12f,0),V(.235f,.37f,.165f)),cap(m,V(0,1.4f,0),V(.17f,1.4f,0),.08f,.085f),.08f);e=smin(e,ell(l,V(0,1.5f,-.085f),V(.13f,.085f,.085f)),.03f);
 for(int s=0;s<2;s++){e=smin(e,cap(l,V(s?.2f:-.2f,1.38f,0),G->e[s],.088f,.08f),.03f);e=smin(e,cap(l,G->e[s],mix3(G->e[s],G->w[s],.85f),.08f,.068f),.02f);}
 e+=.006f*sinf(l.y*40+l.x*20);
 if(!(G->wa>0)){e=mn(e,cap(m,V(.09f,.86f,0),V(.115f,.12f,-.005f),.115f,.1f));}
 float bz=G->bow;e=mn(e,mx(ell(l,V(0,1.752f,-.012f+bz),V(.1f,.108f,.114f)),1.718f-l.y));e=mn(e,mx(ell(l,V(0,1.75f,-.012f+bz),V(.108f,.12f,.122f)),fabsf(l.y-1.728f)-.02f));e=mn(e,ell(l,V(0,1.683f,.1f+bz),V(.013f,.02f,.016f)));
 return mn(d,e*k);}
// le policier : massif, casquette, gilet, insigne et radio
static float flic(v3 p,const Fig*G,int*mm){float d=1e9f;if(G->pos.y>100)return d;float b=figX(p,G,1);if(b>.4f)return b-.12f;float k=G->k;v3 l=figL(G,p);v3 m=V(fabsf(l.x),l.y,l.z);
 float v=ell(l,V(0,1.2f,.0f),V(.25f,.3f,.185f));v=mx(smin(v,cap(m,V(.0f,1.4f,0),V(.19f,1.4f,0),.09f,.09f),.05f),-1);U(smin(b,v*k,.05f*k),3);
 for(int i=0;i<3;i++)U(box(V(fabsf(l.x),l.y,l.z),V(.09f,1.05f+.0f*i,.165f),V(.05f,.05f,.025f),.01f)*k,3);
 for(int s=0;s<2;s++)U(cap(l,V(s?.2f:-.2f,1.4f,0),G->e[s],.088f,.075f)*k,3);
 {v3 h=V(0,1.7f,G->bow);U(mn(ell(l,add(h,V(0,.085f,-.005f)),V(.128f,.045f,.135f)),mn(mx(len(V(l.x,0,l.z-G->bow+.005f))-.1f,fabsf(l.y-1.755f)-.03f),ell(l,add(h,V(0,.045f,.115f)),V(.085f,.013f,.07f))))*k,3);}
 U(mn(box(l,V(-.17f,1.36f,.1f),V(.025f,.045f,.02f),.005f),cap(l,V(-.185f,1.4f,.1f),V(-.19f,1.55f,.08f),.005f,.003f))*k,3);
 {v3 q=sub(l,V(.0f,1.13f,.205f));U(mx(star2(q.x,q.y,.062f,.5f)*.8f,fabsf(q.z)-.008f)*k,46);U(cap(m,V(.0f,1.19f,.205f),V(.07f,1.5f,.09f),.004f,.004f)*k,4);}
 return d;}
static float femme(v3 p,const Fig*G,float ventre){float d=fig(p,G);if(d>.45f)return d-.2f;float k=G->k;v3 l=figL(G,p);
 float y=cl((1.0f-l.y)/.55f,0,1);d=smin(d,mx((sqrtf(l.x*l.x+l.z*l.z*1.3f)-mix(.17f,.25f,y))*.75f,mx(l.y-1.05f,.42f-l.y))*k,.06f);
 if(ventre>0)d=smin(d,ell(l,V(0,1.04f,.11f),V(.15f,.19f,.15f*ventre))*k,.09f);
 {float h=ell(l,V(0,1.735f,-.012f+G->bow),V(.1f,.1f,.112f));h=smin(h,cap(l,V(0,1.68f,-.05f+G->bow),V(0,1.36f,-.1f),.09f,.115f)+.006f*sinf(l.x*80+l.y*9),.05f);d=smin(d,h*k,.012f);d=mn(d,ell(l,V(0,1.68f,.1f+G->bow),V(.011f,.018f,.014f))*k);}
 return d;}
static float pantalon(v3 p,v3 c,float a,float b){v3 q=sub(p,c);if(len(q)>1.3f)return len(q)-1.1f;float ca=cosf(a),sa=sinf(a);q=V(q.x*ca+q.y*sa,-q.x*sa+q.y*ca,q.z);q=rotY(q,b);float w=.07f*sinf(q.y*7+T*16);q.x+=w*.6f;q.z+=w;
 float d=smin(cap(q,V(-.07f,.32f,0),V(-.3f,-.5f,.03f),.115f,.085f),cap(q,V(.07f,.32f,0),V(.27f,-.42f,-.04f),.115f,.085f),.03f);d=mx(d,mx(q.y-.36f,-q.y-.5f));d=mx(d,fabsf(q.z)-.07f-.02f*sinf(q.y*20));d=mn(d,box(q,V(0,.34f,0),V(.18f,.03f,.075f),.02f));return d*.6f;}
// camping-car : avant vers -z
static v3 rvL(v3 p){v3 q=rotY(sub(p,RVP),RVA);float c=cosf(RVTI),s=sinf(RVTI);q=V(q.x*c+q.y*s,-q.x*s+q.y*c,q.z);c=cosf(RVPI);s=sinf(RVPI);return V(q.x,q.y*c-q.z*s,q.y*s+q.z*c);}
static float rv(v3 p,int*mm){float d=1e9f;if(RVP.y>100)return d;v3 q=rvL(p);float b=box(q,V(0,1.6f,0),V(1.5f,1.7f,4.6f),0);if(b>.6f)return b;v3 m=V(fabsf(q.x),q.y,q.z);
 float o=box(q,V(0,1.72f,.65f),V(1.12f,1.13f,2.75f),.13f);o=smin(o,box(q,V(0,2.42f,-2.4f),V(1.08f,.42f,.7f),.16f),.08f);o=smin(o,box(q,V(0,1.45f,-2.35f),V(1.0f,.75f,.55f),.12f),.06f);o=smin(o,box(q,V(0,.98f,-3.0f),V(.95f,.32f,.45f),.12f),.06f);U(o,40);
 U(box(q,V(0,1.68f,-2.9f),V(.85f,.27f,.03f),.02f),45);U(box(m,V(1.02f,1.7f,-2.35f),V(.02f,.25f,.35f),.02f),45);U(box(m,V(1.125f,2.05f,.1f),V(.012f,.28f,.55f),.01f),45);U(box(m,V(1.125f,2.05f,2.2f),V(.012f,.28f,.6f),.01f),45);U(box(q,V(0,2.0f,3.4f),V(.6f,.3f,.02f),.01f),45);
 U(mx(box(q,V(1.13f,1.5f,1.2f),V(.012f,.88f,.34f),.01f),-box(q,V(1.13f,1.5f,1.2f),V(.05f,.85f,.31f),0)),4);
 for(int i=0;i<2;i++)U(mx(len(V(0,q.y-.42f,q.z-(i?2.1f:-2.5f)))-.42f,fabsf(m.x-.92f)-.14f),45);
 U(box(q,V(0,2.95f,.9f),V(.3f,.12f,.35f),.05f),40);U(box(q,V(.3f,2.92f,2.2f),V(.18f,.08f,.18f),.02f),40);U(cap(q,V(-.45f,2.85f,-.4f),V(-.45f,3.2f,-.4f),.07f,.07f),4);
 U(mn(cap(m,V(.62f,.7f,3.5f),V(.62f,2.95f,3.5f),.02f,.02f),1e3f),4);U(box(q,V(0,.6f,-3.5f),V(.98f,.08f,.06f),.03f),4);U(box(q,V(0,.6f,3.48f),V(1.05f,.08f,.06f),.03f),4);U(box(m,V(1.22f,1.6f,-2.85f),V(.09f,.17f,.03f),.02f),4);
 U(len(sub(m,V(.72f,.98f,-3.45f)))-.12f,14);return d;}
static float auto1(v3 q,int gy,int*mm){float d=1e9f;float b=box(q,V(0,.8f,0),V(1.0f,.8f,2.5f),0);if(b>.5f)return b;v3 m=V(fabsf(q.x),q.y,q.z);
 U(smin(box(q,V(0,.68f,0),V(.9f,.28f,2.25f),.16f),box(q,V(0,1.12f,.25f),V(.7f,.32f,1.1f),.24f),.14f),47);U(box(q,V(0,1.18f,-.72f),V(.62f,.2f,.2f),.05f),45);U(box(m,V(.68f,1.16f,.25f),V(.06f,.16f,.8f),.04f),45);
 for(int i=0;i<2;i++)U(mx(len(V(0,m.y-.34f,m.z-1.4f))-.34f,fabsf(m.x-.8f)-.11f),45);U(ell(m,V(.62f,.72f,-2.22f),V(.17f,.11f,.06f)),14);U(box(q,V(0,.45f,-2.25f),V(.85f,.07f,.06f),.03f),4);U(box(m,V(.94f,1.02f,-.75f),V(.08f,.06f,.05f),.02f),47);
 if(gy){U(box(m,V(.3f,1.5f,.2f),V(.24f,.07f,.11f),.03f),48);U(box(q,V(0,1.43f,.2f),V(.6f,.02f,.13f),.01f),4);}return d;}
static float chaise(v3 q){float d=box(q,V(0,.45f,0),V(.2f,.02f,.2f),.01f);d=mn(d,box(q,V(0,.78f,-.19f),V(.2f,.17f,.015f),.01f));return mn(d,cap(V(fabsf(q.x),q.y,fabsf(q.z)),V(.18f,0,.19f),V(.18f,.45f,.17f),.013f,.013f));}
// buste assis (derriere une table) : g genre 0 prof 1 femme 2 garcon 3 massif
static float buste(v3 p,v3 c,float yaw,int g,float pen){v3 q=rotY(sub(p,c),yaw);if(len(sub(q,V(0,.4f,0)))>1)return len(sub(q,V(0,.4f,0)))-.8f;float k=g==2?.85f:g==3?1.15f:1;q=mul(q,1/k);if(q.y>.3f){float a=pen,cc=cosf(a),s=sinf(a);float y=q.y-.3f;q=V(q.x,.3f+y*cc+q.z*s,-y*s+q.z*cc);}
 float d=ell(q,V(0,.2f,0),V(.19f,.33f,.12f));d=smin(d,cap(q,V(-.15f,.42f,0),V(.15f,.42f,0),.07f,.07f),.06f);d=smin(d,cap(q,V(0,.45f,0),V(0,.6f,.02f),.05f,.05f),.04f);d=smin(d,ell(q,V(0,.7f,.02f),V(.08f,.105f,.097f)),.03f);
 v3 l=add(q,V(0,1.0f,0));if(g==0)d=mn(d,tete(l,.02f,0));if(g==1)d=smin(d,cap(q,V(0,.73f,-.03f),V(0,.42f,-.09f),.095f,.11f),.03f);if(g==2)d=smin(d,ell(q,V(0,.745f,0),V(.1f,.09f,.11f))+.008f*sinf(q.x*80)*sinf(q.z*70),.01f);if(g==3)d=mn(d,mx(ell(q,V(0,.745f,.0f),V(.088f,.08f,.1f)),.7f-q.y));
 v3 m=V(fabsf(q.x),q.y,q.z);d=smin(d,cap(m,V(.2f,.4f,0),V(.27f,.12f,.1f),.055f,.05f),.03f);d=smin(d,cap(m,V(.27f,.12f,.1f),V(.13f,.1f,.3f),.045f,.035f),.02f);return d*k;}
// ---------- SC 60 : le desert
static float sol(float x,float z){float r=fabsf(x);float h=.03f*fbm2(x*1.7f+3,z*1.7f)+.5f*fbm2(x*.22f+9,z*.22f+4)*ss(2.0f,6.0f,r)+1.6f*(fbm2(x*.05f,z*.05f+2))*ss(9,30,r);return h-.045f*ss(.2f,.05f,fabsf(r-.78f));}
static v3 DIGC;static float DIGH;static int DIGN;
static float numsable(v3 p){if(!DIGN)return 0;float s=dig(DIGN,(p.x-DIGC.x)/DIGH,(p.z-DIGC.z)/DIGH);float e=1;
 if(VAR==5){v3 q=rotY(sub(V(p.x,0,p.z),V(RVP.x,0,RVP.z)),RVA);e=1-(q.z>-3.3f?ss(1.75f,1.3f,fabsf(q.x)+.25f*fbm2(p.x*3,p.z*3)):0);}
 if(VAR==8)e=ss(B1-.12f,B1+.12f,(p.x-DIGC.x)*.55f+(p.z-DIGC.z)*.35f+1.1f*fbm2(p.x*2.2f+T*.6f,p.z*2.2f));
 return ss(.012f,-.012f,s+.02f*(fbm2(p.x*7/DIGH*3,p.z*7/DIGH*3)-.4f))*e;}
static float map_des(v3 p,int*mm){float d=1e9f;{float h=VAR==4||VAR==5||VAR==8?.05f*fbm2(p.x*1.3f,p.z*1.3f)+.012f*sinf(p.z*9+3*fbm2(p.x,p.z)*4):sol(p.x,p.z);if(DIGN&&p.y<.6f)h-=(VAR==8?.05f:.16f)*numsable(p);U((p.y-h)*.7f,33);}
 if(VAR==4||VAR==5){for(int i=0;i<7;i++){float a=hash(i+3)*6.28f,r=3.4f+2.5f*hash(i+9);U(ell(p,V(DIGC.x+r*cosf(a),.05f,DIGC.z+r*sinf(a)*1.5f),V(.2f+.2f*hash(i),.16f,.25f)),11);}if(VAR==5)UM(rv(p,&m_));
  for(int i=0;i<6;i++){float a=hash(i+33)*6.28f,r=3.6f+2.2f*hash(i+29);v3 c=V(DIGC.x+r*cosf(a),.1f,DIGC.z+r*sinf(a)*1.6f);U(ell(p,c,V(.34f,.3f,.34f))+.07f*sinf(p.x*19)*sinf(p.z*17+p.y*9),30);}return d;}
 if(VAR==8){for(int i=0;i<9;i++){float a=i*.7f+.4f;U(ell(p,V(1.5f*cosf(a),.03f,.6f+1.7f*sinf(a)),V(.09f+.06f*hash(i),.06f,.08f)),11);}U(cap(p,V(-.95f,.02f,-.35f),V(-.7f,.05f,-.1f),.06f,.05f),12);{v3 q=sub(p,V(.75f,.1f,-.25f));q=rotY(q,.7f);U(box(q,V(0,-.03f,0),V(.045f,.018f,.12f),.018f),12);}UM(rv(p,&m_));return d;}
 // mesas, buissons, poteaux
 if(p.z>25){static const float ME[5][4]={{-34,95,13,15},{-12,128,16,12},{26,110,12,19},{48,120,20,14},{8,150,14,10}};for(int i=0;i<5;i++){v3 q=V(p.x-ME[i][0],p.y,p.z-ME[i][1]);float r=sqrtf(q.x*q.x*.6f+q.z*q.z),a=atan2f(q.z,q.x);U(mx(r-ME[i][2]*(1+.1f*sinf(a*5+i))-.55f*mx(ME[i][3]*.55f-q.y,0)-.35f*sinf(a*13+2*sinf(a*5)),q.y-ME[i][3])*.6f,49);}}
 {float cx=roundf(p.x/4.5f),cz=roundf(p.z/4.5f);unsigned h=(unsigned)((int)cx*7349+(int)cz*9151);v3 c=V(cx*4.5f+2*(hash(h)-.5f),0,cz*4.5f+2*(hash(h+1)-.5f));float bd=2.25f-mx(fabsf(p.x-cx*4.5f),fabsf(p.z-cz*4.5f));float e=bd+.7f;if(fabsf(c.x)>2.7f&&c.z>(VAR==0?-1.5f:-90)&&c.z<60){float s=.22f+.33f*hash(h+2);c.y=sol(c.x,c.z)+s*.5f;e=mn(e,(ell(p,c,V(s*1.2f,s*.85f,s*1.2f))+s*.22f*sinf(p.x*23)*sinf(p.z*21+p.y*13))*.6f);}U(mx(e,p.y-1.4f),30);}
 {float z=rep(p.z-6,15);v3 q=V(p.x+5.2f,p.y,z);if(p.z<70){U(cap(q,V(0,0,0),V(0,6.6f,0),.1f,.07f),11);U(box(q,V(0,6.0f,0),V(.95f,.06f,.06f),.01f),11);U(mx(len(V(0,p.y-6.12f+.5f*(1-z*z/56.f),fabsf(p.x+5.2f)-.85f))-.018f,p.z-68),11);}}
 UM(rv(p,&m_));UM(prof(p,&PR,1,&m_));if(PANX>-50)U(pantalon(p,V(PANX*.62f,B1*.88f,B2-1.5f),T*2.4f-1.3f,.35f*sinf(T*5)),3);
 if(VAR==2||VAR==9||VAR==11){for(int i=0;i<3;i++){v3 c=V((i-1)*2.7f+.3f*sinf(i*5),.1f,BQ[0]+(i==1?0:2.5f+i));if(p.z>c.z-5&&p.z<c.z+5)UM(auto1(sub(p,c),1,&m_));}
}
 if(VAR==10){v3 h=figW(&PR,PR.w[1]);v3 q=sub(p,add(h,V(.02f,-.085f,.0f)));q=mul(q,1/1.25f);// canon vers le sol, vu de profil
  U(box(q,V(.045f,-.055f,0),V(.019f,.1f,.014f),.004f)*1.25f,4);U(box(q,V(.0f,.018f,0),V(.045f,.021f,.013f),.007f)*1.25f,4);U(mx(fabsf(len(V(q.x-.006f,q.y+.022f,0))-.021f)-.003f,fabsf(q.z)-.004f)*1.25f,4);U(box(q,V(.066f,-.147f,0),V(.004f,.006f,.003f),0)*1.25f,4);}
 return d;}
// ---------- SC 61 : les lunettes
static float map_lun(v3 p,int*mm){float d=1e9f;v3 m=V(fabsf(p.x),p.y,p.z);
 float h=ell(p,V(0,-.01f,.1f),V(.08f,.112f,.1f));h=smin(h,ell(p,V(0,-.07f,.075f),V(.058f,.06f,.07f)),.04f);h=smin(h,cap(p,V(0,.012f,.005f),V(0,-.03f,-.014f),.009f,.015f),.02f);h=smin(h,ell(m,V(.083f,-.005f,.11f),V(.012f,.034f,.02f)),.01f);h=smin(h,cap(p,V(0,-.1f,.12f),V(0,-.24f,.13f),.06f,.075f),.04f);h=smin(h,cap(m,V(0,-.23f,.14f),V(.2f,-.27f,.15f),.07f,.07f),.05f);U(h,3);
 U(ell(p,V(0,-.052f,-.0f),V(.041f,.013f,.017f))+.0004f*sinf(p.x*900),12);U(mx(ell(p,V(0,.055f,.105f),V(.089f,.078f,.108f)),.05f-p.y-.45f*(p.z-.02f))+.0022f*sinf(p.x*420+3*sinf(p.y*300))*sinf(p.z*260+p.y*200),45);
 U(cap(m,V(.03f,-.2f,.055f),V(.075f,-.15f,.12f),.012f,.02f),45);
 {float x=m.x-.037f,y=p.y-.008f;float s=len(V(mx(fabsf(x)-.018f,0),mx(fabsf(y)-.011f,0),0))-.011f;U(mx(fabsf(s)-.0022f,fabsf(p.z+.013f)-.003f),4);U(mx(s,fabsf(p.z+.012f)-.0012f),43);U(cap(p,V(-.009f,.013f,-.014f),V(.009f,.013f,-.014f),.002f,.002f),4);U(cap(m,V(.066f,.013f,-.012f),V(.086f,.008f,.1f),.002f,.002f),4);}
 return d;}
// ---------- SC 62 : la classe
static float eleveA(v3 p,float x0,float z0,int id,int*mm){float d=1e9f;v3 q=V(p.x-x0,p.y,p.z-z0);float b=box(q,V(0,.7f,.1f),V(.45f,.75f,.6f),0);if(b>.3f)return b;
 U(box(q,V(0,.72f,.45f),V(.33f,.015f,.23f),.01f),11);U(cap(V(fabsf(q.x),q.y,fabsf(q.z-.45f)),V(.3f,0,.2f),V(.3f,.7f,.2f),.012f,.012f),4);U(chaise(V(q.x,q.y,q.z+.1f)),4);
 float h=hash(id*7+3);v3 e=V(q.x-.05f*(h-.5f),q.y,q.z);float s=ell(e,V(0,.82f,-.03f),V(.19f,.3f,.13f));s=smin(s,cap(e,V(-.14f,1.0f,.02f),V(.14f,1.0f,.02f),.07f,.07f),.06f);s=smin(s,ell(e,V(0,1.2f,.1f),V(.083f,.105f,.1f)),.04f);
 if(h>.6f)s=smin(s,cap(e,V(0,1.23f,.05f),V(0,1.0f,-.05f),.1f,.11f),.03f);else if(h>.3f)s=mn(s,mx(ell(e,V(0,1.24f,.08f),V(.1f,.1f,.115f)),1.2f-e.y));else s=smin(s,ell(e,V(0,1.25f,.07f),V(.1f,.09f,.11f))+.012f*sinf(e.x*70)*sinf(e.z*60+e.y*30),.01f);
 s=smin(s,cap(V(fabsf(e.x),e.y,e.z),V(.19f,.98f,.03f),V(.22f,.78f,.2f),.05f,.045f),.03f);s=smin(s,cap(V(fabsf(e.x),e.y,e.z),V(.22f,.78f,.2f),V(.05f,.82f,.36f),.042f,.035f),.02f);U(s,3);
 U(box(V(e.x,(e.y-.86f)*.8f-(e.z-.38f)*.6f,(e.y-.86f)*.6f+(e.z-.38f)*.8f),V(0,.0f,0),V(.038f,.006f,.075f),.004f),14);U(box(q,V(.2f,.745f,.42f),V(.07f,.012f,.1f),.002f),13);return d;}
static float map_classe(v3 p,int*mm){float d=1e9f;U(p.y,1);U(-box(p,V(0,1.1f,5),V(4,2.1f,5),0),2);
 U(box(p,V(0,1.75f,9.96f),V(2.5f,.72f,.03f),0),36);U(mx(box(p,V(0,1.75f,9.95f),V(2.58f,.8f,.05f),.01f),-box(p,V(0,1.75f,9.9f),V(2.5f,.72f,.3f),0)),11);U(box(p,V(0,.98f,9.88f),V(2.5f,.02f,.07f),.005f),11);
 {float z=rep(p.z-1.6f,2.6f);U(box(V(p.x,p.y,z),V(-4,1.85f,0),V(.06f,.95f,1.05f),0),34);U(mx(mn(fabsf(rep(z,.7f))-.025f,fabsf(rep(p.y-1.85f,.95f))-.025f),box(V(p.x,p.y,z),V(-3.95f,1.85f,0),V(.03f,.97f,1.07f),0)),13);}
 U(box(p,V(1.7f,.42f,8.7f),V(.75f,.42f,.35f),.02f),11);{v3 q=sub(p,V(2.15f,1.08f,8.7f));U(len(q)-.17f,12);U(cap(q,V(0,-.24f,0),V(0,-.15f,0),.09f,.02f),4);}for(int i=0;i<4;i++)U(box(p,V(1.2f+.02f*(i&1),.87f+i*.045f,8.7f),V(.14f,.02f,.1f),.003f),i&1?13:12);
 {float r=len(V(p.x-1.9f,p.y-2.85f,0));U(mx(r-.19f,9.9f-p.z),13);U(mx(fabsf(r-.2f)-.02f,9.86f-p.z),4);}U(box(p,V(3.7f,1.0f,7.8f),V(.3f,1.0f,.8f),.01f),11);for(int i=0;i<3;i++)U(box(p,V(3.96f,1.9f,2+i*1.7f),V(.03f,.45f,.33f),0),13);
 {float ix=cl(roundf(p.x/1.45f),-1,1),iz=cl(roundf((p.z-2.5f)/1.45f),0,2);for(int o=-1;o<2;o++){float j=iz+o;if(j<0||j>2)continue;UM(eleveA(p,ix*1.45f,2.5f+j*1.45f,(int)(ix+1+j*3),&m_));}U(mx(.72f-fabsf(p.x-ix*1.45f),0)+.35f,3);}
 UM(prof(p,&PR,0,&m_));{v3 h=figW(&PR,PR.w[1]);U(cap(p,add(h,V(0,.12f,.02f)),add(h,V(-.02f,.17f,.05f)),.009f,.009f),13);}
 return d;}
// ---------- SC 63 : dominos
static float map_domi(v3 p,int*mm){float d=1e9f;U(box(p,V(0,-.03f,.1f),V(.9f,.03f,.5f),.01f),11);
 static const float DX[5]={-.13f,-.09f,-.05f,-.01f,.065f};for(int i=0;i<5;i++){v3 q=sub(p,V(DX[i]+.005f,0,0));float a=BQ[i],c=cosf(a),s=sinf(a);q=V(q.x*c-q.y*s,q.x*s+q.y*c,q.z);float b=box(q,V(-.005f,.028f,0),V(.005f,.028f,.014f),.002f);U(b,13);
  if(b<.01f){float y=q.y-.028f;U(mx(fabsf(y)-.0008f,mx(fabsf(q.z)-.011f,fabsf(q.x+.0102f)-.0006f)),3);static const float PP[5][5][2]={{{0,0}},{{-1,-1},{1,1}},{{-1,-1},{0,0},{1,1}},{{-1,-1},{1,1},{-1,1},{1,-1}},{{-1,-1},{1,1},{-1,1},{1,-1},{0,0}}};for(int k=0;k<=i;k++)U(ell(q,V(-.0102f,.042f+PP[i][k][1]*.0065f,PP[i][k][0]*.0065f),V(.001f,.0022f,.0022f)),3);}}
 // le doigt en silhouette
 {v3 t=V(B1,.047f,.0f);v3 a=add(t,V(-.028f,.008f,-.002f)),b=add(a,V(-.03f,.016f,-.004f));float h=cap(p,t,a,.0065f,.0078f);h=smin(h,cap(p,a,b,.008f,.0095f),.004f);v3 pa=add(b,V(-.035f,.008f,-.006f));h=smin(h,ell(p,pa,V(.038f,.02f,.03f)),.015f);for(int i=0;i<3;i++)h=smin(h,cap(p,add(pa,V(.02f,-.008f-.004f*i,.012f+.0f*i)),add(pa,V(.036f-.004f*i,-.018f-.007f*i,.008f)),.008f,.008f),.005f);U(h,3);U(cap(p,add(pa,V(-.03f,.006f,0)),add(pa,V(-.25f,.07f,-.03f)),.029f,.045f),3);U(cap(p,add(pa,V(-.026f,.005f,0)),add(pa,V(-.036f,.008f,0)),.026f,.027f),13);}
 // fond : tasse a crayons, pomme, livres, lampe, fenetre
 {v3 q=sub(p,V(.17f,0,.26f));float r=len(V(q.x,0,q.z));U(mx(mx(r-.035f,-q.y),q.y-.085f),12);for(int i=0;i<4;i++)U(cap(q,V(.01f*(i-1.5f),.04f,0),V(.022f*(i-1.5f),.16f+.01f*(i&1),.01f*(i&1)),.004f,.004f),11);}
 {v3 q=sub(p,V(-.16f,.036f,.3f));U(smin(len(q)-.038f,1e3f,.01f),12);U(cap(q,V(0,.035f,0),V(.006f,.055f,0),.002f,.002f),11);}
 for(int i=0;i<4;i++)U(box(p,V(.02f+.01f*(i&1),.014f+i*.028f,.4f),V(.1f,.013f,.07f),.002f),i&1?12:13);
 U(1.6f-p.z,2);U(box(p,V(-.1f,.55f,1.58f),V(.42f,.5f,.03f),0),34);U(mx(mn(fabsf(rep(p.x+.1f,.42f))-.015f,fabsf(rep(p.y-.55f,.33f))-.015f),box(p,V(-.1f,.55f,1.53f),V(.43f,.51f,.02f),0)),13);return d;}
// ---------- SC 64 : le medecin
static float map_med(v3 p,int*mm){float d=1e9f;U(p.y,1);U(mn(4-p.z,mn(2.6f-fabsf(p.x),2.9f-p.y)),2);
 U(box(p,V(0,1.7f,3.96f),V(.56f,.68f,.03f),0),36);U(mx(box(p,V(0,1.7f,3.93f),V(.62f,.74f,.07f),.02f),-box(p,V(0,1.7f,3.8f),V(.56f,.68f,.3f),0)),4);U(box(V(fabsf(p.x),p.y,p.z),V(.25f,2.36f,3.88f),V(.05f,.03f,.02f),.005f),4);
 U(box(p,V(1.25f,.38f,3.6f),V(.55f,.38f,.3f),.01f),11);for(int i=0;i<5;i++)U(box(p,V(1.05f+i*.09f,.9f,3.65f),V(.035f,.13f,.12f),.004f),i%2?13:12);{v3 q=sub(p,V(1.62f,.76f,3.55f));U(cap(q,V(0,0,0),V(0,.13f,0),.05f,.06f),13);for(int i=0;i<6;i++)U(cap(q,V(0,.13f,0),V(.13f*cosf(i),.4f+.05f*(i&1),.1f*sinf(i)),.008f,.022f),30);}
 U(box(p,V(-1.75f,.55f,3.2f),V(.4f,.06f,.75f),.03f),12);U(cap(V(p.x+1.75f,p.y,fabsf(p.z-3.2f)),V(.0f,0,.6f),V(0,.5f,.6f),.025f,.025f),4);{v3 q=sub(p,V(-1.35f,0,3.75f));U(cap(q,V(0,0,0),V(0,2.0f,0),.012f,.012f),4);U(ell(q,V(.07f,1.85f,0),V(.055f,.12f,.03f)),13);}for(int i=0;i<2;i++)U(box(p,V(-1.7f+.7f*i,1.9f,3.97f),V(.2f,.27f,.015f),0),11);
 U(box(p,V(1.55f,1.95f,3.97f),V(.32f,.4f,.02f),0),13);
 if(VAR==1){UM(seated(p,&m_,V(-.0f,0,1.9f),3.1416f));U(chaise(mul(V(p.x,p.y,p.z-1.92f),1/1.1f))*1.1f,4);U(mn(femme(p,&FE,0),1e3f),3);{v3 q=figL(&FE,p);U(mx(fabsf(sqrtf(q.x*q.x+q.z*q.z*1.6f)-.25f)-.01f,mx(q.y-1.42f,.5f-q.y))*.6f,3);U(box(q,V(.0f,1.12f,.3f),V(.13f,.17f,.012f),.004f),12);}}
 if(VAR==2){v3 a=V(.3f,1.62f-.02f*sinf(T*5),3.78f);U(cap(p,a,add(a,V(.12f,-.1f,-.12f)),.006f,.009f),3);U(cap(p,add(a,V(.1f,-.08f,-.1f)),add(a,V(.4f,-.42f,-.35f)),.03f,.07f),3);}
 return d;}
// ---------- SC 65 : la maison du prof
static float fact(v3 p,v3 c,float a,float b){v3 q=rotY(sub(p,c),a);return box(q,V(0,.002f+.006f*sinf(q.x*14+a),0),V(b,.0015f,b*1.35f),0)*.8f;}
static float map_maisB(v3 p,int*mm){float d=1e9f;
 if(VAR==0){U(p.y,1);U(mn(4-p.z,2.6f-fabsf(p.x)),2);U(box(p,V(.1f,1.45f,3.98f),V(.85f,1.05f,.05f),0),34);U(mx(mn(fabsf(rep(p.x-.1f,.85f))-.025f,fabsf(p.y-1.6f)-.025f),box(p,V(.1f,1.45f,3.9f),V(.86f,1.06f,.02f),0)),13);
  {float x=fabsf(p.x-.1f)-1.0f;U(box(V(x,p.y,p.z),V(0,1.45f,3.72f),V(.2f+.03f*sinf(p.y),1.3f,.05f+.03f*sinf(p.x*45+T)),.02f)*.6f,12);}U(cap(p,V(-1.3f,2.75f,3.72f),V(1.5f,2.75f,3.72f),.02f,.02f),4);
  {v3 q=sub(p,V(-.95f,0,2.4f));float bx=box(q,V(0,.65f,0),V(.45f,.45f,.3f),.01f);U(mx(mx(bx,-box(q,V(0,.72f,0),V(.43f,.46f,.28f),0)),mn(fabsf(rep(q.x+q.z*.99f,.1f))-.014f,fabsf(q.y-1.08f)-.025f))*.7f,11);U(box(q,V(0,.4f,0),V(.42f,.06f,.27f),.03f),13);for(int i=0;i<4;i++){float a=i*1.57f+T*.8f;v3 e=V(.17f*cosf(a),1.62f+.03f*sinf(i*2),.17f*sinf(a));U(cap(q,V(0,1.9f,0),e,.003f,.003f),4);U(i&1?len(sub(q,e))-.04f:ell(q,e,V(.05f,.028f,.03f)),12);}U(cap(q,V(0,1.9f,0),V(0,2.9f,0),.004f,.004f),4);}
  U(box(p,V(1.75f,.45f,3.5f),V(.4f,.45f,.3f),.02f),11);U(cap(p,V(1.7f,.9f,3.5f),V(1.7f,1.15f,3.5f),.05f,.03f),13);U(cap(p,V(1.7f,1.15f,3.5f),V(1.7f,1.38f,3.5f),.17f,.11f),12);U(ell(p,V(1.98f,1.0f,3.4f),V(.07f,.1f,.07f)),12);U(femme(p,&FE,1.15f),3);return d;}
 if(VAR==1){U(p.y,1);U(mn(4-p.z,3-fabsf(p.x)),2);U(box(p,V(0,.73f,1.5f),V(1.0f,.03f,.62f),.015f),11);U(cap(V(fabsf(p.x),p.y,fabsf(p.z-1.5f)),V(.85f,0,.5f),V(.85f,.7f,.5f),.035f,.04f),11);
  for(int i=0;i<17;i++){float x=-.75f+1.5f*hash(i*3+1),z=1.02f+.85f*hash(i*5+2);U(fact(p,V(x,.762f+i*.0022f,z),hash(i+9)*6.28f,.09f+.03f*hash(i+4)),35);}U(fact(p,V(.15f,.803f,B1),.3f,.1f),35);
  U(cap(p,V(0,1.72f,1.5f),V(0,3,1.5f),.008f,.008f),4);{v3 q=sub(p,V(0,1.72f,1.5f));float r=len(V(q.x,0,q.z));U(mx(fabsf(r-(.09f-q.y*1.0f))-.008f,fabsf(q.y+.06f)-.1f)*.6f,4);U(len(sub(q,V(0,-.08f,0)))-.05f,14);}
  U(cap(p,V(-.55f,.77f,1.2f),V(-.55f,.86f,1.2f),.04f,.042f),13);U(box(p,V(.55f,.785f,1.15f),V(.06f,.012f,.09f),.004f),3);U(buste(p,V(.0f,.72f,2.3f),3.1416f,0,.35f+.02f*sinf(T*2)),3);U(cap(V(fabsf(p.x),p.y,p.z),V(.27f,.78f,2.05f),V(.09f,1.27f,2.08f),.045f,.04f),3);
  U(box(p,V(0,.48f,3.7f),V(2.2f,.48f,.3f),.01f),11);U(box(p,V(1.4f,1.0f,3.7f),V(.45f,1.0f,.35f),.03f),13);U(box(p,V(-.7f,2.0f,3.85f),V(1.2f,.35f,.15f),.01f),11);U(cap(p,V(-.9f,.98f,3.6f),V(-.9f,1.13f,3.6f),.09f,.07f),4);return d;}
 // diner vu du dehors
 U(p.y,30);{float w=box(p,V(0,2,.0f),V(5,2,.12f),0);U(mx(w,-box(p,V(0,1.6f,0),V(1.2f,.78f,.4f),0)),2);U(mx(box(p,V(0,1.6f,-.12f),V(1.32f,.9f,.05f),.01f),-box(p,V(0,1.6f,0),V(1.2f,.78f,.4f),0)),13);U(mx(fabsf(p.x)-.025f,box(p,V(0,1.6f,-.05f),V(1.2f,.78f,.02f),0)),13);U(box(p,V(0,.76f,-.2f),V(1.35f,.04f,.12f),.01f),13);}
 U(mn(4.2f-p.z,3.5f-fabsf(p.x))+(p.z<0?50:0),2);U(box(p,V(0,.98f,1.9f),V(1.05f,.03f,.4f),.01f),11);U(cap(p,V(0,2.2f,1.9f),V(0,3.3f,1.9f),.01f,.01f),4);{v3 q=sub(p,V(0,2.2f,1.9f));float r=len(V(q.x,0,q.z));U(mx(fabsf(r-(.13f-q.y*1.1f))-.01f,fabsf(q.y+.06f)-.1f)*.6f,4);U(len(sub(q,V(0,-.1f,0)))-.06f,14);}
 for(int i=0;i<4;i++){float x=-.83f+i*.55f;U(cap(p,V(x,1.01f,1.68f),V(x,1.02f,1.68f),.1f,.1f),13);U(cap(p,V(x+.16f,1.01f,1.72f),V(x+.16f,1.12f,1.72f),.022f,.027f),4);}U(cap(p,V(.27f,1.01f,1.95f),V(.27f,1.2f,1.95f),.05f,.03f),12);
 U(buste(p,V(-.93f,.92f,2.35f),3.1416f-.5f,1,.12f+.08f*sinf(T*5)),3);U(buste(p,V(-.3f,.92f,2.5f),3.1416f+.35f*sinf(T*3),2,.1f+.1f*sinf(T*6+1)),3);U(buste(p,V(.33f,.92f,2.5f),3.1416f,0,.16f),3);U(buste(p,V(1.0f,.92f,2.35f),3.1416f+.55f+.2f*sinf(T*4),3,.1f*sinf(T*5+2)),3);
 U(box(p,V(-1.2f,2.1f,4.1f),V(.35f,.27f,.03f),0),11);U(box(p,V(1.5f,1.0f,3.9f),V(.5f,1.0f,.25f),.01f),11);{float x=fabsf(p.x)-1.1f;U(box(V(x,p.y,p.z),V(0,1.6f,.2f),V(.14f,.9f,.03f+.02f*sinf(p.x*50)),.01f)*.6f,12);}
 for(int i=0;i<2;i++){v3 c=V(i?1.0f:-1.05f,.35f,-1.6f);float s=.45f;U((ell(p,c,V(s,s*1.1f,s))+.09f*sinf(p.x*17+T)*sinf(p.z*15+p.y*13))*.55f,30);}return d;}
// ---------- SC 66 : la porte
static float map_por(v3 p,int*mm){float d=1e9f;
 if(VAR==0){U(p.y,1);U(mn(1.25f-fabsf(p.x),2.7f-p.y)+(p.z>3?50:0),2);U(mx(fabsf(p.z-3)-.08f,-box(p,V(0,1.05f,3),V(.55f,1.06f,.4f),0)),2);U(mx(box(p,V(0,1.1f,2.92f),V(.65f,1.17f,.05f),.01f),-box(p,V(0,1.05f,3),V(.54f,1.05f,.4f),0)),13);
  float e=EXPL;for(int i=0;i<6;i++){float cx=(i&1)?.27f:-.27f,cy=.36f+(i/2)*.7f;v3 c=V(cx*(1+2.0f*e*hash(i+4)),cy+e*(.5f*hash(i+2)-.1f)-1.2f*e*e,2.98f-e*(2.4f+1.6f*hash(i)));v3 q=sub(p,c);float a=e*(3+3*hash(i+8))*(i&1?1:-1);q=rotY(q,a);float b=e*(2+2*hash(i+5));q=V(q.x,q.y*cosf(b)-q.z*sinf(b),q.y*sinf(b)+q.z*cosf(b));float dd=box(q,V(0,0,0),V(.271f,.351f,.025f),.0f);U(dd,31);}
  U(box(p,V(-1.1f,.45f,1.6f),V(.17f,.45f,.4f),.01f),11);U(cap(p,V(-1.1f,.9f,1.6f),V(-1.1f,1.15f,1.6f),.05f,.02f),12);U(box(p,V(1.23f,1.6f,1.9f),V(.02f,.25f,.2f),0),11);U(box(p,V(1.23f,1.7f,1.2f),V(.02f,.2f,.15f),0),11);U(box(p,V(0,.01f,1.6f),V(.5f,.012f,1),.005f),12);
  UM(flic(p,&CO,&m_));UM(flic(p,&CO2,&m_));return d;}
 if(VAR==1){U(p.y,1);U(3-p.z,2);U(box(p,V(0,1.12f,2.97f),V(.56f,1.1f,.04f),.0f),11);U(box(p,V(0,1.5f,2.92f),V(.4f,.5f,.02f),.02f),11);U(box(p,V(0,.55f,2.92f),V(.4f,.3f,.02f),.02f),11);U(mx(box(p,V(0,1.15f,2.93f),V(.7f,1.25f,.08f),.01f),-box(p,V(0,1.1f,2.9f),V(.57f,1.13f,.4f),0)),13);U(len(sub(p,V(.45f,1.05f,2.87f)))-.04f,4);U(cap(p,V(0,1.72f,2.88f),V(0,1.62f,2.86f),.02f,.03f),4);
  U(box(p,V(1.05f,1.75f,2.92f),V(.09f,.14f,.08f),.02f),14);U(box(p,V(-1.15f,1.35f,2.92f),V(.17f,.11f,.07f),.01f),4);U(box(p,V(0,.03f,2.4f),V(.5f,.03f,.3f),.01f),12);U(cap(p,V(1.1f,0,2.6f),V(1.1f,.3f,2.6f),.13f,.17f),12);for(int i=0;i<7;i++)U(cap(p,V(1.1f,.3f,2.6f),V(1.1f+.28f*cosf(i),.75f+.1f*(i&1),2.6f+.2f*sinf(i)),.012f,.03f),30);U(box(p,V(0,.06f,2.2f),V(1.6f,.06f,.8f),.01f),2);
  return d;}
 // perron : la porte ouverte eclaire, deux silhouettes
 U(p.y,1);U(mx(fabsf(p.z-3)-.1f,-box(p,V(0,1.15f,3),V(.85f,1.15f,.4f),0)),2);U(mx(box(p,V(0,1.2f,2.88f),V(.97f,1.28f,.06f),.01f),-box(p,V(0,1.15f,3),V(.85f,1.15f,.4f),0)),13);U(box(p,V(0,1.5f,6.4f),V(3,2,.05f),0),34);U(box(p,V(-.55f,1.0f,5.6f),V(.22f,1.0f,.3f),.01f),11);U(box(p,V(.35f,1.9f,6.3f),V(.3f,.22f,.03f),0),11);U(cap(p,V(.55f,0,5.2f),V(.55f,1.5f,5.2f),.02f,.02f),4);U(cap(p,V(.55f,1.5f,5.2f),V(.55f,1.75f,5.2f),.17f,.1f),12);
 U(box(p,V(1.45f,1.35f,2.86f),V(.17f,.11f,.07f),.01f),4);U(cap(V(fabsf(p.x),p.y,p.z),V(1.7f,0,1.2f),V(1.7f,3,1.2f),.07f,.07f),13);U(mx(mx(fabsf(p.z-1.2f)-.03f,mn(fabsf(p.y-.9f)-.035f,mx(fabsf(rep(p.x,.17f))-.02f,p.y-.9f))),1.1f-fabsf(p.x)),13);U(cap(p,V(-1.35f,0,2.4f),V(-1.35f,.3f,2.4f),.13f,.17f),12);for(int i=0;i<7;i++)U(cap(p,V(-1.35f,.3f,2.4f),V(-1.35f+.28f*cosf(i),.8f+.1f*(i&1),2.4f+.2f*sinf(i)),.012f,.03f),30);
 UM(prof(p,&PR,0,&m_));U(jeune(p,&EL),3);return d;}
// ---------- SC 68 : arriere de la voiture de police (camera sur le tableau de bord, on regarde vers l'arriere +z)
static float map_voit(v3 p,int*mm){float d=1e9f;float sh=box(p,V(0,.75f,1.2f),V(.82f,.72f,1.7f),.2f);float op=mn(box(V(fabsf(p.x),p.y,p.z),V(.85f,1.08f,1.75f),V(.4f,.27f,.5f),.05f),mn(box(V(fabsf(p.x),p.y,p.z),V(.85f,1.05f,.45f),V(.3f,.24f,.42f),.05f),box(p,V(0,1.13f,2.9f),V(.64f,.27f,.6f),.05f)));U(mx(mx(-sh,sh-.1f),-op),12);
 U(mx(11-len(V(p.x,0,p.z)),-1)*.9f,34);
 U(box(p,V(0,.62f,2.45f),V(.7f,.42f,.12f),.08f),12);U(box(p,V(0,.3f,2.05f),V(.7f,.14f,.4f),.06f),12);
 for(int s=0;s<2;s++){float x=s?.52f:-.52f;U(box(p,V(x,.62f,1.02f),V(.25f,.36f,.09f),.07f),12);U(box(p,V(x,1.1f,1.03f),V(.13f,.09f,.05f),.04f),12);U(cap(V(fabsf(p.x-x),p.y,p.z),V(.06f,.9f,1.03f),V(.06f,1.05f,1.03f),.01f,.01f),4);}
 U(mx(mn(fabsf(rep(p.x,.11f)),fabsf(rep(p.y,.11f)))-.0035f,mx(fabsf(p.z-1.18f)-.006f,mx(fabsf(p.x)-.74f,fabsf(p.y-1.05f)-.33f))),4);U(box(p,V(0,1.4f,1.18f),V(.74f,.02f,.02f),.0f),4);
 {v3 c=V(-.42f,.5f,.72f);float b=buste(p,c,0,3,.05f);U(b,3);}
 UM(seated(p,&m_,V(.06f,-.17f,2.12f),0));U(box(p,V(.0f,1.38f,.35f),V(.13f,.035f,.015f),.01f),4);U(cap(p,V(.62f,.85f,.4f),V(.62f,1.2f,.42f),.02f,.012f),4);return d;}
// ---------- SC 69 : la maison de l'eleve
static v3 JC;static float JA;
static float map_elv(v3 p,int*mm){float d=1e9f;U(p.y-.02f*fbm2(p.x*2,p.z*2),SC==69&&VAR==2?1:1);
 U(box(p,V(0,2.8f,3.5f),V(3.6f,2.8f,3.5f),.02f),2);{float ro=mx(fabsf(p.x)*.6f+(p.y-5.6f)-2.4f,mx(5.5f-p.y,fabsf(p.z-3.4f)-3.9f))*.85f;U(ro,49);}
 if(VAR!=2){U(box(p,V(-.3f,2.62f,-.9f),V(2.6f,.09f,.95f),.02f),49);for(int i=0;i<4;i++)U(box(p,V(-2.7f+i*1.6f,1.3f,-1.7f),V(.06f,1.3f,.06f),.01f),13);U(box(p,V(.9f,1.05f,-.02f),V(.48f,1.05f,.05f),.0f),11);}
 for(int i=0;i<2;i++){float x=VAR==2?(i?2.75f:-2.75f):i?1.8f:-1.3f;U(box(p,V(x,4.05f,0),V(.58f,.72f,.05f),0),i==0?14:45);U(mx(box(p,V(x,4.05f,-.05f),V(.7f,.84f,.07f),.01f),-box(p,V(x,4.05f,-.05f),V(.58f,.72f,.3f),0)),13);if(i||VAR)U(mx(mn(fabsf(p.x-x)-.02f,fabsf(p.y-4.05f)-.02f),box(p,V(x,4.05f,-.08f),V(.58f,.72f,.02f),0)),13);}
 if(VAR!=2){U(box(p,V(-1.3f,1.35f,0),V(.7f,.6f,.05f),0),45);U(mx(box(p,V(-1.3f,1.35f,-.05f),V(.8f,.7f,.06f),.01f),-box(p,V(-1.3f,1.35f,-.05f),V(.7f,.6f,.3f),0)),13);}
 U(cap(p,V(3.5f,0,-.1f),V(3.5f,5.5f,-.1f),.05f,.05f),4);
 if(VAR==0){v3 q=sub(p,JC);if(len(q)<1.7f){float c=cosf(JA),s=sinf(JA);q=V(q.x,q.y*c-q.z*s,q.y*s+q.z*c);U(jeune(add(q,V(0,1.0f,0)),&EL)*.6f,3);}else U(len(q)-1.4f,3);}
 {v3 c=V(VAR==0?16:-6.5f,0,VAR==0?-13:1.5f);float t=mn(cap(p,c,add(c,V(.2f,3.2f,0)),.22f,.13f),(ell(p,add(c,V(.2f,4.4f,0)),V(1.7f,1.6f,1.6f))+.3f*sinf(p.x*4+T)*sinf(p.y*4.3f)*sinf(p.z*3.8f))*.5f);U(t,30);}
 U(mx(mx(fabsf(p.z+4.2f)-.03f,mn(fabsf(p.y-.75f)-.04f,mx(fabsf(rep(p.x,.2f))-.045f,p.y-.95f))),VAR==0?p.x+1.4f:mx(3.0f-fabsf(p.x),VAR==2?9:-1)),13);
 {v3 q=sub(p,V(2.0f,0,-2.9f));if(VAR==0){U(cap(q,V(0,.0f,0),V(0,.72f,0),.25f,.27f),4);U(mx(len(V(q.x,0,q.z))-.3f,fabsf(q.y-.78f)-.04f),4);}}
 if(VAR==1||VAR==3){v3 q=sub(p,VAR==3?V(.9f,0,-3.0f):V(0,0,-3.6f));q=rotY(q,VAR==3?.5f:1.5708f);UM(auto1(q,VAR==3,&m_));}
 if(VAR==1){UM(prof(p,&PR,0,&m_));U(jeune(p,&EL),3);}
 if(VAR==3){UM(flic(p,&CO,&m_));{v3 q=sub(p,V(-1.6f,0,-3.4f));(void)q;}UM(flic(p,&CO2,&m_));}
 if(VAR==2){v3 q=sub(p,V(0,0,-8.6f));q=V(-q.x,q.y,-q.z);UM(auto1(q,0,&m_));U(box(p,V(2.6f,.45f,-.6f),V(.3f,.45f,.3f),.05f),4);U(cap(p,V(-2.7f,0,-.7f),V(-2.7f,.25f,-.7f),.3f,.35f),12);U(mx(fabsf(len(V(0,p.y-.36f,p.z+1.2f))-.33f)-.02f,fabsf(p.x-2.7f)-.02f),4);U(mx(fabsf(len(V(0,p.y-.36f,p.z+2.1f))-.33f)-.02f,fabsf(p.x-2.7f)-.02f),4);U(cap(p,V(2.7f,.36f,-1.2f),V(2.7f,.8f,-1.7f),.02f,.02f),4);U(cap(p,V(2.7f,.8f,-1.7f),V(2.7f,.36f,-2.1f),.02f,.02f),4);}
 return d;}
// ---------- SC 70 : telephone
static float map_tel(v3 p,int*mm){float d=1e9f;U(p.y,1);U(mn(2-p.z,2.8f-p.y),2);v3 q=sub(p,V(.18f,1.5f,1.95f));U(smin(box(q,V(0,0,-.03f),V(.1f,.15f,.05f),.025f),box(q,V(0,-.1f,-.05f),V(.1f,.05f,.06f),.02f),.03f),4);U(box(q,V(0,.115f,-.1f),V(.06f,.012f,.03f),.005f),4);for(int i=0;i<12;i++)U(box(q,V(-.045f+(i%3)*.045f,.05f-(i/3)*.04f,-.085f),V(.014f,.012f,.008f),.004f),13);
 float a=.32f*sinf(T*3.6f+.6f);v3 o=V(.1f,1.4f,1.86f),h=V(.1f+.6f*sinf(a),1.4f-.6f*cosf(a),1.8f);{v3 ab=sub(h,o);float L0=len(ab);v3 u=mul(ab,1/L0);float t=dot(sub(p,o),u);if(t>-.03f&&t<L0+.03f){v3 r=sub(sub(p,o),mul(u,t));float ph=t*150;v3 s=V(u.y,-u.x,0);v3 c=add(mul(s,.014f*cosf(ph)),V(0,0,.014f*sinf(ph)));U((len(sub(r,c))-.0045f)*.45f,3);}else U(mn(len(sub(p,o)),len(sub(p,h)))-.01f,3);}
 {v3 r=sub(p,h);float c=cosf(a),s=sinf(a);r=V(r.x*c+r.y*s,-r.x*s+r.y*c,r.z);float g=box(r,V(0,-.13f,0),V(.02f,.095f,.016f),.012f);g=smin(g,cap(r,V(0,-.03f,.0f),V(0,-.03f,-.035f),.031f,.029f),.02f);g=smin(g,cap(r,V(0,-.23f,.0f),V(0,-.23f,-.035f),.031f,.029f),.02f);U(g,3);}
 U(box(p,V(-.55f,.42f,1.7f),V(.45f,.42f,.28f),.02f),11);U(box(p,V(-.45f,.87f,1.65f),V(.13f,.02f,.17f),.004f),12);U(cap(p,V(-.75f,.84f,1.7f),V(-.75f,.95f,1.7f),.04f,.045f),13);U(box(p,V(-.55f,1.75f,1.98f),V(.2f,.26f,.015f),0),13);U(box(p,V(.62f,1.5f,1.98f),V(.1f,.13f,.015f),0),11);U(cap(p,V(-.25f,.84f,1.75f),V(-.25f,.98f,1.75f),.045f,.03f),12);for(int i=0;i<5;i++)U(cap(p,V(-.25f,.98f,1.75f),V(-.25f+.08f*cosf(i*1.4f),1.2f+.03f*(i&1),1.75f+.05f*sinf(i*1.4f)),.004f,.014f),30);
 UM(prof(p,&PR,0,&m_));return d;}
// ---------- SC 71 : l'enveloppe
static float capot(v3 p){v3 q=p;q.y+=.05f*q.x*q.x+.05f*mx(0,.3f-q.z)*mx(0,.3f-q.z);return (box(q,V(0,.6f,1.2f),V(1.15f,.3f,1.3f),.12f)-.012f*ss(.1f,.0f,fabsf(fabsf(q.x)-.45f)))*.8f;}
static float map_env(v3 p,int*mm){float d=1e9f;U(p.y,33);U(capot(p),47);U(box(p,V(0,1.2f,2.75f),V(.95f,.35f,.3f),.12f),45);
 {float y0=.901f-.05f*B1*B1;v3 q=rotY(sub(p,V(B1,y0,.75f)),B2);U(box(q,V(0,.012f,0),V(.125f,.014f,.065f),.008f),35);U(box(q,V(.0f,.03f,.0f),V(.125f,.0015f,.05f),.0f),35);for(int i=0;i<5;i++)U(box(q,V(.10f+.013f*i,.008f+.005f*i,.004f*(i&1)),V(.08f,.0012f,.045f),0),31+20);}
 {float y0=.899f;v3 q=rotY(sub(p,V(-.2f,y0,.3f)),.45f);U(box(q,V(0,.004f,0),V(.17f,.004f+.003f*fabsf(sinf(q.x*24)),.1f),0)*.8f,35);q=sub(p,V(.17f,y0+.004f,.33f));U(mx(fabsf(len(V(q.x,0,q.z))-.02f)-.003f,fabsf(q.y)-.003f),3);U(cap(q,V(.015f,0,-.012f),V(.055f,0,-.05f),.007f,.005f),3);U(cap(q,V(-.005f,0,-.02f),V(-.012f,0,-.075f),.007f,.005f),3);}
 for(int s=0;s<2;s++){float g=s?1:-1;float x=s?B1+.27f+BQ[0]:B1-.27f-BQ[1];float y=.955f-.05f*x*x;v3 w=V(x+g*.06f,y,.72f);HFT=1.1f;U(hand(p,w,V(-g,-.08f,.0f),V(0,1,0),.12f,1.0f),3);HFT=1;v3 e=V(x+g*.38f,y+.16f,.95f);U(cap(p,add(w,V(g*.03f,.01f,.01f)),e,.045f,.075f),3);}
 UM(prof(p,&PR,0,&m_));U(jeune(p,&EL),3);if(p.z>25){static const float ME[3][4]={{-20,70,9,9},{6,95,12,8},{26,80,10,12}};for(int i=0;i<3;i++){v3 q=V(p.x-ME[i][0],p.y,p.z-ME[i][1]);float r=len(V(q.x,0,q.z));U(mx(r-ME[i][2]-.5f*mx(ME[i][3]*.5f-q.y,0),q.y-ME[i][3])*.6f,49);}}
 return d;}
// ---------- SC 72 : les liasses
static float map_lia(v3 p,int*mm){float d=1e9f;U(p.y,1);U(mn(3-p.z,2.6f-fabsf(p.x)),2);U(box(p,V(0,.73f,1.2f),V(.95f,.03f,.5f),.01f),11);
 {float ix=cl(roundf(p.x/.2f),-3,3),iz=cl(roundf((p.z-1.3f)/.115f),-2,2);for(int o=-1;o<2;o++){float jx=ix+o;if(jx<-3||jx>3)continue;float n=floorf(mx(0,(B1*(6+13*hash((int)(jx*13+iz*7+90)))-1.2f*fabsf(jx)*.6f)));n=mn(n,17);if(n<1)continue;v3 q=V(p.x-jx*.2f,p.y-.76f,p.z-1.3f-iz*.115f);float lv=cl(floorf(q.y/.03f),0,n-1);float of=.006f*(hash((int)(lv*31+jx*7+iz*3+50))-.5f)*2;U(box(V(q.x-of,q.y-lv*.03f-.015f,q.z),V(0,0,0),V(.088f,.0135f,.047f),.002f),35);U(box(V(q.x-of,q.y-lv*.03f-.015f,q.z),V(0,0,0),V(.016f,.0142f,.0478f),.001f),3);}}
 {for(int i=0;i<3;i++){float t=fmodf(T*(2.6f+T*3)+i*.33f,1);v3 c=V(-.55f+.55f*i,1.9f-1.0f*t,1.1f+.1f*i);v3 q=rotY(sub(p,c),t*3+i);U(box(q,V(0,0,0),V(.088f,.0135f,.047f),.002f),35);}}
 {v3 q=rotY(sub(p,V(.45f,.775f,.83f)),.5f);v3 m=V(fabsf(q.x),q.y,q.z);float s=len(V(mx(fabsf(m.x-.036f)-.014f,0),mx(fabsf(q.y-.008f)-.006f,0),0))-.012f;U(mx(fabsf(s)-.002f,fabsf(q.z)-.003f),3);U(cap(m,V(.064f,.008f,0),V(.05f,.002f,.12f),.002f,.002f),3);}
 U(cap(p,V(-.7f,.76f,.9f),V(-.7f,.86f,.9f),.04f,.043f),13);U(cap(p,V(0,2.35f,1.3f),V(0,3.2f,1.3f),.008f,.008f),4);{v3 q=sub(p,V(0,2.35f,1.3f));float r=len(V(q.x,0,q.z));U(mx(fabsf(r-(.1f-q.y*1.1f))-.01f,fabsf(q.y+.06f)-.1f)*.6f,4);U(len(sub(q,V(0,-.1f,0)))-.05f,14);}
 for(int i=0;i<4;i++)U(box(p,V(-1.6f+i*1.05f,.5f+.25f*(i&1),2.75f),V(.4f,.5f+.25f*(i&1),.22f),.01f),i&1?11:12);U(box(p,V(0,1.8f,2.85f),V(2.0f,.03f,.15f),.0f),11);for(int i=0;i<6;i++)U(box(p,V(-1.4f+i*.5f,1.95f+.04f*(i&1),2.85f),V(.12f,.13f+.04f*(i&1),.1f),.01f),i%3?12:13);return d;}
// ---------- SC 73 : l'ombre
static float map_omb(v3 p,int*mm){float d=1e9f;U(p.y,1);U(mn(3-p.z,3.2f-fabsf(p.x)),2);U(box(p,V(-1.45f,1.1f,2.75f),V(.35f,.03f,.22f),0),11);U(box(p,V(-1.45f,1.65f,2.75f),V(.35f,.03f,.22f),0),11);for(int i=0;i<4;i++)U(box(p,V(-1.68f+.16f*i,1.24f+.03f*(i&1)+(i>1?.55f:0),2.75f),V(.065f,.11f+.03f*(i&1),.1f),.01f),i&1?13:12);
 U(cap(p,V(1.5f,0,2.85f),V(1.5f,3.2f,2.85f),.06f,.06f),4);U(cap(p,V(1.3f,2.6f,2.85f),V(2.8f,2.6f,2.85f),.04f,.04f),4);U(cap(p,V(1.25f,0,2.5f),V(1.25f,.42f,2.5f),.17f,.17f),4);U(box(p,V(-1.4f,.3f,2.6f),V(.35f,.3f,.3f),.02f),11);U(box(p,V(-1.35f,.72f,2.6f),V(.25f,.12f,.22f),.02f),12);U(cap(p,V(1.35f,.0f,.9f),V(1.3f,.02f,.9f),.05f,.05f),4);UM(prof(p,&PR,0,&m_));U(cap(p,V(-1.0f,1.9f,.5f),V(-1.0f,3.4f,.5f),.02f,.02f),4);return d;}
static float ombre2(float x,float y,float hat,float turn){// silhouette 2D, hauteur 1 : manteau, tete, chapeau ; turn 0 de face, 1 de profil
 float s=mx(fabsf(x)-(.15f+.05f*ss(.7f,.0f,y)),mx(y-.7f,-y));s=smin(s,len(V(mx(fabsf(x)-.09f,0),y-.7f,0))-.085f,.05f);s=smin(s,mx(fabsf(x)-.035f,fabsf(y-.8f)-.06f),.03f);
 float hx=.02f*turn;float h=len(V((x-hx)/.88f,(y-.885f)*.86f,0))-.066f;h=mn(h,mx(fabsf(x-hx-.0f)-.04f+.3f*fabsf(y-.8f),fabsf(y-.825f)-.03f));
 if(turn>0){h=mn(h,(mx(fabsf(y-.875f+.35f*(x-hx-.08f))-.014f,fabsf(x-hx-.062f)-.026f*turn))*.9f);h=mn(h,mx(fabsf(x-hx-.045f)-.022f*turn,fabsf(y-.805f)-.022f));}
 if(hat>0){float yb=.932f+(1-hat)*.25f;h=mn(h,mx(fabsf(x-hx)-(.125f+.01f*turn),fabsf(y-yb-.1f*(x-hx)*(x-hx)*4)-.008f));h=mn(h,mx(fabsf(x-hx)-(.074f-.1f*(y-yb)),fabsf(y-yb-.038f)-.04f));}
 return mn(s,h);}
// ---------- SC 74 : dans le camping-car, porte ouverte sur le desert
static float map_seuil(v3 p,int*mm){float d=1e9f;U((p.z>2?p.y+.55f-.05f*fbm2(p.x,p.z):p.y),p.z>2?33:1);U(mx(fabsf(p.z-2)-.06f,-box(p,V(0,1.0f,2),V(.72f,1.05f,.4f),0)),2);U(mx(box(p,V(0,1.0f,1.93f),V(.79f,1.12f,.04f),.01f),-box(p,V(0,1.0f,2),V(.72f,1.05f,.4f),0)),4);U(mn(1.55f-fabsf(p.x),2.35f-p.y)+(p.z>2?90:0),2);
 U(box(p,V(-1.15f,.45f,1.2f),V(.35f,.45f,.6f),.02f),11);U(box(p,V(1.15f,.8f,1.3f),V(.35f,.025f,.5f),.01f),11);U(cap(p,V(1.0f,.83f,1.2f),V(1.0f,.92f,1.2f),.04f,.042f),13);U(box(p,V(-1.2f,1.0f,1.3f),V(.2f,.1f,.25f),.05f),12);{float x=fabsf(p.x)-.86f;U(box(V(x,p.y,p.z),V(0,1.25f,1.86f),V(.1f,.85f,.02f+.018f*sinf(p.x*60)),.01f)*.6f,12);}U(cap(p,V(-.5f,2.2f,1.0f),V(-.5f,1.75f+.02f*sinf(T*4),1.0f),.006f,.03f),12);for(int i=0;i<3;i++)U(cap(p,V(1.05f+.12f*i,2.25f,1.5f),V(1.05f+.12f*i,1.95f,1.5f),.01f,.05f),4);
 U(habit(p,0),3);U(habit(p,1),3);if(p.z>12){static const float ME[3][4]={{-16,70,9,9},{5,95,12,8},{20,80,10,12}};for(int i=0;i<3;i++){v3 q=V(p.x-ME[i][0],p.y,p.z-ME[i][1]);float r=len(V(q.x,0,q.z));U(mx(r-ME[i][2]-.5f*mx(ME[i][3]*.5f-q.y,0),q.y-ME[i][3])*.6f,49);}}
 {v3 q=rotY(sub(p,V(1.9f,-.5f,9.5f)),1.2f);UM(auto1(q,0,&m_));}return d;}
// ---------- SC 75 : photo de famille
static float map_photo(v3 p,int*mm){float d=1e9f;U(-p.z,2);U(mx(box(p,V(0,1.5f,-.03f),V(.48f,.6f,.04f),.012f),-box(p,V(0,1.5f,-.05f),V(.4f,.52f,.05f),0)),11);U(box(p,V(0,1.5f,-.012f),V(.41f,.53f,.008f),0),36);U(box(p,V(0,.74f,-.2f),V(1.4f,.03f,.2f),.01f),11);U(cap(p,V(-.55f,.77f,-.25f),V(-.55f,.98f,-.25f),.06f,.045f),12);for(int i=0;i<6;i++)U(cap(p,V(-.55f,.98f,-.25f),V(-.55f+.13f*cosf(i),1.22f+.05f*(i&1),-.25f+.05f*sinf(i)),.005f,.022f),30);U(box(p,V(.5f,.82f,-.22f),V(.13f,.045f,.09f),.004f),12);U(box(p,V(.52f,.9f,-.22f),V(.12f,.03f,.08f),.004f),13);U(box(p,V(.85f,1.55f,-.03f),V(.16f,.2f,.02f),0),11);U(box(p,V(-.86f,1.65f,-.03f),V(.15f,.2f,.02f),0),11);return d;}
static float map_b(v3 p,int*mm){switch(SC){case 60:return map_des(p,mm);case 61:return map_lun(p,mm);case 62:return map_classe(p,mm);case 63:return map_domi(p,mm);case 64:return map_med(p,mm);case 65:return map_maisB(p,mm);case 66:return map_por(p,mm);case 68:return map_voit(p,mm);case 69:return map_elv(p,mm);case 70:return map_tel(p,mm);case 71:return map_env(p,mm);case 72:return map_lia(p,mm);case 73:return map_omb(p,mm);case 74:return map_seuil(p,mm);}return map_photo(p,mm);}
// chiffres verts : 1 sur la radio, 2 sur la porte, 3 sur la facade, 4 et 5 dans le sable
static float paint_b(v3 p){if(SC==60&&DIGN&&p.y<.3f)return numsable(p);
 if(SC==64&&VAR==0&&p.z>3.85f)return ss(.012f,-.006f,dig(1,p.x/1.12f,(p.y-1.7f)/1.12f))*(fabsf(p.x)<.56f);
 if(SC==66&&VAR==0){float e=EXPL;if(e<=0)return p.z>2.9f&&fabsf(p.x)<.54f?ss(.015f,-.01f,dig(2,p.x/1.55f,(p.y-1.12f)/1.55f)+.02f*(fbm2(p.x*14,p.y*14)-.45f)):0;
  for(int i=0;i<6;i++){float cx=(i&1)?.27f:-.27f,cy=.36f+(i/2)*.7f;v3 c=V(cx*(1+2.0f*e*hash(i+4)),cy+e*(.5f*hash(i+2)-.1f)-1.2f*e*e,2.98f-e*(2.4f+1.6f*hash(i)));v3 q=sub(p,c);float a=e*(3+3*hash(i+8))*(i&1?1:-1);q=rotY(q,a);float b=e*(2+2*hash(i+5));q=V(q.x,q.y*cosf(b)-q.z*sinf(b),q.y*sinf(b)+q.z*cosf(b));if(box(q,V(0,0,0),V(.271f,.351f,.025f),0)<.004f)return q.z<0?ss(.015f,-.01f,dig(2,(q.x+cx)/1.55f,(q.y+cy-1.12f)/1.55f)):0;}return 0;}
 if(SC==69&&VAR==2&&p.z>-.1f&&p.z<.06f)return ss(.012f,-.008f,dig(3,p.x/3.9f,(p.y-2.75f)/3.9f)+.015f*(fbm2(p.x*7,p.y*7)-.45f));
 return 0;}
static float cotes(float x,float y){// radio du thorax : cotes et colonne (0..1)
 float c=.75f*ss(.035f,.015f,fabsf(x))*(.75f+.25f*ss(.0f,.02f,fabsf(rep(y,.075f))-.008f));for(int i=0;i<7;i++){float y0=.36f-i*.1f-.55f*x*x*2+.0f;float e=fabsf(y-y0+.28f*fabsf(x)-.05f);c=mx(c,.55f*ss(.017f,.007f,e)*ss(.36f,.3f,fabsf(x))*(1-.6f*ss(.0f,.4f,fabsf(x))*0));}c=mx(c,.6f*ss(.02f,.008f,fabsf(y-.42f+.25f*fabsf(x)))*(fabsf(x)<.34f));return c;}
static float alb_b(v3 p,v3 n,int m,float al){
 switch(m){case 1:al=.3f*(fabsf(rep(p.x,.2f))<.005f?.5f:1)*(.85f+.15f*sinf(p.z*2+floorf(p.x/.2f)*5));if(SC==69||SC==66&&VAR>0)al=.22f+.08f*fbm2(p.x*6,p.z*6);break;
 case 2:al=.42f*(fabsf(rep(p.x+p.z,.26f))<.06f?.88f:1);if(SC==69||SC==66&&VAR>0)al=.36f*(fabsf(rep(p.y,.2f))<.014f?.55f:1);if(SC==73)al=.62f;if(SC==62)al=.45f;break;
 case 4:al=.12f;break;case 11:al=.16f;break;case 12:al=.24f;break;case 13:al=.7f;break;case 30:al=.12f+.12f*fbm2(p.x*9,p.y*9+p.z*7);break;case 31:al=.6f;break;
 case 33:{float g=fbm2(p.x*3.1f,p.z*3.1f);al=.5f+.16f*g+.05f*(hash((unsigned)(floorf(p.x*40)*7919+floorf(p.z*40)*10007))-.5f);float q=numsable(p);al=mix(al,.6f,q);}break;
 case 34:al=0;break;case 35:{al=.74f;if(SC==65){float q=fabsf(rep(p.x*.8f+p.z*.6f,.03f));al*=q<.005f?.45f:1;}}break;case 36:al=.05f;break;
 case 40:{v3 q=rvL(p);al=.55f-.1f*fbm2(q.z*3,q.y*5);float s=q.y-1.38f-.16f*sinf(q.z*.9f);if(fabsf(q.x)>1.0f){if(fabsf(s)<.09f)al=.14f;else if(fabsf(s-.17f)<.03f)al=.2f;}if(q.y<.72f)al*=.6f;}break;
 case 41:al=.055f;break;case 42:al=.6f;break;case 43:al=.02f;break;case 44:al=.13f;break;case 45:al=.03f;break;case 46:al=.8f;break;case 47:al=SC==71?.24f:SC==60?.05f:.05f;break;case 48:al=.2f;break;case 49:al=.26f+.05f*sinf(p.y*1.3f+fbm2(p.x*.1f,p.z*.1f)*4);if(SC==69)al=.12f;break;case 50:al=.6f;break;case 51:al=.62f;break;}
 if(SC==62&&m==36){al=.2f+.07f*fbm2(p.x*3,p.y*5);float c=1e9f;float x=p.x,y=p.y-1.75f;for(int i=0;i<4;i++){float hx=x-(-1.75f+i*.42f+(i==3?1.6f:0)),hy=y-.22f+(i&1)*.24f;v3 k=V(fabsf(hx),fabsf(hy),0);float h=fabsf(mx(k.x*.866f+k.y*.5f,k.y)-.13f);c=mn(c,h);}
  for(int i=0;i<4;i++)c=mn(c,seg2(x,y,-.1f+.0f*i,.4f-i*.2f,.3f+.35f*hash(i+3)+.2f,.4f-i*.2f));c=mn(c,seg2(x,y,1.05f,-.45f,2.2f,-.45f));c=mn(c,seg2(x,y,1.05f,-.45f,1.05f,.45f));if(x>1.05f&&x<2.2f)c=mn(c,fabsf(y+.4f-.75f*powf(cl((x-1.05f)/1.1f,0,1),2.2f))*.7f);al=mix(al,.95f,ss(.016f,.008f,c));}
 if(SC==73&&m==2&&p.z>2.9f&&B1>0){float k=B1;float s=ombre2((p.x-B2)/k,p.y/k,BQ[0],BQ[1]);al*=1-.96f*ss(.012f,-.004f,s);}
 if(SC==66&&VAR==1&&p.z>2.8f&&m!=3&&m!=14){float k=B1;float X=(p.x+.05f)/k,Y=(p.y+(1-BQ[0])*2.6f)/k;float s=ombre2(X,Y,0,0);{float a=B2;float hx=.30f-.02f*a,hy=.93f-.06f*a;s=smin(s,seg2(X,Y,.12f,.7f,.29f,.66f)-.05f,.02f);s=smin(s,seg2(X,Y,.29f,.66f,hx,hy)-.036f,.02f);s=smin(s,len(V(X-hx,(Y-hy-.03f)*.85f,0))-.047f,.02f);}al*=1-.93f*ss(.02f,-.01f,s);}
 return al;}
static v3 skyL(v3 r){float s=mx(0,dot(r,SUND));float b=mix(1.15f,.55f,ss(-.02f,.6f,r.y));b+=1.1f*powf(s,40)+.35f*powf(s,6);float c=fbm2(r.x/(fabsf(r.y)+.18f)*1.3f+5,1.6f/(fabsf(r.y)+.18f));b+=.35f*ss(.42f,.62f,c)*ss(.0f,.12f,r.y);return V(b*DAY,0,0);}
static float gyro(int i){float a=fmodf(T*1.25f+(i&1)*.5f,1);return a<.42f?1:.06f;}
static float bg_b(v3 r){return SC==60||SC==69||SC==71||SC==74||SC==61?skyL(r).x:bgG;}
static float emis_b(v3 p,v3 r,int m){
 if(SC==60&&DIGN&&m==33){float q=numsable(p);return .5f*q;}
 if(SC==66&&VAR==0&&m==31)return .3f*paint_b(p);if(SC==69&&VAR==2&&m==2)return .3f*paint_b(p);
 if(m==50){float h=cl(p.y/7,0,1);return .16f+.22f*h;}
 if(m==42)return .5f;if(m==41&&SC==60)return .1f;
 if(m==48)return 3.2f*gyro(p.x>(SC==60?roundf(p.x/2.7f)*2.7f:0));
 if(m==43){float cx=p.x>0?.037f:-.037f;float x=(p.x-cx)/.028f,y=(p.y-.008f)/.02f;float ho=-.12f-.06f*x*x;float b=y>ho?.95f-.35f*(y-ho):.5f;if(y<ho){float w=fabsf(x*.9f+.1f)/(ho-y+.05f);b=w<.5f?.72f:.4f;}
  float gr=B1;float dy=y-ho,dc=len(V(x*.8f,dy*1.3f-.05f,0))-(.32f+.28f*gr)-.05f*sinf(x*12+T*3);if(y>ho-.03f)b=mix(b,.26f,ss(.08f,-.05f,dc));
  for(int i=0;i<2;i++){float lx=(i?.17f:-.17f)*(1+gr);float q=len(V(x-lx,(y-ho-.1f)*.8f,0));b+=2.8f*gyro(i)*expf(-q*q/(.006f+.012f*gr))+.5f*gyro(i)*expf(-q*q/.09f);}return b*(1-B2*.0f);}
 if(m==34){if(SC==62)return 1.25f;if(SC==63)return 1.15f-.25f*p.y;if(SC==65)return 1.35f-.2f*fabsf(p.y-1.5f);if(SC==66)return .95f-.12f*fabsf(p.x);
  if(SC==68){float a=atan2f(p.x,p.z);float y=p.y;float sc=a*6+(fabsf(a)>.35f?T*7*(a>0?1:-1):0);float z=T*1.2f;(void)z;float b=.95f-.12f*y;float hs=hash((int)floorf(sc)+300);float hh=.9f+1.7f*hs;if(y<hh&&fabsf(rep(sc-.5f,1))<.42f)b=.28f+.1f*hs;if(y<.75f)b=.42f;if(fabsf(rep(sc,3.7f))<.06f)b=.12f;return b;}}
 if(m==14){if(SC==62)return .95f+.15f*sinf(T*9+p.x*4);if(SC==65||SC==72)return 4;if(SC==66)return 2.4f;if(SC==69)return VAR==2?.25f:1.1f;if(SC==60)return VAR==5||VAR==7?.4f:.25f;return 1.2f;}
 if(SC==64&&m==36){float x=p.x,y=p.y-1.7f;float ed=mx(fabsf(x)-.47f,fabsf(y)-.59f);float b=1.5f;if(ed<0){b=.42f+.1f*y;float lu=mn(ell(V(fabsf(x),y,0),V(.2f,.06f,0),V(.145f,.34f,1)),1);b=mix(b,.09f,ss(.03f,-.03f,lu));b=mx(b,.8f*cotes(x,y));b=mx(b,.55f*ss(.03f,-.03f,ell(V(x,y,0),V(.07f,-.12f,0),V(.12f,.15f,1))));float q=len(V(x-.2f,y-.0f,0));float pu=VAR==2?1+.25f*sinf(T*8):1;b=mx(b,1.7f*ss(.055f*pu,.02f,q+.02f*fbm2(x*30,y*30)));}
  if(VAR==0){float g=paint_b(p);b=mix(b*.7f,.95f,g);}return b*B1;}
 if(SC==75&&m==36){float x=p.x,y=p.y-1.5f;float ed=mx(fabsf(x)-.33f,fabsf(y)-.44f);float b=.6f;if(ed<0){b=.5f+.25f*y;static const float PX[3]={.12f,-.12f,.0f},PK[3]={.78f,.72f,.48f};for(int i=0;i<3;i++){float s=homme2(x-PX[i]*(i==2?1:1.2f),y+.44f,PK[i]);b=mix(b,i==2?.02f:.05f+.05f*i,ss(.004f,-.002f,s));}{float hx=x-.144f,hy=y+.44f-.655f;b=mix(b,.55f,ss(.004f,.001f,fabsf(len(V(fabsf(hx)-.024f,hy,0))-.015f)));}}
  // fissures
  float c=1e9f;for(int i=0;i<9;i++){float a=i*.698f+.3f*hash(i+3);float L_=(.1f+.7f*hash(i+7))*ss(.25f,.5f,T);v3 o=V(.13f,.2f,0);float px=o.x,py=o.y;for(int j=0;j<3;j++){float a2=a+.5f*(hash(i*3+j)-.5f);float nx=px+L_/3*cosf(a2),ny=py+L_/3*sinf(a2);c=mn(c,seg2(x,y,px,py,nx,ny));px=nx;py=ny;}}if(T>.25f){b=mix(b,1.6f,ss(.004f,.0015f,c));}return b*.75f;}
 if(SC==62&&m==2)return .05f;return 0;}
static void setup_b(float T){if(!CHI)CHI=ld("chiffres.f32",0);memset(&K1,0,sizeof K1);K1.k=1;K1.pos=V(0,1e3f,0);K2=K3=K1;ADN=0;FARZ=0;HTEMP=0;HEADY=0;PITCH=0;DOORA=0;ABK=1;
 pers(&PR,V(0,1e3f,0),0,1);EL=CO=CO2=FE=PR;RVP=V(0,1e3f,0);RVA=RVTI=RVPI=0;PANX=-99;for(int i=0;i<8;i++)BQ[i]=0;DAY=1;EXPL=0;B1=B2=0;DIGN=0;SUND=nrm(V(.18f,.30f,1));fogD=.03f;amb=.1f;bgG=0;TM=30;
 float z1;
 if(SC==60){fogD=.004f;TM=190;amb=.42f;
  if(VAR==0){pers(&PR,V(.0f,.02f,0),3.1416f-.15f,1);bras(&PR,0,V(-.33f,1.2f,-.02f),V(-.5f,1.02f,.1f+.05f*sinf(T*6)));bras(&PR,1,V(.32f,1.17f,-.02f),V(.42f,.93f,.12f));PR.pos.x+=.03f*sinf(T*8);float u=eo(T/.85f);PANX=-1.9f+.4f*T;B1=2.25f+.2f*sinf(T*4);B2=1.6f;RVP=V(2.6f,.1f,13);RVA=.6f;RVTI=.12f;cam(V(.35f*(1-u)+HX,.3f+HY,mix(-4.4f,-2.4f,u)),V(0,mix(1.3f,1.45f,u),0),.03f*sinf(T*9),1.12f*(1+.1f*ss(.62f,.72f,T)));}
  if(VAR==1){z1=.13f*ss(.62f,.75f,T);float x=-1.2f+1.25f*T;pers(&PR,V(x,.02f,0),-1.5708f,1);PR.wa=.42f;PR.wp=T*8;PR.bow=.05f+.03f*sinf(T*8);bras(&PR,0,V(-.3f,1.18f,.1f*sinf(T*8)),V(-.4f,1.05f,.3f));bras(&PR,1,V(.3f,1.15f,-.12f),V(.36f,.98f,.12f+.15f*sinf(T*8)));PR.pos.y+=.02f*fabsf(sinf(T*8));RVP=V(2.0f,-.32f,6.2f);RVA=1.15f;RVTI=.2f;RVPI=-.13f;cam(V(x*.8f+.3f+HX*1.5f,.95f+HY*1.5f,-3.0f),V(x*.8f+.35f,1.12f,0),.05f*sinf(T*5),1.22f*(1+z1));SUND=nrm(V(-.25f,.35f,1));}
  if(VAR==2||VAR==9){float u=VAR==2?eo(T/.95f):.55f+.45f*T/1.6f;BQ[0]=VAR==2?mix(34,17,u):21-5*T;pers(&PR,V(-.0f,.02f,0),.0f,1);PR.pos.x+=.02f*sinf(T*7);bras(&PR,0,V(-.31f,1.16f,-.02f),V(-.4f,.92f,.08f));bras(&PR,1,V(.31f,1.16f,-.02f),V(.39f,.9f,.08f));
   if(VAR==2)cam(V(.75f-.2f*u+HX,1.35f+HY,-3.4f+.8f*u),V(.05f,1.45f,10),.02f*sinf(T*7),1.25f*(1+.14f*ss(.85f,.97f,T)));else{cam(V(.3f*(1-T)+HX*2,.35f+HY*2,-3.2f+.5f*T),V(0,1.42f,0),.03f*sinf(T*9),1.15f*(1+.12f*ss(.9f,1.02f,T)));}SUND=nrm(V(-.3f,.36f,1));}
  if(VAR==3){float t=1.05f-T;float x=-.75f+.95f*t;pers(&PR,V(x,.02f,-3.1f),-1.5708f,1);PR.wa=.5f;PR.wp=t*13;RVP=V(1.2f-7.5f*(1.05f-t)*(1.05f-t)*1.2f,.04f,10.f);RVA=1.5708f;RVTI=.03f*sinf(T*30);cam(V(.0f+HX*3,1.3f+HY*3+.03f*(hash((int)(T*30))-.5f),-6.6f),V(.0f,1.55f,2),0,1.25f);SUND=nrm(V(.1f,.3f,1));}
  if(VAR==4){DIGN=4;DIGC=V(0,0,0);DIGH=6.6f;DAY=.9f;cam(V(.0f+HX,13.4f-1.3f*eo(T/.4f)+HY,-.6f),V(0,0,0.05f),.05f+.04f*T,1.55f);SUND=nrm(V(-1,.42f,.3f));}
  if(VAR==5){DIGN=4;DIGC=V(-.4f,0,0);DIGH=8.4f;DAY=.9f;RVP=V(.2f,.0f,-10.2f+6.4f*T);RVA=3.1416f-.06f;RVTI=.02f*sinf(T*14);cam(V(2.4f-.3f*T+HX,15.0f+HY,-7.0f+.8f*T),V(-.1f,.2f,.0f),.05f,1.4f);SUND=nrm(V(-1,.42f,.6f));}
  if(VAR==6){DAY=.85f;RVP=V(.0f,.05f+.02f*fabsf(sinf(T*15)),4.2f+6.5f*T);RVA=3.1416f;RVTI=.025f*sinf(T*11);cam(V(-2.3f+HX*2,.55f+HY*2,.3f+2.4f*T),V(.2f,1.7f,10+5*T),.03f,1.25f);SUND=nrm(V(.35f,.2f,1));}
  if(VAR==7){DAY=.8f;RVP=V(1.2f,.1f,14);RVA=.9f;float u=eo(T/1.3f);cam(V(-1+HX*2,3.4f+13*u+HY*2,4-26*u),V(.8f,2.2f,14),.02f,1.3f);SUND=nrm(V(.4f,.22f,1));}
  if(VAR==8){DIGN=5;DIGC=V(0,0,.55f);DIGH=2.1f;DAY=.62f;B1=mix(-.05f,.52f,ss(.0f,.8f,T));RVP=V(1.9f,.0f,9.5f);RVA=.8f;cam(V(.12f+HX*.3f,1.75f+HY*.3f,-1.75f+.25f*T),V(0,.1f,.75f),.04f,1.15f);SUND=nrm(V(-.6f,.25f,1));}
  if(VAR==10){pers(&PR,V(-.1f,.02f,0),.0f,1);bras(&PR,1,V(.3f,1.15f,-.02f),V(.36f+.006f*sinf(T*40),.92f,.05f));PR.gun=1;RVP=V(-9,0,20);RVA=.7f;cam(V(.55f+HX*.3f,.68f+HY*.3f,-1.0f+.12f*T),V(.33f,.80f,0),.05f,1.75f*(1+.12f*ss(.3f,.42f,T)));SUND=nrm(V(.35f,.2f,1));FARZ=5;}
  if(VAR==11){BQ[0]=22-9*T;pers(&PR,V(0,.02f,0),0,1);PR.pos.x+=.01f*sinf(T*20);cam(V(.02f+HX,.24f+HY+.02f*sinf(T*31),-1.55f),V(.0f,.78f,6),.0f,1.0f*(1+.12f*ss(.55f,.67f,T)));SUND=nrm(V(-.3f,.36f,1));}
  {v3 ta=V(0,1,VAR==7?14:2);LI(add(ta,mul(SUND,70)),ta,-2,-3,70*70*1.75f*DAY,0,1);}}
 if(SC==61){B1=VAR==1?.35f+.65f*ss(0,1.3f,T):.15f+.35f*eo(T/2);float z=.12f*ss(.45f,.58f,T);DAY=.95f;SUND=nrm(V(.2f,.3f,1));cam(V(.035f-.02f*T+HX*.04f,.0f+HY*.04f,-.36f+(VAR==1?.05f*T:0)),V(0,.008f,.02f),.03f*sinf(T*3),1.55f*(1+z));LI(V(.5f,.9f,1.2f),V(0,0,.05f),-2,-3,2.4f,0,0);LI(V(-.6f,.5f,.5f),V(0,0,.05f),-2,-3,.5f,0,0);amb=.05f;fogD=.0f;TM=5;}
 if(SC==62){if(VAR==0){pers(&PR,V(-.55f+.1f*T,0,9.1f),.12f,1);bras(&PR,1,V(.3f,1.4f,.2f),V(.27f+.05f*sinf(T*12),1.62f+.04f*cosf(T*12),.45f));cam(V(.72f-.12f*T+HX*.5f,1.62f+HY*.5f,.35f+.4f*T),V(-.12f,1.42f,9),.0f,1.55f*(1+.1f*ss(.75f,.88f,T)));NEARZ=1.7f;}
  else{pers(&PR,V(-.2f,0,9.0f),.05f,1);bras(&PR,1,V(.3f,1.4f,.2f),V(.27f+.05f*sinf(T*9),1.62f+.04f*cosf(T*9),.45f));PR.bow=.02f;cam(V(.55f+HX*.4f,1.35f+HY*.4f,4.6f+.35f*T),V(-.1f,1.42f,9),.03f,1.5f);NEARZ=1.2f;}
  LI(V(-3.5f,2.5f,6.6f),V(1,.6f,6.8f),-2,-3,15,1.6f,1);LI(V(-.6f,2.95f,9.0f),V(0,1.6f,9.97f),-2,-3,VAR?7:9,0,0);amb=.2f;fogD=.035f;TM=14;}
 if(SC==63){if(VAR==0){float t0=1.18f;for(int i=0;i<4;i++){float a=cl((T-t0-.085f*i)/.13f,0,1);BQ[i]=(i==3?1.36f:.98f)*a*a+.03f*hit(T,t0+.085f*i+.13f,18)*sinf(T*60)*(a>=1);}BQ[4]=.05f*hit(T,t0+.4f,5)*sinf((T-t0-.4f)*28)*(T>t0+.4f);B1=mix(-.24f,-.137f,eo((T-.25f)/.8f))+.012f*ss(t0-.05f,t0+.1f,T);cam(V(-.15f+.02f*T+HX*.02f,.075f+HY*.02f,-.31f),V(-.105f,.018f,.01f),.03f,1.2f*(1+.1f*ss(1.3f,1.42f,T)));}
  else{for(int i=0;i<4;i++)BQ[i]=i==3?1.36f:.98f;BQ[4]=.17f*sinf(T*8.5f)*(1-.25f*T);B1=-1;cam(V(-.01f+HX*.02f,.05f+HY*.02f,-.19f+.03f*T),V(.045f,.04f,.01f),.05f,1.35f*(1+.13f*ss(.6f,.73f,T)));}
  FARZ=.52f;LI(V(-.35f,.95f,1.3f),V(0,0,0),-2,-3,1.7f,.3f,1);LI(V(-.6f,.6f,-.5f),V(0,0,0),-2,-3,.16f,0,0);amb=.12f;fogD=.05f;TM=4;}
 if(SC==64){B1=VAR==0?mix(.15f,1,ss(.0f,.06f,T))*(T>.1f&&T<.14f?.5f:1):.8f;if(VAR==0)cam(V(HX*.5f,1.62f+HY*.5f,1.75f+.35f*eo(T/.4f)),V(0,1.68f,4),.03f,1.35f);
  if(VAR==1){pers(&FE,V(.72f,0,2.95f),-2.2f,1);bras(&FE,0,V(-.24f,1.14f,.08f),V(-.1f,1.12f,.28f));bras(&FE,1,V(.24f,1.14f,.08f),V(.1f,1.1f,.28f));FE.bow=.02f;PITCH=-.0f;cam(V(-.4f+.1f*T+HX*.3f,1.3f+HY*.3f,-.35f+.2f*T),V(.1f,1.22f,4),.0f,1.5f*(1+.1f*ss(.85f,.98f,T)));}
  if(VAR==2)cam(V(.1f+HX*.15f,1.68f+HY*.15f,2.75f+.45f*T),V(.12f,1.68f,4),.04f*T,1.6f);
  LI(V(0,1.7f,3.7f),V(0,1.2f,0),.35f,-.2f,VAR==0?5:8.5f,1.3f,1);LI(V(-1.8f,2.5f,.3f),V(0,1,3),-2,-3,.9f,0,0);amb=.09f;fogD=.05f;TM=9;}
 if(SC==65){if(VAR==0){pers(&FE,V(.12f,0,2.75f),1.5708f+.12f,1);bras(&FE,0,V(-.25f,1.14f,-.07f),V(-.19f,.98f,.13f));bras(&FE,1,V(.25f,1.14f,-.07f),V(.18f,1.1f,.17f));FE.bow=.035f;cam(V(-.35f+.3f*T+HX*.3f,1.32f+HY*.3f,.1f),V(.05f,1.3f,3.5f),.0f,1.55f);LI(V(.2f,2.6f,5.2f),V(0,.4f,1),-2,-3,1,0,0);LI(V(.1f,1.9f,3.6f),V(0,.3f,1),.3f,-.2f,10,2,1);amb=.13f;fogD=.05f;}
  if(VAR==1){B1=1.75f-.62f*eo(T/.7f);cam(V(.28f-.1f*T+HX*.2f,1.62f+HY*.2f,.0f+.1f*T),V(0,.98f,1.85f),.03f,1.35f);LI(V(0,1.55f,1.5f),V(0,0,1.5f),.4f,.05f,3.0f,1.0f,1);LI(V(-2,2.2f,3),V(0,1,2),-2,-3,1.0f,0,0);amb=.05f;fogD=.06f;}
  if(VAR==2){cam(V(.55f-.25f*T+HX*.3f,1.45f+HY*.3f,-3.1f+.25f*T),V(.06f,1.42f,1),.0f,1.85f*(1+.12f*ss(1.0f,1.12f,T)));NEARZ=1.9f;LI(V(0,1.98f,1.9f),V(0,0,1.9f),-2,-3,4.6f,.5f,1);LI(V(0,2.6f,3.4f),V(0,1.6f,4.2f),-2,-3,2.2f,0,0);LI(V(-5,4,-4),V(0,1,0),-2,-3,8,0,0);amb=.07f;fogD=.04f;}TM=10;}
 if(SC==66){if(VAR==0){EXPL=T>.52f?(T-.52f)*1.6f:0;pers(&CO,V(-.12f,0,4.6f-2.2f*mx(0,T-.5f)),3.1416f,1.08f);CO.wa=.35f;CO.wp=T*9;pers(&CO2,V(.62f,0,5.6f-2*mx(0,T-.5f)),3.1416f,1.02f);cam(V(.22f+HX*(1+4*hit(T,.52f,6)),1.25f+HY*(1+4*hit(T,.52f,6)),-.2f),V(0,1.15f,3),.03f+.04f*hit(T,.52f,8)*sinf(T*60),1.3f);
   LI(V(.0f,2.0f,8.5f),V(0,1.0f,0),.8f,.4f,T>.52f?170:20,T>.52f?16:2,1);LI(V(.6f,2.2f,.2f),V(0,1.1f,3),.6f,.2f,8.5f,.3f,0);amb=.13f;fogD=.06f;TM=14;if(T>.52f)EXPO=1+.5f*hit(T,.52f,10);}
  if(VAR==1){B1=2.35f+.3f*T;BQ[0]=eo(T/.8f);float kn=0;for(int i=0;i<3;i++){float t=T-(1.0f+.19f*i);if(t>-.08f&&t<.09f)kn=mx(kn,1-fabsf(t)/.09f);}B2=kn;cam(V(.55f-.1f*T+HX*(.3f+2*kn),1.25f+HY*(.3f+2*kn),-.55f+.15f*T),V(0,1.5f,3),.03f,1.25f);LI(V(-.4f,1.5f,-3.5f),V(0,1.5f,3),.9f,.72f,95,2,0);amb=.05f;fogD=.05f;TM=9;}
  if(VAR>=2){pers(&PR,V(-.42f,0,1.85f),-1.5708f+.1f,1.02f);pers(&EL,V(.46f,0,1.85f),1.5708f-.1f,.97f);bras(&EL,0,V(-.27f,1.12f,.03f),V(-.24f,.9f,.12f));bras(&EL,1,V(.27f,1.12f,.03f),V(.24f,.9f,.12f));
   if(VAR==2){bras(&PR,0,V(-.27f,1.2f,.12f),mix3(V(-.26f,.9f,.1f),V(-.2f,1.22f,.36f),eo((T-.3f)/.3f)));EL.bow=.02f;cam(V(.35f-.2f*T+HX*.4f,1.2f+HY*.4f,-.75f+.1f*T),V(0,1.3f,3),.0f,1.35f);}
   if(VAR==3){float u=eo((T-1.3f)/.28f);EL.pos.x=.40f+.24f*u;EL.wa=u>0&&u<1?.35f:0;EL.wp=1.2f;EL.bow=.01f-.04f*u;PR.pos.x=-.40f+.12f*eo((T-1.15f)/.2f);PR.bow=.03f;cam(V(.0f+.08f*T+HX*.4f,1.4f+HY*.4f,-.35f+.05f*T),V(.1f,1.42f,3),.02f,1.25f*(1+.1f*ss(1.3f,1.42f,T)));}
   if(VAR==4){pers(&PR,V(-.27f,0,1.3f),2.55f,1.04f);bras(&PR,0,V(-.33f,1.18f,.02f),V(-.17f,.98f,.14f));bras(&PR,1,V(.33f,1.18f,.02f),V(.17f,.98f,.14f));pers(&EL,V(.62f,0,2.45f),2.3f,.95f);EL.bow=.1f;cam(V(.3f+HX*.3f,.3f+HY*.3f,-.75f+.2f*T),V(.05f,1.42f,2),.05f,1.12f*(1+.12f*ss(.8f,.92f,T)));}
   LI(V(0,2.0f,5.4f),V(0,.9f,0),.3f,-.2f,34,5,1);LI(V(-3,3,-2),V(0,1,2),-2,-3,3.4f,0,0);amb=.07f;fogD=.05f;TM=11;}}
 if(SC==68){TOFF=TOFF;HEADY=.25f*sinf(T*.9f);if(VAR==1){PITCH=.0f;float a=fmodf(T,.42f)/.42f;PITCH=-.0f+.22f*sinf(a*3.1416f)*(T<.84f);HEADY=0;}float sh=.012f*sinf(T*21)+.006f*sinf(T*37);cam(V(.1f+HX*.3f,1.13f+sh,VAR==1?.5f:.02f+.06f*T),V(.04f,1.0f+sh*.5f,2.1f),.02f*sinf(T*3),VAR==1?1.45f:1.2f);LI(V(0,1.3f,2.75f),V(0,.8f,.5f),-2,-3,3.0f,.8f,1);{float g=.6f+.4f*sinf(T*6);LI(V(-2.2f,1.5f,1.6f),V(0,.9f,1.8f),-2,-3,3.5f*g,.4f,0);LI(V(.75f,1.2f,1.7f),V(0,.7f,1.2f),-2,-3,.6f,.2f,0);}amb=.22f;fogD=.05f;TM=16;NEARZ=VAR==1?0:.75f;}
 if(SC==69){fogD=.02f;TM=60;DAY=.75f;amb=.2f;SUND=nrm(V(-.8f,.32f,.7f));
  if(VAR==0){float t=T;pers(&EL,V(0,0,0),3.1416f,1);v3 A=V(-1.3f,3.62f+.75f,-.42f),B=V(-1.3f,2.72f+.62f,-1.0f),C=V(-1.35f,1.0f,-2.9f);float bw=.0f;
   if(t<.75f){JC=add(A,V(0,-.35f*(1-ss(.2f,.7f,t)),.2f*(1-ss(.2f,.7f,t))));JA=.25f*ss(.4f,.75f,t);}else if(t<1.12f){float u=(t-.75f)/.37f;JC=mix3(A,B,u);JC.y+=.6f*u*(1-u)*2;JA=.25f+1.2f*u;}else if(t<1.42f){float u=(t-1.12f)/.3f;JC=mix3(B,V(B.x,B.y-.15f,-1.75f),u);JA=1.45f+3.2f*u;}else{float u=cl((t-1.42f)/.45f,0,1);v3 b=V(B.x,B.y-.15f,-1.75f);JC=V(mix(b.x,C.x,u),b.y+(C.y-b.y)*u*u+.5f*u*(1-u),mix(b.z,C.z,u));JA=4.65f+1.63f*u;if(t>1.87f){JA=0;JC.z=C.z-2.2f*(t-1.87f);EL.wa=.5f;EL.wp=t*15;}}
   bras(&EL,0,V(-.36f,1.45f,.1f),V(-.52f,1.68f,.2f));bras(&EL,1,V(.36f,1.4f,.1f),V(.55f,1.5f,.25f));if(t>1.87f){bras(&EL,0,V(-.26f,1.15f,.16f*sinf(t*15)),V(-.2f,1.12f,.3f));bras(&EL,1,V(.26f,1.15f,-.16f*sinf(t*15)),V(.2f,1.12f,.2f));}(void)bw;
   float ty=mix(3.7f,1.7f,ss(.9f,1.9f,t));cam(V(-7.6f+.4f*T+HX,1.5f+HY,-3.1f),V(-1.2f,ty,-1.5f-1.9f*ss(1.5f,2.5f,T)),.03f,1.4f*(1+.1f*ss(1.9f,2.0f,T)));SUND=nrm(V(1,.3f,-.1f));DAY=.9f;LI(V(-1.3f,4.0f,-.9f),V(-1.3f,4,-2),-2,-3,1.5f,0,0);}
  if(VAR==1){pers(&PR,V(-1.05f,0,-5.2f),-1.35f,1.02f);pers(&EL,V(1.05f,0,-5.2f),1.35f,.98f);EL.bow=.03f;bras(&EL,0,V(-.33f,1.2f,.08f),V(-.42f,1.02f,.25f));bras(&EL,1,V(.33f,1.2f,.08f),V(.42f,1.02f,.25f));float z=.14f*ss(.3f,.42f,T);cam(V(.25f-.12f*T+HX*.3f,1.0f+HY*.3f,-10.6f+.3f*T),V(0,1.55f,-3),.02f,1.42f*(1+z));SUND=nrm(V(.3f,.5f,1));DAY=.9f;LI(V(-.2f,2.6f,-2.9f),V(0,2.4f,0),-2,-3,13,.5f,0);LI(V(0,1.6f,-2.2f),V(0,1.2f,-6),-2,-3,8,1.0f,0);}
  if(VAR==2){DAY=.1f;amb=.14f;cam(V(.5f+HX*.6f,2.3f+HY*.6f,-10.9f+.5f*eo(T/.4f)),V(0,2.6f,0),.02f,1.25f);for(int s=-1;s<2;s+=2)LI(V(s*.62f,.72f,-6.3f),V(s*.35f,2.7f,0),.88f,.5f,34,1.4f,1);fogD=.05f;}
  if(VAR==3){DAY=.55f;amb=.16f;pers(&CO,V(-.12f,0,-6.2f),3.1416f+.12f,1.1f);bras(&CO,0,V(-.42f,1.2f,-.02f),V(-.27f,1.0f,.17f));bras(&CO,1,V(.42f,1.2f,-.02f),V(.27f,1.0f,.17f));pers(&CO2,V(-1.75f,0,-3.0f),2.6f,1);CO2.wa=.25f;CO2.wp=T*6;CO2.pos.x+=.4f*T;cam(V(.45f-.15f*T+HX*.4f,.75f+HY*.4f,-9.3f+.35f*T),V(-.05f,1.35f,-5),.03f,1.45f*(1+.12f*ss(1.0f,1.12f,T)));LI(V(.9f,1.7f,-3.2f),V(0,1.2f,-6),-2,-3,9*gyro(0)+2,1.2f,0);SUND=nrm(V(-.4f,.3f,1));LI(V(.4f,1.9f,-9.6f),V(-.12f,1.24f,-6.0f),.995f,.985f,14,0,0);}
  if(VAR!=2){v3 ta=V(0,1,-2);LI(add(ta,mul(SUND,40)),ta,-2,-3,1600*(VAR==3?.5f:1.1f),0,1);}}
 if(SC==70){pers(&PR,V(-.45f,0,1.2f),0,1);PR.pos=V(0,1e3f,0);cam(V(-.12f+.08f*T+HX*.15f,1.22f+HY*.15f,.35f+.1f*T),V(.07f,1.14f,1.9f),.05f,1.15f);LI(V(-1.7f,2.3f,.2f),V(.15f,1.1f,1.9f),.93f,.8f,11,1.3f,1);LI(V(1,1,0),V(0,1,2),-2,-3,.35f,0,0);amb=.07f;fogD=.05f;TM=6;}
 if(SC==71){DAY=.8f;amb=.2f;fogD=.01f;TM=130;SUND=nrm(V(.12f,.5f,1));float u=eo((T-.35f)/.55f);B1=mix(-.42f,.18f,u);B2=.25f-.5f*u;BQ[1]=.35f*ss(.85f,1.2f,T);BQ[0]=.5f*(1-ss(.5f,.95f,T));pers(&PR,V(-1.35f,0,2.3f),-1.9f,1);pers(&EL,V(1.3f,0,2.3f),1.9f,1);cam(V(.05f+HX*.2f,1.17f+HY*.2f,-.18f+.1f*T),V(.0f,.96f,1.3f),.03f*sinf(T),1.05f*(1+.12f*ss(.9f,1.02f,T)));{v3 ta=V(0,1,1);LI(add(ta,mul(SUND,40)),ta,-2,-3,1600*1.7f,0,1);}}
 if(SC==72){B1=.12f+.9f*T*T/1.0f;cam(V(.42f-.25f*T+HX*.2f,1.12f+.12f*T+HY*.2f,.05f-.1f*T),V(0,.98f+.08f*T,1.3f),.04f,1.3f);LI(V(0,2.15f,1.3f),V(0,0,1.3f),.55f,.1f,5,1.0f,1);LI(V(.9f,1.5f,2.6f),V(0,.8f,1.2f),-2,-3,1.3f,0,0);amb=.06f;fogD=.05f;TM=6;}
 if(SC==73){pers(&PR,V(-.5f,0,1.75f),.35f,1);B1=1.75f+1.3f*ss(.05f,.85f,T);B2=mix(.1f,.42f,ss(.05f,.85f,T));BQ[0]=ss(.35f,.6f,T);BQ[1]=ss(.8f,1.0f,T);cam(V(.1f+HX*.2f,1.0f+HY*.2f,-1.35f-.1f*T),V(.05f,1.6f,3),.02f,1.2f*(1+.1f*ss(.85f,.97f,T)));LI(V(1.0f,.35f,-.4f),V(.2f,1.8f,3),.6f,.1f,26,1.0f,0);amb=.05f;fogD=.05f;TM=7;}
 if(SC==74){DAY=.7f;amb=.13f;fogD=.02f;TM=140;SUND=nrm(V(.1f,.18f,1));adult(V(-.42f,-.55f,4.8f-.18f*T),3.1416f-.1f,1.14f,.0f,0);ADK[0]=4;adult(V(.52f,-.55f,5.3f-.18f*T),3.1416f+.12f,1.0f,.0f,0);ADK[1]=3;AD[0].wa=AD[1].wa=.22f;AD[0].wp=T*5;AD[1].wp=T*5+2;cam(V(.15f-.08f*T+HX*.3f,1.15f+HY*.3f,-.75f+.22f*T),V(.02f,1.0f,3),.02f,1.25f*(1+.12f*ss(1.2f,1.32f,T)));{v3 ta=V(0,0,4);LI(add(ta,mul(SUND,40)),ta,-2,-3,1600*1.5f,0,1);}LI(V(0,1.7f,2.5f),V(0,.3f,0),.2f,-.3f,3.5f,.8f,1);}
 if(SC==75){cam(V(.2f-.14f*T+HX*(.1f+hit(T,.25f,7)),1.44f+HY*(.1f+hit(T,.25f,7)),-1.75f+.25f*T),V(0,1.44f,0),.03f,1.35f*(1+.13f*ss(.22f,.32f,T)));LI(V(-1.2f,2.6f,-1.5f),V(0,1.4f,0),.92f,.75f,8,.8f,1);amb=.07f;fogD=.05f;TM=5;}
}
static void fumee(float*im,float*dp,v3 p,float rad,float I,float g){float x,y,z;if(!proj(p,&x,&y,&z))return;float R=rad*fo*H*.5f/z;if(R<1)R=1;int a=x-R*2,b=x+R*2+1,c=y-R*2,d=y+R*2+1;for(int j=c<0?0:c;j<=d&&j<H;j++)for(int i=a<0?0:a;i<=b&&i<W;i++){if(dp[j*W+i]<z-.4f)continue;float q=((i-x)*(i-x)+(j-y)*(j-y))/(R*R);float k=I*expf(-q*1.5f);im[j*W+i]=im[j*W+i]*(1-k)+g*k;if(RMK)RMK[j*W+i]=mx(RMK[j*W+i],mn(1,RMK[j*W+i]*(1-k)+k*1.15f));}}
static void poussiere(float*im,float*dp,v3 p,float rad,float I,float g){float x,y,z;if(!proj(p,&x,&y,&z))return;float R=rad*fo*H*.5f/z;if(R<1)R=1;int a=x-R*2,b=x+R*2+1,c=y-R*2,d=y+R*2+1;for(int j=c<0?0:c;j<=d&&j<H;j++)for(int i=a<0?0:a;i<=b&&i<W;i++){if(dp[j*W+i]<z-.2f)continue;float q=((i-x)*(i-x)+(j-y)*(j-y))/(R*R);float k=I*expf(-q*1.5f);im[j*W+i]=im[j*W+i]*(1-k)+g*k;}}
static void fx_b(float*im,float*dp){if(getenv("FOG0"))return;
 if(SC==60){for(int i=0;i<(VAR==4||VAR==8?10:26);i++){float a=fmodf(T*(1.6f+hash(i+2))+hash(i)*3,3)/3;float x=-7+14*a;poussiere(im,dp,V(x,.15f+.5f*hash(i+4)+.3f*a,VAR==4?0:-1+9*hash(i+7)),.35f+.5f*hash(i+8),.10f,.75f*DAY);}
  if(VAR==2||VAR==9||VAR==11)for(int i=0;i<130;i++){float a=fmodf(T*.5f+hash(i+90),1),h=hash(i+3);v3 c=V(-9+18*hash(i+11)+sinf(T*2+i),.3f+(1.0f+4.2f*h)*a*(1-.25f*fabsf(-9+18*hash(i+11))/9)+h,BQ[0]+4+4*hash(i+50));poussiere(im,dp,c,1.6f+1.7f*a,.8f*(1-a*.7f),(.13f+.2f*h)+.12f*a);}
  if(VAR==2||VAR==9||VAR==11)for(int i=0;i<3;i++){v3 c=V((i-1)*2.7f+.3f*sinf(i*5),1.65f,BQ[0]+(i==1?0:2.5f+i));for(int s=0;s<2;s++){v3 q=add(c,V(s?.3f:-.3f,0,0));float g=gyro(s+i);splat(im,dp,q,.8f,1.7f*g,0);splat(im,dp,q,.28f,3.5f*g,0);flare(im,dp,q,.6f*g,.22f,.005f);splat(im,dp,add(c,V(s?.62f:-.62f,-.9f,-2.3f)),.25f,2.2f,1);}}
  if(VAR==7)for(int i=0;i<34;i++){float a=fmodf(T*.55f+i/34.f,1);float k=a*7.5f;v3 o=rotY(V(-.45f,0,-.4f),-RVA);v3 c=add(RVP,V(o.x+.35f*k*(1+.1f*sinf(i*3))+.25f*sinf(i*2.1f+T*2)*a*3,3.2f+k*.95f,o.z+.4f*sinf(i*1.7f)*a*2));fumee(im,dp,c,.32f+1.25f*a,.75f*(1-a*.75f),.78f);}
  if(VAR==3||VAR==5||VAR==6){v3 b=RVP;for(int i=0;i<22;i++){float a=fmodf(T*2.2f+hash(i),1);float zz=VAR==3?0:-3.6f-4*a,xx=VAR==3?-3.8f-3*a:(hash(i+3)-.5f)*2.2f;poussiere(im,dp,add(b,V(xx,.2f+1.1f*a*hash(i+5),zz)),.35f+.8f*a,.5f*(1-a),.8f*DAY);}}
  if(VAR==3){float*l=malloc(W*4);int f=(int)(T*30);for(int y=0;y<H;y++){float v=(float)y/H;float b=ss(.035f,.0f,fabsf(fmodf(v+T*1.7f,1)-.5f)),b2=ss(.02f,.0f,fabsf(fmodf(v+T*1.1f+.4f,1)-.5f));int s=(int)((b*(.10f+.05f*hash(y/3+f*97))+b2*.06f)*W+W*.004f*sinf(y*.21f+f));memcpy(l,im+y*W,W*4);for(int x=0;x<W;x++){int q=x+s;q=q<0?0:q>=W?W-1:q;im[y*W+x]=l[q]*(.93f+.07f*((y*640/H)&1))+(b+.6f*b2)*(.18f+.5f*(hash(x/5+y/2*991+f*13)>.8f));}}free(l);}}
 if(SC==62&&VAR==1)for(int i=0;i<3;i++){float a=(T-.25f-.45f*i)/.95f;if(a<0||a>1)continue;v3 A=V(.95f-.55f*i,1.25f,5.2f),B=V(-.25f+.3f*i,1.6f,8.9f);v3 c=mix3(A,B,a);c.y+=.9f*a*(1-a);v3 dn=nrm(sub(B,A));float r=sinf(T*9+i)*.3f;quad(im,dp,add(c,V(.035f,.01f,0)),mul(dn,.13f),V(.05f*cosf(r),.02f+.03f*sinf(r),0),.85f);quad(im,dp,add(c,V(-.035f,.01f,0)),mul(dn,.13f),V(-.05f*cosf(r),.02f-.03f*sinf(r),0),.6f);}
 if(SC==66&&VAR==0&&T>.52f)for(int i=0;i<90;i++){float a=T-.52f,s=2+5*hash(i+3);v3 p=V((hash(i)-.5f)*1.1f+(hash(i+7)-.5f)*2.4f*a,.2f+2*hash(i+9)+(hash(i+5)-.2f)*2*a-3*a*a,2.9f-s*a);float r=T*14+i;float z=.015f+.05f*hash(i+31)*hash(i+32);quad(im,dp,p,V(cosf(r)*z*2,sinf(r)*z*2,0),V(-sinf(r)*z*.5f,cosf(r)*z*.5f,z*.3f),.03f+.5f*(i%5==0));}
 if(SC==69&&VAR==2)for(int s=-1;s<2;s+=2)splat(im,dp,V(s*.62f,.72f,-6.25f),.16f,1.6f,1);
 if(SC==66&&VAR==1)splat(im,dp,V(1.05f,1.75f,2.8f),.3f,.35f,1);
 if(SC>=61)dust(im,dp,SC==63||SC==61?V(0,.1f,.1f):V(0,1.4f,SC==69?-5:1.6f),SC==63||SC==61?.2f:1.6f,120,.2f);}
