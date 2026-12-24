// DECORS 40 a 53 (episode 04, special Noel). Une seule maison : salon au sapin, entree, grenier, escalier, porte, facade. Rouge (RMK) = boules et rubans.
// SC 40 salon geant : sapin illumine, grandes fenetres sur la neige, cheminee, cadeaux   VAR 0 l'enfant de dos  1 il se retourne  2 il court bras leves
// SC 41 salon tele (map_salon) : bol de glace geant   VAR 0 de dos  1 gros plan ecran et bol
// SC 42 entree (map_couloir) : VAR 0 bondee, plan serre  1 bondee, panoramique  2 vide, une moufle
// SC 43 grenier : VAR 0 assis dans le lit  1 saute sur le lit, plumes  2 cache sous le lit
// SC 44 cadre de famille : les silhouettes s'effacent    SC 45 avion devant la lune    SC 46 cabine : VAR 0 calme  1 la mere se redresse  2 la moufle sur la tablette
// SC 47 rue enneigee : VAR 0 large  1 la camionnette  2 les deux cambrioleurs  3 les fenetres s'eteignent  4 la plus belle maison  5 les deux de dos devant la maison
// SC 48 horloge : VAR 0 la minute avance  1 elle sonne   SC 49 escalier : VAR 0 debout, ombre immense  1 luge dans l'escalier
// SC 50 pieges : VAR 0 pot de peinture  1 fer a repasser  2 boules   SC 51 plan au crayon qui devient 3D   SC 52 la maison en coupe   SC 53 porte : VAR 0 ombres  1 poignee
typedef struct{v3 pos;float cy,sy,k;v3 hip,chest,head,kn[2],an[2],e[2],w[2];int bon;}Pup;
static Pup K1,K2,K3;static Fig AD[8];static int ADN,ADK[8];static float NLUM[6],NP1,NP2,NOFF;
static v3 pupL(const Pup*G,v3 p){p=mul(sub(p,G->pos),1/G->k);return V(p.x*G->cy+p.z*G->sy,p.y,-p.x*G->sy+p.z*G->cy);}
static float pup(v3 p,const Pup*G){if(G->pos.y>100)return 1e9f;v3 l=pupL(G,p);float b=len(sub(l,G->hip))-1.0f;if(b>.3f)return b*G->k;
 v3 u=nrm(sub(G->chest,G->hip));float d=cap(l,add(G->hip,mul(u,-.03f)),G->chest,.135f,.115f);
 v3 sL=add(G->chest,V(-.115f,.03f,0)),sR=add(G->chest,V(.115f,.03f,0));d=smin(d,cap(l,sL,sR,.06f,.06f),.05f);
 d+=.004f*sinf(l.y*55+l.x*18)*(d<.03f);
 for(int s=0;s<2;s++){float g=s?1:-1;v3 h=add(G->hip,V(g*.07f,-.02f,0));
  d=smin(d,cap(l,h,G->kn[s],.085f,.072f),.04f);d=smin(d,cap(l,G->kn[s],G->an[s],.07f,.066f),.02f);v3 f=nrm(sub(G->an[s],G->kn[s]));(void)f;
  d=mn(d,ell(l,add(G->an[s],V(g*.01f,-.02f,.05f)),V(.05f,.04f,.095f)));
  d=smin(d,cap(l,s?sR:sL,G->e[s],.058f,.052f),.03f);d=smin(d,cap(l,G->e[s],G->w[s],.052f,.05f),.015f);
  v3 hd=nrm(sub(G->w[s],G->e[s]));d=smin(d,ell(l,add(G->w[s],mul(hd,.055f)),V(.036f,.042f,.036f)),.015f);
  for(int i=0;i<3;i++)d=smin(d,cap(l,add(G->w[s],mul(hd,.06f)),add(add(G->w[s],mul(hd,.12f)),V((i-1)*.025f,0,(i-1)*.008f)),.011f,.009f),.008f);}
 d=smin(d,cap(l,G->chest,G->head,.045f,.045f),.03f);
 v3 q=sub(l,G->head);float h=ell(q,V(0,0,0),V(.098f,.122f,.112f));h=smin(h,ell(q,V(0,-.06f,.03f),V(.075f,.07f,.08f)),.03f);
 h=smin(h,ell(V(fabsf(q.x),q.y,q.z),V(.102f,-.01f,0),V(.014f,.032f,.022f)),.008f);
 if(G->bon==1){float bo=mx(ell(q,V(0,.03f,-.01f),V(.124f,.125f,.13f)),-(q.y-.015f));bo=mn(bo,mx(ell(q,V(0,.03f,-.01f),V(.134f,.13f,.14f)),fabsf(q.y-.03f)-.022f));bo=mn(bo,len(sub(q,V(0,.175f,-.02f)))-.04f);h=mn(h,bo);return smin(d,h,.02f)*G->k;}
 if(G->bon==2){float c=ell(q,V(0,.025f,-.02f),V(.115f,.115f,.122f));c=mn(c,smin(len(sub(V(fabsf(q.x),q.y,q.z),V(.135f,-.01f,-.02f)))-.04f,cap(V(fabsf(q.x),q.y,q.z),V(.145f,-.03f,-.02f),V(.16f,-.14f,-.01f),.034f,.012f),.02f));h=mn(h,c);return smin(d,h,.02f)*G->k;}
 float hr=ell(q,V(0,.045f,-.015f),V(.118f,.108f,.122f))+.008f*sinf(q.x*85)*sinf(q.z*70+q.y*50);
 for(int i=0;i<15;i++){float a=i*2.4f+.5f*hash(i+3),r=.25f+1.25f*hash(i+7);v3 n=nrm(V(cosf(a)*r,.72f,sinf(a)*r-.1f)),t=nrm(crs(n,V(.25f,1,.4f)));float s=hash(i+60)>.5f?1:-1,l=.012f+.03f*hash(i+31)*hash(i+12);
  v3 b0=add(V(0,.035f,-.012f),mul(n,.092f));hr=smin(hr,cap(q,b0,add(add(b0,mul(n,l)),mul(t,s*(.03f+.03f*hash(i+90)))),.03f,.009f),.022f);}
 return smin(d,smin(h,hr,.01f),.02f)*G->k;}
static void kid(Pup*G,v3 pos,float yaw){memset(G,0,sizeof*G);G->pos=pos;G->cy=cosf(yaw);G->sy=sinf(yaw);G->k=1;G->hip=V(0,.58f,0);G->chest=V(0,.85f,0);G->head=V(0,1.1f,.01f);
 for(int s=0;s<2;s++){float g=s?1:-1;G->kn[s]=V(g*.085f,.32f,.02f);G->an[s]=V(g*.095f,.07f,0);G->e[s]=V(g*.2f,.69f,-.01f);G->w[s]=V(g*.22f,.51f,.05f);}}
static void krun(Pup*G,float ph,float a){for(int s=0;s<2;s++){float g=s?1:-1,q=ph+(s?0:3.1416f),t=a*sinf(q),b=t-a*1.2f*mx(0,sinf(q+1.3f));G->kn[s]=add(V(g*.08f,.56f,0),V(0,-.25f*cosf(t),.25f*sinf(t)));G->an[s]=add(G->kn[s],V(0,-.25f*cosf(b),.25f*sinf(b)));
  G->e[s]=V(g*.2f,.7f,-.12f*sinf(q));G->w[s]=V(g*.17f,.66f+.08f*sinf(q),.12f-.2f*sinf(q)*.5f);}G->pos.y+=.04f*fabsf(sinf(ph));G->chest.z=.05f;G->head.z=.08f;}
static void ksit(Pup*G){G->hip=V(0,.13f,0);G->chest=V(0,.41f,.03f);G->head=V(0,.67f,.07f);for(int s=0;s<2;s++){float g=s?1:-1;G->kn[s]=V(g*.22f,.16f,.24f);G->an[s]=V(-g*.05f,.08f,.3f);G->e[s]=V(g*.2f,.27f,.1f);G->w[s]=V(g*.1f,.24f,.27f);}}
static void adult(v3 pos,float yaw,float k,float wa,float ph){if(ADN>7)return;Fig*G=&AD[ADN++];memset(G,0,sizeof*G);G->pos=pos;G->cy=cosf(yaw);G->sy=sinf(yaw);G->k=k;G->wa=wa;G->wp=ph;
 G->e[0]=V(-.24f,1.12f,-.04f+.1f*sinf(ph));G->w[0]=V(-.27f,.86f,.08f+.16f*sinf(ph));G->e[1]=V(.24f,1.12f,-.04f-.1f*sinf(ph));G->w[1]=V(.27f,.86f,.08f-.16f*sinf(ph));}
// famille : manteau evase, echarpe, bonnet a pompon (1), cheveux longs (2), chapeau (3), cheveux courts (4)
static float habit(v3 p,int i){const Fig*G=&AD[i];float d=fig(p,G);if(d>.45f)return d-.2f;v3 l=figL(G,p);int k=ADK[i];float bas=k==2?.5f:k==3?.55f:.68f;
 {float y=cl((1.42f-l.y)/(1.42f-bas),0,1);float r=mix(.175f,k==2?.29f:.25f,y);float e=mx((sqrtf(l.x*l.x+l.z*l.z*1.7f)-r)*.75f,mx(l.y-1.44f,bas-l.y));e+=.006f*sinf(atan2f(l.z,l.x)*9)*y;d=smin(d,e,.03f);}
 {v3 m=V(fabsf(l.x),l.y,l.z);d=smin(d,cap(m,V(.18f,1.42f,0),V(.245f,1.14f,0),.075f,.07f),.04f);}
 d=smin(d,ell(l,V(0,1.53f,.01f),V(.115f,.06f,.115f)),.02f);d=smin(d,cap(l,V(.06f,1.5f,.1f),V(.09f,1.18f,.16f),.035f,.045f),.02f);
 if(k==1){d=mn(d,mx(ell(l,V(0,1.74f,0),V(.108f,.125f,.12f)),1.725f-l.y));d=mn(d,mx(ell(l,V(0,1.74f,0),V(.12f,.13f,.132f)),fabsf(l.y-1.74f)-.022f));d=mn(d,len(sub(l,V(0,1.89f,0)))-.042f);}
 if(k==2){float h=ell(l,V(0,1.735f,-.01f),V(.105f,.105f,.118f));h=smin(h,cap(l,V(0,1.68f,-.05f),V(0,1.34f,-.09f),.098f,.125f)+.006f*sinf(l.x*80),.05f);d=smin(d,h,.012f);}
 if(k==3){d=mn(d,mx(len(V(l.x,0,l.z*.9f))-.185f,fabsf(l.y-1.755f)-.011f));d=mn(d,mx(len(V(l.x,0,l.z*.9f))-.1f+.1f*(l.y-1.76f),mx(1.75f-l.y,l.y-1.88f)));}
 if(k==4)d=smin(d,ell(l,V(0,1.75f,-.02f),V(.1f,.09f,.112f))+.006f*sinf(l.x*70)*sinf(l.z*60),.01f);
 return d*(G->k>0?1:1);}
static float famille(v3 p){float d=1e9f;for(int i=0;i<ADN;i++)d=mn(d,habit(p,i));return d;}
static float adults(v3 p,int style){float d=1e9f;for(int i=0;i<ADN;i++)d=mn(d,figX(p,&AD[i],style<0?i%4:style));return d;}
// ---------- sapin : etages de branches, boules rouges et ampoules posees en spirale
#define TRN 11
static float sapin(v3 p,v3 c,float H_,float R,int*mm){v3 q=sub(p,c);float r=sqrtf(q.x*q.x+q.z*q.z);if(r>R+.6f||q.y>H_+.6f)return mx(r-R-.35f,q.y-H_-.35f);float d=1e9f,a=atan2f(q.z,q.x);
 U(cap(q,V(0,0,0),V(0,H_*.9f,0),.09f,.03f),11);
 float y=q.y-.45f,hh=H_-.45f;float st=hh/9;float f=y/st-floorf(y/st);float k=cl(y/hh,0,1);
 float env=R*(1-k)*(.8f+.32f*(1-f))+.03f;float br=.05f*sinf(a*23+floorf(y/st)*2)+.03f*sinf(a*61+y*30)+.02f*sinf(y*70);
 U(mx((r-env-br*(1.1f-k))*.42f,mx(-y,y-hh)*.8f),30);
 for(int o=0;o<2;o++){int i=(int)cl(floorf(y/hh*TRN)+o,0,TRN-1);float yy=(i+.45f)/TRN*hh,rr=R*(1-yy/hh)*.98f+.06f;float n=mx(3,floorf(rr*7));float s=6.2832f/n,ph=i*1.3f;float ia=roundf((a-ph)/s)*s+ph;
  float sr=.075f*(1.1f-.35f*yy/hh);U(ell(q,V(rr*cosf(ia),yy+.45f-.05f,rr*sinf(ia)),V(sr,sr,sr)),31);
  float ia2=(roundf((a-ph)/s-.5f)+.5f)*s+ph;float y2=yy+.45f+.5f*hh/TRN*sinf(ia2*3+i);U(len(sub(q,V(rr*1.0f*cosf(ia2),y2,rr*1.0f*sinf(ia2))))-.032f,32);}
 {v3 t=sub(q,V(0,H_+.1f,0));float an=atan2f(t.y,t.x);U(mx(len(V(t.x,t.y,0))-.13f-.07f*cosf(an*5-1.5708f),fabsf(t.z)-.03f)*.7f,32);}
 return d;}
static float gift(v3 p,v3 c,v3 b,int*mm){float d=1e9f;v3 q=sub(p,c);U(box(q,V(0,b.y,0),b,.01f),35);U(box(q,V(0,b.y,0),V(.035f,b.y+.006f,b.z+.006f),.0f),31);U(box(q,V(0,b.y,0),V(b.x+.006f,b.y+.006f,.035f),.0f),31);
 v3 m=V(fabsf(q.x),q.y-2*b.y-.05f,q.z);U(mx(ell(m,V(.07f,.02f,0),V(.075f,.05f,.035f)),-ell(m,V(.075f,.02f,0),V(.045f,.028f,.05f))),31);return d;}
static float guirl(v3 p,v3 a,v3 b,float sag,int n,int*mm){float d=1e9f;v3 ab=sub(b,a);float u=cl(dot(sub(p,a),ab)/dot(ab,ab),0,1);v3 c=add(a,mul(ab,u));c.y-=sag*4*u*(1-u);float r=len(sub(p,c));U((r-.045f-.02f*sinf(u*n*19))*.7f,30);
 float i=cl(roundf(u*n-.5f),0,n-1);float ui=(i+.5f)/n;v3 e=add(a,mul(ab,ui));e.y-=sag*4*ui*(1-ui);int red=((int)i)%3==1;U(len(sub(p,sub(e,V(0,red?.09f:.03f,0))))-(red?.055f:.03f),red?31:32);return d;}
// ---------- SC 40
static float map_grand(v3 p,int*mm){float d=1e9f;U(p.y,1);U(-box(p,V(0,2.6f,3),V(4.4f,2.6f,6.2f),0),2);U(mx(fabsf(rep(p.z,1.7f))-.1f,4.95f-p.y),11);
 {float x=rep(p.x,2.7f);if(fabsf(p.x)>4.05f)x=1;float w=box(V(x,p.y,p.z),V(0,2.55f,9.15f),V(1.08f,2.1f,.12f),0);U(w,34);
  float fr=mx(box(V(x,p.y,p.z),V(0,2.55f,9.0f),V(1.18f,2.2f,.07f),.01f),-box(V(x,p.y,p.z),V(0,2.55f,9.0f),V(1.06f,2.08f,.3f),0));U(fr,13);
  U(mx(mn(fabsf(rep(x+.27f,.54f))-.02f,fabsf(rep(p.y,.7f))-.02f),box(V(x,p.y,p.z),V(0,2.55f,9.0f),V(1.08f,2.1f,.025f),0)),13);
  U(box(V(fabsf(rep(p.x-1.35f,2.7f)),p.y,p.z),V(0,2.5f,8.88f),V(.17f+.03f*sinf(p.x*60),2.5f,.05f),.02f)*.7f,12);}
 UM(sapin(p,V(.0f,0,6.3f),4.5f,1.75f,&m_));
 UM(guirl(p,V(-4.3f,4.9f,8.6f),V(0,5.0f,8.6f),.45f,22,&m_));UM(guirl(p,V(0,5.0f,8.6f),V(4.3f,4.9f,8.6f),.45f,22,&m_));
 if(p.y<1.2f&&p.z>3.4f){UM(gift(p,V(-1.15f,0,4.8f),V(.26f,.2f,.22f),&m_));UM(gift(p,V(-.62f,0,4.45f),V(.18f,.13f,.18f),&m_));UM(gift(p,V(1.0f,0,4.6f),V(.3f,.16f,.22f),&m_));UM(gift(p,V(1.55f,0,5.0f),V(.2f,.32f,.2f),&m_));UM(gift(p,V(-1.75f,0,5.2f),V(.22f,.33f,.2f),&m_));UM(gift(p,V(.95f,.32f,4.65f),V(.16f,.1f,.15f),&m_));}
 // cheminee a droite, fauteuil a gauche, tapis, table basse, cadres
 U(mx(box(p,V(4.25f,1.0f,4.2f),V(.35f,1.0f,.95f),.02f),-box(p,V(3.9f,.5f,4.2f),V(.4f,.5f,.55f),0)),2);U(box(p,V(4.1f,2.05f,4.2f),V(.45f,.06f,1.1f),.01f),11);U(box(p,V(4.2f,.35f,4.2f),V(.05f,.3f,.45f),.0f),14);
 UM(guirl(p,V(3.62f,2.15f,3.2f),V(3.62f,2.15f,5.2f),.18f,10,&m_));
 U(armchair(V(p.x,p.y,p.z),V(-2.9f,0,3.6f),-1),12);U(box(p,V(-4.3f,1.1f,4.9f),V(.25f,1.1f,.8f),.01f),11);
 U(box(p,V(0,.012f,3.2f),V(1.9f,.012f,1.5f),.01f),12);for(int i=0;i<3;i++)U(box(p,V(4.38f,2.9f+.1f*(i&1),2.0f+i*.5f),V(.03f,.24f,.18f),.0f),11);
 if(VAR!=1){UM(guirl(p,V(-1.6f,2.3f,.1f),V(1.6f,2.3f,.1f),.25f,12,&m_));}
 U(pup(p,&K1),3);return d;}
// ---------- SC 41
static float map_glace(v3 p,int*mm){float d=map_salon(p,mm);if(mm&&*mm==2&&p.y<.02f)*mm=1;U(pup(p,&K1),3);v3 c=V(.27f,.455f,3.86f);v3 q=sub(p,c);
 {float r=len(V(q.x,0,q.z));U(mx(mx(ell(q,V(0,.27f,0),V(.235f,.19f,.235f)),q.y-.27f),-ell(q,V(0,.275f,0),V(.222f,.177f,.222f))),36);U(smin(cap(q,V(0,.02f,0),V(0,.09f,0),.026f,.032f),mx(r-.11f,fabsf(q.y-.008f)-.008f),.03f),36);}
 for(int i=0;i<3;i++){v3 b=i==2?V(.0f,.41f,.02f):V(i?.105f:-.105f,.31f,-.03f);v3 u=sub(q,b);float s=len(u)-.112f+.004f*sinf(u.x*90+i)*sinf(u.y*80+u.z*70);s=smin(s,sqrtf((len(V(u.x,0,u.z))-.1f)*(len(V(u.x,0,u.z))-.1f)+(u.y+.045f)*(u.y+.045f))-.024f-.006f*sinf(atan2f(u.z,u.x)*11),.02f);U(s,37+i);}
 U(cap(q,V(.12f,.3f,.08f),V(.27f,.56f,.12f),.007f,.008f),4);U(ell(q,V(.285f,.585f,.125f),V(.02f,.038f,.012f)),4);U(cap(q,V(-.07f,.42f,.05f),V(-.17f,.6f,.08f),.014f,.014f),11);
 {v3 h=figW(&(Fig){K1.pos,K1.cy,K1.sy},add(K1.w[1],V(0,.04f,.03f)));U(cap(p,h,add(h,V(-.06f,.16f,-.02f)),.007f,.007f),4);U(ell(p,add(h,V(-.07f,.19f,-.02f)),V(.03f,.04f,.018f)),4);}
 UM(guirl(p,V(-1.1f,1.85f,5.75f),V(1.1f,1.85f,5.75f),.08f,14,&m_));UM(sapin(p,V(-2.2f,0,5.1f),1.9f,.6f,&m_));return d;}
// ---------- SC 42 : l'entree
static float valise(v3 p,v3 c){v3 q=sub(p,c);float d=box(q,V(0,.27f,0),V(.12f,.25f,.2f),.04f);d=mn(d,mx(fabsf(len(V(0,q.y-.55f,q.z))-.07f)-.012f,fabsf(q.x)-.015f));return d;}
static float moufle(v3 p,v3 c,float s){v3 q=mul(sub(p,c),1/s);float w=SC==42?.55f:0;q=V(q.x,q.y*cosf(w)-q.z*sinf(w)+(w>0?-.045f:0),q.y*sinf(w)+q.z*cosf(w));
 float th=fabsf(q.y-.024f);float pa=cap(V(q.x,0,q.z),V(0,0,.0f),V(0,0,.062f),.046f,.044f);float po=cap(V(q.x,0,q.z),V(.03f,0,-.012f),V(.082f,0,.04f),.021f,.019f);float m=smin(pa,po,.012f);
 float d=smin(m,-1e3f,0)*0+len(V(mx(m+.018f,0),mx(th-.006f,0),0))-.018f;d=mx(d,m-.004f);
 float cu=box(V(q.x,q.y,q.z),V(0,.024f,-.064f),V(.05f+.0025f*cosf(q.x*330),.026f,.026f),.012f);return mn(d,cu)*s*.85f;}
static float map_entree(v3 p,int*mm){float d=map_couloir(p,mm);if(mm&&*mm==2&&p.y<.02f)*mm=1;
 U(box(p,V(-.05f,1.05f,7.22f),V(.55f,1.05f,.05f),0),11);U(box(p,V(-.05f,1.35f,7.18f),V(.4f,.6f,.03f),0),34);U(mx(mn(fabsf(rep(p.x+.05f,.4f))-.018f,fabsf(rep(p.y-1.35f,.4f))-.018f),box(p,V(-.05f,1.35f,7.14f),V(.42f,.62f,.02f),0)),11);
 {v3 q=sub(p,V(-.05f,1.45f,7.08f));float r=sqrtf(q.x*q.x+q.y*q.y);U(sqrtf((r-.2f)*(r-.2f)+q.z*q.z)-.05f-.015f*sinf(atan2f(q.y,q.x)*17),30);U(len(sub(q,V(0,-.21f,-.05f)))-.045f,31);}
 UM(guirl(p,V(-.66f,1.0f,2.0f),V(-.66f,3.0f,4.8f),.08f,18,&m_));UM(guirl(p,V(-1.4f,2.45f,3.0f),V(1.05f,2.45f,3.0f),.22f,10,&m_));
 if(VAR<22){U(famille(p),3);U(pup(p,&K1),3);U(pup(p,&K2),3);U(pup(p,&K3),3);for(int i=0;i<ADN;i++)if(i!=1){v3 w=figW(&AD[i],AD[i].w[1]);U(valise(p,V(w.x,w.y-.66f,w.z)),3);}}
 else U(moufle(p,V(.06f,.0f,3.35f),2.1f),12);
 U(valise(p,V(.86f,0,2.6f)),VAR<22?4:99);return d;}
// ---------- SC 43 : le grenier
static float map_grenier(v3 P,int*mm){v3 p=P;float d=1e9f;U(p.y,1);U(mn(mn(4.6f-p.z,p.z+3.0f),(3.35f-p.y-fabsf(p.x)*.95f)*.72f),2);U(2.9f-fabsf(p.x),2);
 U(mx(fabsf(rep(p.z,1.3f))-.04f,(3.27f-p.y-fabsf(p.x)*.95f)*.72f),11);
 U(box(p,V(0,1.55f,4.62f),V(.72f,.8f,.06f),0),34);U(mx(mn(fabsf(p.x)-.025f,fabsf(rep(p.y-1.55f,.53f))-.02f),box(p,V(0,1.55f,4.53f),V(.72f,.8f,.02f),0)),13);U(mx(box(p,V(0,1.55f,4.55f),V(.82f,.9f,.05f),.01f),-box(p,V(0,1.55f,4.5f),V(.71f,.79f,.3f),0)),13);
 if(VAR==2)p.y-=.24f;{float bz=2.6f;U(box(p,V(0,.46f,bz),V(.78f,.1f,1.1f),.05f)+.012f*sinf(p.x*11+p.z*6)*sinf(p.z*9),13);U(box(p,V(0,.33f,bz),V(.8f,.05f,1.12f),.01f),11);U(box(p,V(0,.62f,bz+1.14f),V(.82f,.42f,.04f),.03f),11);
  U(box(V(fabsf(p.x),p.y,fabsf(p.z-bz)),V(.76f,.05f,1.07f),V(.04f,.29f,.04f),.01f),11);U(ell(p,V(-.1f,.62f,bz+.82f),V(.34f,.1f,.2f)),13);
  U(box(p,V(.1f,.57f,bz-.35f),V(.66f,.035f,.6f),.03f)+.025f*sinf(p.x*7+p.z*5)*sinf(p.z*8-p.x*3),12);}p=P;
 U(box(p,V(-1.55f,.3f,3.9f),V(.3f,.3f,.35f),.01f),11);U(box(p,V(1.5f,.35f,3.6f),V(.35f,.35f,.45f),.02f),11);U(cap(p,V(-1.5f,.6f,3.9f),V(-1.5f,.8f,3.9f),.05f,.03f),4);U(cap(p,V(-1.5f,.8f,3.9f),V(-1.5f,1.0f,3.9f),.16f,.1f),12);
 {v3 q=sub(p,V(1.45f,.7f,3.55f));U(mn(mn(ell(q,V(0,.13f,0),V(.11f,.13f,.1f)),ell(q,V(0,.31f,0),V(.09f,.09f,.085f))),ell(V(fabsf(q.x),q.y,q.z),V(.075f,.39f,0),V(.03f,.03f,.02f))),12);}
 UM(guirl(p,V(-1.4f,1.9f,4.45f),V(1.4f,1.9f,4.45f),-.35f,14,&m_));for(int i=0;i<3;i++)U(box(p,V(-1.75f+.0f*i,.1f+i*.17f,1.2f),V(.3f-.04f*i,.08f,.22f),.01f),35);
 U(pup(p,&K1),3);return d;}
// ---------- SC 44 : le cadre
static float map_cadre(v3 p,int*mm){float d=1e9f;U(-p.z,2);U(mx(box(p,V(0,1.5f,-.03f),V(.62f,.48f,.04f),.012f),-box(p,V(0,1.5f,-.05f),V(.53f,.39f,.05f),0)),11);U(box(p,V(0,1.5f,-.012f),V(.54f,.4f,.008f),0),36);
 UM(guirl(p,V(-1.0f,2.15f,-.08f),V(1.0f,2.15f,-.08f),.14f,13,&m_));U(box(p,V(0,.86f,-.16f),V(1.4f,.03f,.17f),.01f),11);
 U(box(p,V(-.82f,1.55f,-.03f),V(.13f,.18f,.02f),.0f),11);U(box(p,V(.84f,1.45f,-.03f),V(.14f,.2f,.02f),.0f),11);
 for(int i=0;i<2;i++){float x=i?.42f:-.46f;U(cap(p,V(x,.89f,-.17f),V(x,1.0f+.03f*i,-.17f),.022f,.02f),13);U(ell(p,V(x,1.055f+.03f*i,-.17f),V(.01f,.028f,.01f)),32);}
 return d;}
// ---------- SC 45 : avion devant la lune
static float map_avion(v3 p,int*mm){float d=1e9f;U(box(p,V(3.0f,17,150),V(400,400,1),0),36);
 {float h=p.y+7.5f+1.6f*fbm2(p.x*.12f+9+T*.25f,p.z*.12f+3)*2.4f-2.2f*vn(p.x*.05f+4,p.z*.05f+T*.05f);U(h*.55f,33);}
 v3 q=sub(p,V(NP1,NP2,30));q=V(q.x*.985f+q.y*.17f,-q.x*.17f+q.y*.985f,q.z);if(len(q)>11)return mn(d,len(q)-10);
 float s=cap(q,V(-6.2f,0,0),V(5.2f,0,0),.82f,.82f);s=smin(s,cap(q,V(-6,.0f,0),V(-9.2f,.45f,0),.8f,.18f),.3f);s=smin(s,ell(q,V(5.6f,-.05f,0),V(1.7f,.75f,.75f)),.2f);U(s,4);
 {float x=q.x+fabsf(q.z)*.62f;float w=mx(mx(fabsf(x-.9f)-(1.25f-.09f*fabsf(q.z)),fabsf(q.z)-8.6f),fabsf(q.y+.3f-fabsf(q.z)*.09f)-.09f);U(w*.7f,4);
  float t=mx(mx(fabsf(x+7.9f)-.6f+.1f*fabsf(q.z),fabsf(q.z)-3.0f),fabsf(q.y-.5f)-.06f);U(t*.7f,4);
  float fx_=q.x+(q.y-.5f)*.75f;U(mx(mx(fabsf(fx_+7.7f)-.85f+.12f*q.y,mx(-q.y,q.y-3.3f)),fabsf(q.z)-.07f)*.7f,4);
  for(int e=1;e<3;e++){float z=e*2.6f;U(cap(V(q.x,q.y,fabsf(q.z)),V(1.6f-z*.62f,-.75f+z*.09f,z),V(3.0f-z*.62f,-.75f+z*.09f,z),.4f,.44f),4);}}
 {float x=rep(q.x,.42f);U(mx(box(V(x,q.y,q.z),V(0,.16f,-.8f),V(.075f,.11f,.06f),.03f),fabsf(q.x+.3f)-4.9f),32);}
 return d;}
// ---------- SC 46 : cabine
static float map_cabine(v3 p,int*mm){float d=1e9f;U(p.y,1);{float r=len(V(p.x*.92f,p.y-.75f,0));U((1.85f-r)*.9f,2);}U(6.6f-p.z,2);
 {float z=rep(p.z,.85f);float r=len(V(0,(p.y-1.12f)*.72f,z))-.15f;U(mx(r,1.66f-fabsf(p.x)),34);U(mx(mx(fabsf(r-.02f)-.025f,1.6f-fabsf(p.x)),fabsf(p.x)-1.75f),13);}
 U(box(V(fabsf(p.x),p.y,p.z),V(1.25f,1.95f,4),V(.42f,.16f,6),.08f),13);U(box(V(fabsf(p.x),p.y,p.z),V(.78f,1.83f,4),V(.02f,.012f,6),0),14);
 if(VAR==2){U(box(p,V(1.12f,.72f,.55f),V(.24f,.012f,.16f),.01f),13);U(box(p,V(1.12f,.98f,.92f),V(.26f,.42f,.06f),.05f),12);U(moufle(p,V(1.1f,.735f,.54f),1.35f),13);U(cap(p,V(.96f,.735f,.62f),V(.96f,.82f,.62f),.028f,.034f),4);U(box(p,V(1.28f,.738f,.5f),V(.05f,.004f,.07f),0),35);return d;}
 float iz=cl(roundf((p.z-1.2f)/.95f),0,4);
 for(int o=-1;o<2;o++){float j=iz+o;if(j<0||j>4)continue;float z0=1.2f+j*.95f;float ax=fabsf(p.x);float ix=cl(roundf((ax-.62f)/.52f),0,1);float x0=.62f+ix*.52f;v3 q=V(ax-x0,p.y,p.z-z0);
  float s=box(q,V(0,.72f,0),V(.225f,.42f,.07f),.06f);s=smin(s,box(q,V(0,1.18f,-.01f),V(.15f,.1f,.055f),.05f),.05f);U(s,12);U(box(V(fabsf(q.x),q.y,q.z),V(.25f,.6f,-.12f+.3f),V(.025f,.03f,.2f),.015f),11);U(box(q,V(0,1.2f,-.065f),V(.13f,.07f,.006f),.005f),13);
  int id=(int)(j*4+ix*2+(p.x>0));float hh=hash(id*13+5);if(!(VAR==1&&j==1&&ix==0&&p.x>0)&&hh>.18f){v3 e=sub(q,V(.05f*(hh-.5f),1.29f+.06f*hh,.16f));U(smin(ell(e,V(0,0,0),V(.085f,.115f,.1f)),ell(e,V(0,.03f,-.01f),V(.1f+.02f*(hh>.6f),.1f,.11f)),.02f),3);}}
 if(ADN)U(figX(p,&AD[0],1),3);
 if(ADN){v3 q=sub(p,add(AD[0].pos,V(0,1.68f,-.03f)));float h=ell(q,V(0,.02f,0),V(.125f,.13f,.125f));h=smin(h,ell(q,V(0,-.13f,-.03f),V(.135f,.14f,.09f))+.006f*sinf(q.x*90),.05f);U(h,3);}   // cheveux au carre
 return d;}
// ---------- SC 47 : la rue
static float maison(v3 q,float w,float h,float dp,int hero,int*mm){float d=1e9f;float b0=box(q,V(0,h*.6f,dp),V(w+.8f,h*.9f,dp+.8f),0);if(b0>1.5f)return b0;
 float body=box(q,V(0,h*.5f,dp),V(w,h*.5f,dp),.02f);float ro=mx(fabsf(q.x)*.72f+(q.y-h)-w*.72f,mx(h-q.y,fabsf(q.z-dp)-dp))*.8f;U(mn(body,ro),2);
 {float s=fabsf(fabsf(q.x)*.72f+(q.y-h)-w*.72f-.14f)-.11f;s=mx(s*.8f,mx(h-.35f-q.y,fabsf(q.z-dp)-dp-.3f));U(s,33);}
 float ax=fabsf(q.x);int nf=hero?2:1;for(int f=0;f<=nf;f++){float yy=f==2?h+.55f:1.35f+f*2.35f;v3 e=V(f==2?q.x:ax-w*.58f,q.y-yy,q.z);U(box(e,V(0,0,-.0f),V(.5f,.68f,.05f),0),14);
  U(mx(box(e,V(0,0,-.03f),V(.6f,.78f,.06f),0),-box(e,V(0,0,-.03f),V(.5f,.68f,.2f),0)),13);U(mx(mn(fabsf(e.x)-.03f,fabsf(e.y)-.03f),box(e,V(0,0,-.06f),V(.5f,.68f,.03f),0)),13);U(box(e,V(0,-.8f,-.14f),V(.66f,.06f,.12f),.03f),33);}
 U(box(q,V(0,1.05f,-.03f),V(.5f,1.05f,.06f),0),11);U(box(q,V(0,1.55f,-.08f),V(.3f,.32f,.03f),0),14);U(box(q,V(0,2.5f,-.6f),V(.95f,.06f,.65f),.02f),33);U(cap(V(ax,q.y,q.z),V(.85f,0,-1.1f),V(.85f,2.45f,-1.1f),.05f,.05f),13);
 U(box(q,V(w*.55f,h+1.5f,dp),V(.3f,1.2f,.3f),.02f),2);
 if(hero){UM(guirl(q,V(-w-.1f,h-.1f,-.2f),V(0,h+w*.72f-.05f,-.2f),.12f,16,&m_));UM(guirl(q,V(w+.1f,h-.1f,-.2f),V(0,h+w*.72f-.05f,-.2f),.12f,16,&m_));UM(guirl(q,V(-w,2.55f,-.15f),V(w,2.55f,-.15f),.2f,20,&m_));}
 return d;}
static float van(v3 p,v3 c,float a){v3 q=sub(p,c);q=V(q.x*cosf(a)+q.z*sinf(a),q.y,-q.x*sinf(a)+q.z*cosf(a));float d=box(q,V(0,1.25f,.5f),V(.95f,.85f,1.9f),.14f);d=smin(d,box(q,V(0,.8f,-1.7f),V(.92f,.4f,.6f),.14f),.12f);
 v3 m=V(fabsf(q.x),q.y,q.z);float w=1e9f;for(int i=0;i<2;i++)w=mn(w,mx(len(V(0,m.y-.36f,m.z-(i?1.5f:-1.5f)))-.36f,fabsf(m.x-.85f)-.13f));d=mn(d,w);d=mn(d,box(m,V(1.1f,1.3f,-1.25f),V(.1f,.14f,.05f),.03f));d=mn(d,cap(m,V(.5f,2.1f,-.8f),V(.5f,2.1f,1.8f),.02f,.02f));return d;}
static v3 VANP;static float VANA;
static float cambri(v3 p,int*mm){float d=1e9f;for(int i=0;i<ADN;i++){float b=figX(p,&AD[i],0);if(b>.6f){d=mn(d,b);continue;}v3 q=sub(p,AD[i].pos);float k=AD[i].k;v3 hh=add(AD[i].pos,mul(V(0,1.78f,0),k));
  if(i==0){b=smin(b,ell(p,add(AD[i].pos,V(0,1.02f*k,0)),V(.3f,.38f,.24f)),.12f);b=mn(b,ell(p,add(hh,V(0,-.01f,0)),V(.115f,.1f,.12f)));}            // petit et large, bonnet
  else{b=smin(b,ell(p,add(hh,V(0,-.03f,-.01f)),V(.13f,.12f,.135f))+.012f*sinf(q.x*70)*sinf(q.z*60+q.y*50),.02f);b=smin(b,mx(cap(p,add(AD[i].pos,V(0,1.35f*k,0)),add(AD[i].pos,V(0,.62f*k,0)),.17f,.24f),0.f-(q.y-.62f*k)),.05f);}   // grand et maigre, manteau
  U(b,3);if(i==1){v3 w=figW(&AD[i],AD[i].w[1]);v3 a=add(w,V(.0f,-.42f,.02f)),c=add(w,V(.02f,.28f,.0f));U(cap(p,a,c,.018f,.018f),4);U(cap(p,c,add(c,V(.11f,.05f,0)),.018f,.012f),4);}}return d;}
static float map_rue(v3 p,int*mm){float d=1e9f;
 {float g=p.y-.05f*fbm2(p.x*.8f+5,p.z*.8f+7)*2;float road=ss(2.6f,3.3f,fabsf(p.x));g-=.16f*road;g+=.03f*ss(.16f,.0f,fabsf(fabsf(p.x)-.85f));U(g*.8f,33);}
 float iz=cl(roundf((p.z-4)/9.5f),0,3);for(int o=-1;o<=1;o++){float j=iz+o;if(j<0||j>3)continue;v3 q=V(p.z-(4+j*9.5f),p.y,fabsf(p.x)-6.6f);UM(maison(q,3.1f,3.3f+.5f*hash(j*3+(p.x>0)),2.5f,0,&m_));}
 UM(maison(sub(p,V(0,.16f,42)),4.6f,5.1f,3,1,&m_));
 {float z=rep(p.z,9.5f);float x=fabsf(p.x)-3.7f;U(mx(cap(V(x,p.y,z),V(0,0,0),V(0,3.6f,0),.05f,.04f),fabsf(p.z-14)-20),4);U(mx(len(V(x,p.y-3.7f,z))-.14f,fabsf(p.z-14)-20),32);}
 {float z=rep(p.z-4.7f,9.5f);v3 q=V(fabsf(p.x)-5.2f,p.y,z);if(p.z<36&&p.z>-3){float r=len(V(q.x,0,q.z));U(mx((r-.95f*(1-q.y/2.8f)-.08f*sinf(q.y*14))*.6f,-q.y),30);}}
 UM(sapin(p,V(-2.9f,.15f,37.5f),3.2f,1.15f,&m_));
 if(VANP.y<100){U(van(p,VANP,VANA),4);}
 UM(cambri(p,&m_));
 if(VAR==5){U(mx(fabsf(p.z-27.6f)-.04f,mx(p.y-1.0f,fabsf(rep(p.x,.3f))-.05f)),13);U(box(p,V(0,.75f,27.6f),V(7,.04f,.03f),0),13);}
 return d;}
// ---------- SC 48 : horloge
static float map_horloge(v3 p,int*mm){float d=1e9f;U(.4f-p.z,2);{float r=sqrtf(p.x*p.x+(p.y-1.9f)*(p.y-1.9f));U(mx(fabsf(r-.4f)-.035f,fabsf(p.z)-.09f),4);U(mx(r-.38f,fabsf(p.z-.03f)-.02f),36);
  float c=mx(box(p,V(0,1.7f,.16f),V(.55f,.85f,.2f),.03f),-mx(r-.41f,-.2f));U(c,11);}
 {float r=len(V(p.x*.9f,p.y-2.62f,0));U(mx(mx(r-.42f,2.5f-p.y),fabsf(p.z-.16f)-.2f),11);}
 float mi=NP1*6.2832f/60,hr=(NP1/60)*6.2832f/12;v3 o=V(0,1.9f,-.03f);U(cap(p,o,add(o,V(sinf(mi)*.33f,cosf(mi)*.33f,0)),.013f,.006f),3);U(cap(p,o,add(o,V(sinf(hr)*.21f,cosf(hr)*.21f,.01f)),.017f,.01f),3);U(len(sub(p,o))-.025f,4);
 {float a=.22f*sinf(T*5.2f);v3 e=V(.62f*sinf(a),1.38f-.62f*cosf(a)+.0f,-.08f);U(cap(p,V(0,1.38f,-.08f),e,.008f,.008f),4);U(ell(p,e,V(.1f,.1f,.025f)),4);}
 UM(guirl(p,V(-.95f,2.62f,-.1f),V(.95f,2.62f,-.1f),.16f,11,&m_));U(cap(p,V(.62f,.8f,-.45f),V(.62f,1.12f,-.45f),.03f,.027f),13);U(ell(p,V(.62f,1.19f,-.45f),V(.013f,.04f,.013f)),32);U(box(p,V(.3f,.76f,-.4f),V(1.6f,.04f,.3f),.01f),11);return d;}
// ---------- SC 49 : escalier
static float map_marches(v3 p,int*mm){float d=1e9f;U(p.y,1);U(mn(1.75f-fabsf(p.x),mn(8.2f-p.z,8.4f-p.y)),2);{float s=flight(V(p.x,p.y,p.z-1.0f),13,1.1f);U(s,11);}U(box(p,V(0,2.6f*.5f,6.85f),V(1.75f,1.3f,1.69f),0),11);
 {float k=cl(p.z-1.0f,0,4.16f);float y0=k*RISE/RUN+.2f;v3 m=V(fabsf(p.x)-1.12f,p.y-y0-.85f,0);U(mx(len(m)-.045f,mx(.95f-p.z,p.z-5.2f)),11);float z=rep(p.z,.32f);U(mx(mx(len(V(m.x,0,z))-.022f,mx(m.y,-.85f-m.y)),mx(.95f-p.z,p.z-5.2f)),13);U(box(V(fabsf(p.x),p.y,p.z),V(1.12f,.6f,.95f),V(.08f,.6f,.08f),.02f),11);U(len(sub(V(fabsf(p.x),p.y,p.z),V(1.12f,1.3f,.95f)))-.11f,11);}
 UM(guirl(V(fabsf(p.x),p.y,p.z),V(1.05f,1.15f,1.0f),V(1.05f,3.55f,5.1f),.1f,20,&m_));for(int i=0;i<3;i++)U(box(p,V(-1.72f,2.2f+i*.75f,2.2f+i*1.1f),V(.03f,.28f,.22f),0),11);
 U(box(p,V(0,p.y,0),V(1e3f,1e3f,1e3f),0)+2e3f,2);
 U(pup(p,&K1),3);
 if(VAR==1){v3 q=sub(p,K1.pos);q=V(q.x,q.y*.85f-q.z*.53f,q.y*.53f+q.z*.85f);U(box(q,V(0,.06f,-.12f),V(.2f,.018f,.5f),.015f),4);U(cap(V(fabsf(q.x),q.y,q.z),V(.17f,-.02f,.4f),V(.17f,-.02f,-.6f),.016f,.016f),4);}
 return d;}
// ---------- SC 50 : pieges
static float map_piege(v3 p,int*mm){float d=1e9f;
 if(VAR==0){U(p.y,1);U(mn(2.2f-fabsf(p.x),6.5f-p.z),2);{float s=flight(V(p.x-.2f,p.y,p.z-3.0f),14,1.0f);U(s,11);}
  float a=NP1;v3 o=V(0,4.4f,2.1f);v3 q=sub(p,o);q=V(q.x*cosf(a)+q.y*sinf(a),-q.x*sinf(a)+q.y*cosf(a),q.z);
  U(cap(q,V(0,0,0),V(0,-2.4f,0),.014f,.014f),12);float r=len(V(q.x,0,q.z));U(mx(mx(fabsf(r-.25f)-.012f,fabsf(q.y+2.98f)-.27f),-1),4);U(mx(r-.25f,fabsf(q.y+3.0f)-.24f),4);U(mx(fabsf(r-.262f)-.012f,mn(fabsf(q.y+2.72f),fabsf(q.y+3.24f))-.014f),4);
  U(mx(mx(fabsf(r-.255f)-.004f,fabsf(q.y+2.98f)-.15f),-1),13);{float h=len(V(q.x,q.y+2.72f,0));U(mx(mx(sqrtf((h-.27f)*(h-.27f)+q.z*q.z)-.008f,-q.y-2.72f),-1),4);}
  {float g=r-.25f+0;float dr=mx(fabsf(g)-.02f,fabsf(q.y+2.78f+.09f*sinf(atan2f(q.z,q.x)*5))-.05f);U(dr,13);}
  UM(guirl(p,V(-2.1f,3.4f,3.6f),V(2.1f,3.4f,3.6f),.35f,14,&m_));U(mx(len(V(fabsf(p.x-.2f)-1.05f,0,rep(p.z,.4f)))-.025f,mx(p.y-3.2f,3.0f-p.z)),13);
  U(cap(p,V(1.4f,0,1.6f),V(1.4f,.42f,1.6f),.2f,.2f),4);U(cap(p,V(-1.5f,0,2.4f),V(-1.5f,.42f,2.4f),.2f,.2f),4);return d;}
 if(VAR==1){// trappe : le sol a un trou, le fer est en equilibre au bord
  float fl=mx(p.y,-box(p,V(0,-.6f,1.6f),V(.55f,1,.6f),0));U(fl,1);U(4.6f-p.z,2);U(2.4f-fabsf(p.x),2);U(p.y+3.2f,14);
  {v3 q=sub(p,V(-.02f,.035f,1.03f));float a=NP1;q=V(q.x,q.y*cosf(a)-q.z*sinf(a),q.y*sinf(a)+q.z*cosf(a));float w=.105f*sqrtf(cl((.2f-q.z)/.36f,0,1));float b=mx(mx(fabsf(q.x)-w-.004f,fabsf(q.z)-.2f),fabsf(q.y)-.028f)*.6f;b=smin(b,mx(mx(fabsf(q.x)-w*.7f,fabsf(q.z+.03f)-.14f),fabsf(q.y-.05f)-.03f)*.6f,.03f);U(b,4);
   float h=cap(q,V(0,.17f,.07f),V(0,.17f,-.13f),.02f,.02f);h=mn(h,cap(q,V(0,.17f,.07f),V(0,.07f,.09f),.016f,.016f));h=mn(h,cap(q,V(0,.17f,-.13f),V(0,.07f,-.14f),.016f,.016f));U(h,11);U(cap(q,V(0,.15f,-.15f),V(-.35f,-.01f,-.6f),.009f,.009f),3);}
  U(box(p,V(-1.4f,.5f,3.6f),V(.4f,.5f,.4f),.02f),11);U(cap(p,V(1.3f,0,3.2f),V(1.3f,.34f,3.2f),.2f,.2f),4);U(box(p,V(1.4f,1.2f,4.3f),V(.7f,1.2f,.2f),.02f),11);U(box(p,V(0,1.9f,4.55f),V(.55f,.55f,.04f),0),34);U(mx(mn(fabsf(p.x),fabsf(p.y-1.9f))-.025f,box(p,V(0,1.9f,4.5f),V(.55f,.55f,.02f),0)),13);
  UM(guirl(p,V(-2.3f,2.75f,4.4f),V(2.3f,2.75f,4.4f),.3f,16,&m_));return d;}
 U(p.y,1);U(4.6f-p.z,2);U(3-fabsf(p.x),2);U(box(p,V(0,1.55f,4.62f),V(.95f,.95f,.06f),0),34);U(mx(mn(fabsf(p.x)-.035f,fabsf(p.y-1.55f)-.03f),box(p,V(0,1.55f,4.53f),V(.95f,.95f,.02f),0)),13);U(mx(box(p,V(0,1.55f,4.52f),V(1.07f,1.07f,.07f),.01f),-box(p,V(0,1.55f,4.5f),V(.94f,.94f,.3f),0)),13);U(box(p,V(0,.44f,4.4f),V(1.2f,.03f,.17f),.01f),13);
 for(int i=0;i<16;i++){float r=.075f+.03f*hash(i+3);float x=-1.05f+2.1f*hash(i*7+1),z=1.0f+2.7f*hash(i*5+2);float t=mx(0,1-T*1.0f-.0f);x+=(hash(i*3+9)-.5f)*-1.6f*t*t;z+=1.1f*t*t*hash(i+44);v3 c=V(x,r,z);U(len(sub(p,c))-r,31);U(cap(p,add(c,V(r*.8f*sinf(i*2+t*6),r*.8f*cosf(i*2+t*6),0)),add(c,V(r*1.2f*sinf(i*2+t*6),r*1.2f*cosf(i*2+t*6),0)),.018f,.016f),4);}
 U(box(p,V(-1.9f,.35f,3.7f),V(.4f,.35f,.5f),.03f),12);UM(sapin(p,V(2.0f,0,3.6f),2.6f,.8f,&m_));UM(gift(p,V(1.35f,0,2.9f),V(.18f,.13f,.16f),&m_));
 {v3 q=sub(p,V(-.62f,0,.95f));U(mx(box(q,V(0,.14f,0),V(.2f,.14f,.15f),.0f),-box(q,V(0,.2f,0),V(.19f,.19f,.14f),0)),35);}return d;}
// ---------- SC 51 : le plan au crayon. Traits 2D de la maison en coupe (x -2..2, y 0..7.6)
static float seg2(float x,float y,float ax,float ay,float bx,float by){float px=x-ax,py=y-ay,ex=bx-ax,ey=by-ay;float h=cl((px*ex+py*ey)/(ex*ex+ey*ey),0,1);px-=ex*h;py-=ey*h;return sqrtf(px*px+py*py);}
static const float TR[][4]={{-2,0,2,0},{-2,0,-2,5.7f},{2,0,2,5.7f},{-2.25f,5.52f,0,7.7f},{2.25f,5.52f,0,7.7f},{-2,1.9f,2,1.9f},{-2,3.8f,2,3.8f},{-2,5.7f,2,5.7f},{.35f,1.9f,.35f,3.8f},{-.4f,3.8f,-.4f,5.7f},{-2,0,-2.45f,0},{-2.2f,.0f,-2.2f,1.4f},
 {-1.0f,3.7f,-1.0f,2.9f},{-1.2f,2.9f,-.8f,2.9f},{-1.15f,2.5f,-.85f,2.5f},{-1.2f,2.9f,-1.15f,2.5f},{-.8f,2.9f,-.85f,2.5f},{.6f,4.0f,1.2f,4.0f},{.6f,4.0f,.75f,4.35f},{.75f,4.35f,1.2f,4.0f},{1.0f,.9f,1.7f,.9f},{1.0f,1.6f,1.7f,1.6f},{1.0f,.9f,1.0f,1.6f},{1.7f,.9f,1.7f,1.6f},{-.3f,.1f,.3f,.7f},{.3f,.7f,.6f,1.5f}};
static float plan2(float x,float y,float prog,float*th){float d=1e9f;int n=sizeof TR/16;*th=.035f;for(int i=0;i<n;i++){float a=cl(prog*n-i,0,1);if(a<=0)break;const float*t=TR[i];float e=seg2(x,y,t[0],t[1],mix(t[0],t[2],a),mix(t[1],t[3],a));if(e<d){d=e;*th=i<11?.05f:.028f;}}
 if(prog>.9f)for(int i=0;i<4;i++){float e=fabsf(len(V(x-1.05f-i*.22f,y-.13f,0))-.1f);d=mn(d,e);}return d;}
static float map_dessin(v3 p,int*mm){float d=1e9f;U(p.y,1);U(box(p,V(0,.006f,.0f),V(.4f,.004f,.56f),.0f),36);float s=.115f;float X=p.x/s,Y=(p.z+.44f)/s;
 if(NP2>0){float th;float e=(plan2(X,Y,1,&th)-th*1.3f)*s;U(mx(e,p.y-.01f-NP2)*.8f,13);}
 for(int i=0;i<4;i++){float a=.6f+i*1.9f;v3 c=V((i&1?.58f:-.56f)+.05f*i,.012f,-.4f+i*.25f);U(cap(p,c,add(c,V(.09f*cosf(a),0,.09f*sinf(a))),.007f,.007f),11);}
 {float a=T*9*(NP1<1);v3 t=V(.0f,.01f,0);float X0=0,Y0=0;int n=sizeof TR/16;int i=cl(NP1*n,0,n-1);float f=cl(NP1*n-i,0,1);X0=mix(TR[i][0],TR[i][2],f)*s;Y0=mix(TR[i][1],TR[i][3],f)*s-.44f;t=V(X0,.012f,Y0);if(NP1>=1)t=V(.5f,.3f+NP2,-.1f);v3 dd=nrm(V(.45f+.04f*sinf(a),.75f,-.35f));
  U(cap(p,t,add(t,mul(dd,.02f)),.001f,.007f),3);U(cap(p,add(t,mul(dd,.02f)),add(t,mul(dd,.17f)),.007f,.007f),11);
  v3 h=add(t,mul(dd,.075f));U(smin(ell(p,add(h,V(.035f,.0f,-.02f)),V(.04f,.03f,.045f)),cap(p,h,add(h,V(.05f,.005f,-.03f)),.011f,.018f),.02f),3);U(cap(p,add(h,V(.05f,.01f,-.05f)),add(h,V(.3f,.1f,-.32f)),.036f,.055f),3);}
 U(ell(p,V(-.52f,.05f,.38f),V(.06f,.06f,.06f)),31);U(cap(p,V(.55f,0,.45f),V(.55f,.1f,.45f),.04f,.045f),13);return d;}
// ---------- SC 52 : la maison en coupe
static float map_coupe(v3 p,int*mm){float d=1e9f;{float g=p.y+.02f-.12f*fbm2(p.x*.6f+3,p.z*.6f+8);U(mx(g,-box(p,V(0,0,1.2f),V(2.05f,.3f,1.3f),0))*.8f,33);}
 float ax=fabsf(p.x);{// coque : murs, planchers, toit ; ouverte devant (z<0)
  float in=1e9f;for(int f=0;f<3;f++)in=mn(in,box(p,V(0,f*1.9f+.95f,.9f),V(1.92f,.87f,1.5f),0));float at=mx(mx(ax*.97f+(p.y-5.7f)-1.88f,5.78f-p.y)*.72f,p.z-2.4f);in=mn(in,at);
  float o=mn(box(p,V(0,2.85f,1.25f),V(2.06f,2.87f,1.25f),0),mx(mx(ax*.97f+(p.y-5.7f)-2.1f,5.7f-p.y)*.72f,fabsf(p.z-1.25f)-1.25f));U(mx(o,-in),2);
  U(mx(mx(fabsf(ax*.97f+(p.y-5.7f)-2.22f)*.72f-.09f,5.25f-p.y),fabsf(p.z-1.25f)-1.4f),33);}
 U(box(p,V(.35f,2.85f,1.4f),V(.05f,.9f,1.1f),0),2);U(box(p,V(-.4f,4.75f,1.4f),V(.05f,.9f,1.1f),0),2);U(box(p,V(1.2f,7.6f,1.7f),V(.2f,.7f,.2f),0),2);
 // rez-de-chaussee : porte, sapin, fenetre, boules
 U(box(p,V(-1.98f,.72f,.9f),V(.07f,.7f,.42f),.01f),11);U(len(sub(p,V(-1.86f,.7f,.6f)))-.04f,4);UM(sapin(p,V(-.55f,.08f,1.6f),1.35f,.42f,&m_));U(box(p,V(1.3f,1.2f,2.4f),V(.36f,.36f,.05f),0),34);U(mx(mn(fabsf(p.x-1.3f),fabsf(p.y-1.2f))-.02f,box(p,V(1.3f,1.2f,2.32f),V(.36f,.36f,.02f),0)),13);
 for(int i=0;i<7;i++){float t=ss(.1f+i*.05f,.45f+i*.05f,T);v3 c=V(.75f+i*.17f,.16f+.9f*(1-t)*(1-t)+(1-t)*4*0,.55f+.5f*hash(i+2));U(len(sub(p,c))-.075f,31);}
 // 1er : pots au bout de la corde ; bureau ; 2e : fer sur la trappe, armoire, lit ; grenier : caisses
 for(int i=0;i<2;i++){float t=ss(.75f+i*.15f,1.05f+i*.15f,T);v3 o=V(-1.35f+i*.75f,3.72f,.7f);float a=.3f*sinf(T*6+i)*t;v3 e=add(o,V(.8f*sinf(a)*t,-.25f-.65f*t*cosf(a),0));U(cap(p,o,e,.012f,.012f),12);U(mx(len(V(p.x-e.x,0,p.z-e.z))-.13f,fabsf(p.y-e.y+.13f)-.14f),4);}
 for(int i=0;i<7;i++)U(box(p,V(.75f+i*.17f,1.95f+(i+1)*.12f*.5f+0*i,1.7f),V(.085f,(i+1)*.12f+.06f,.35f),0),11);
 U(box(p,V(1.3f,4.12f,1.7f),V(.5f,.14f,.5f),.04f),13);U(box(p,V(1.78f,4.35f,1.7f),V(.04f,.4f,.5f),.02f),11);U(box(p,V(-1.55f,4.5f,1.9f),V(.3f,.62f,.35f),.02f),11);
 {float t=ss(1.5f,1.8f,T);v3 c=V(.35f,3.98f+.3f*(1-t),.5f);float a=.12f*sinf(T*13)*t;v3 q=sub(p,c);q=V(q.x*cosf(a)+q.y*sinf(a),-q.x*sinf(a)+q.y*cosf(a),q.z);float w=.09f*sqrtf(cl((.2f-q.x)/.4f,0,1));U(mx(mx(fabsf(q.z)-w,fabsf(q.x)-.2f),fabsf(q.y)-.04f)*.6f,4);U(mx(fabsf(len(V(q.x+.02f,q.y-.06f,0))-.1f)-.018f,mx(fabsf(q.z)-.02f,.0f-q.y)),4);}
 for(int i=0;i<3;i++)U(box(p,V(-.8f+i*.65f,5.98f+.05f*(i&1),1.7f),V(.24f,.2f+.05f*(i&1),.25f),.01f),35);
 UM(guirl(p,V(-2.3f,5.6f,-.2f),V(0,7.85f,-.2f),.06f,13,&m_));UM(guirl(p,V(2.3f,5.6f,-.2f),V(0,7.85f,-.2f),.06f,13,&m_));
 U(pup(p,&K1),3);UM(cambri(p,&m_));return d;}
// ---------- SC 53 : la porte
static float map_porte(v3 p,int*mm){float d=1e9f;
 if(VAR==0){U(p.y,1);{float w=mx(-(p.z-2.0f)*-1,-1e9f);(void)w;U(mx(2.0f-p.z,-box(p,V(0,1.05f,2.0f),V(.62f,1.06f,.4f),0)),2);}
  U(box(p,V(0,1.09f,2.1f),V(.6f,1.02f,.04f),.0f),11);for(int i=0;i<2;i++){U(box(p,V(0,.42f+.0f*i,2.05f),V(.42f,.24f,.02f),.01f),11);}
  U(box(p,V(0,1.45f,2.05f),V(.4f,.48f,.015f),0),36);U(mx(mn(fabsf(p.x),fabsf(p.y-1.45f))-.018f,box(p,V(0,1.45f,2.03f),V(.4f,.48f,.015f),0)),11);U(mx(box(p,V(0,1.1f,1.97f),V(.74f,1.18f,.05f),.01f),-box(p,V(0,1.05f,2),V(.61f,1.06f,.4f),0)),13);U(box(p,V(0,.03f,2.2f),V(.6f,.035f,.02f),0),14);
  U(len(sub(p,V(.48f,1.0f,2.0f)))-.045f,4);UM(guirl(p,V(-.85f,2.35f,1.9f),V(.85f,2.35f,1.9f),.1f,9,&m_));U(cap(p,V(-1.1f,0,1.6f),V(-1.1f,1.7f,1.6f),.025f,.025f),11);U(cap(p,V(-1.08f,1.6f,1.6f),V(-1.05f,.75f,1.55f),.1f,.2f),12);
  U(box(p,V(1.05f,.4f,1.7f),V(.25f,.4f,.2f),.01f),11);U(ell(p,V(-.55f,.07f,.35f),V(.07f,.07f,.07f)),31);U(ell(p,V(.42f,.06f,.75f),V(.06f,.06f,.06f)),31);return d;}
 // VAR 1 : la porte est le mur de gauche (x=0) ; poignee en gros plan, l'entree derriere, l'enfant au fond
 U(p.y,1);U(p.x,11);U(mx(-box(V(p.x,p.y,p.z),V(0,1.0f,1.0f),V(.012f,.7f,.33f),.0f),1e3f)+1e4f,11);U(mn(3.4f-p.x,7.2f-p.z),2);
 {v3 c=V(0,1.05f,1.0f);U(mx(box(p,c,V(.012f,.16f,.045f),.01f),-1e3f),4);U(cap(p,c,add(c,V(.075f,0,0)),.018f,.016f),4);float a=NP1;v3 e=add(c,V(.075f,-.16f*sinf(a),.16f*cosf(a)));U(cap(p,add(c,V(.075f,0,0)),e,.017f,.014f),4);U(len(sub(p,e))-.02f,4);U(cap(p,V(0,.95f,1.0f),V(.02f,.95f,1.0f),.018f,.016f),4);
  U(box(p,V(.0f,1.28f,1.0f),V(.02f,.035f,.05f),.01f),4);{float x=0;for(int i=0;i<7;i++){v3 q=V(.035f,1.27f-.02f*0-.035f*i*(i<4?1:.0f)-(i>=4?.105f:0),1.05f+.02f*i);x=mn(x?x:1e9f,fabsf(len(sub(p,q))-.014f)-.004f);}U(x,4);}}
 UM(sapin(p,V(2.3f,0,6.0f),2.9f,.95f,&m_));U(box(p,V(.6f,1.6f,7.15f),V(.6f,.8f,.05f),0),34);U(mx(mn(fabsf(p.x-.6f),fabsf(rep(p.y-1.6f,.53f)))-.03f,box(p,V(.6f,1.6f,7.08f),V(.6f,.8f,.02f),0)),13);UM(guirl(p,V(0,2.6f,6.9f),V(3.3f,2.6f,6.9f),.3f,12,&m_));
 U(pup(p,&K1),3);return d;}
static float map_n(v3 p,int*mm){switch(SC){case 40:return map_grand(p,mm);case 41:return map_glace(p,mm);case 42:return map_entree(p,mm);case 43:return map_grenier(p,mm);case 44:return map_cadre(p,mm);case 45:return map_avion(p,mm);case 46:return map_cabine(p,mm);case 47:return map_rue(p,mm);case 48:return map_horloge(p,mm);case 49:return map_marches(p,mm);case 50:return map_piege(p,mm);case 51:return map_dessin(p,mm);case 52:return map_coupe(p,mm);}return map_porte(p,mm);}
static float paint_n(v3 p){int m=0;map_n(p,&m);return m==31;}
// silhouettes 2D (cadre, vitre)
static float homme2(float x,float y,float k){x/=k;y/=k;float d=len(V(x,(y-.84f)*.86f,0))-.095f;float w=.17f+.05f*ss(.72f,.3f,y);d=mn(d,mx(fabsf(x)-w*(y>.6f?sqrtf(mx(0,1-(y-.6f)*(y-.6f)/.02f)):1),mx(y-.74f,-y)));return d*k;}
static float alb_n(v3 p,v3 n,int m,float al){
 if(m==2&&SC<=42&&p.y<.006f&&n.y>.8f)m=1;
 if(m==1)al=.32f*(SC==46?.4f:1)*(fabsf(rep(SC==43||SC==53?p.x:p.x,.18f))<.005f?.5f:1)*(.85f+.15f*sinf(p.z*2+floorf(p.x/.18f)*5));
 if(m==2){float s=fabsf(rep(p.x+p.z,.24f))<.06f?.88f:1;al=.5f*s;if(SC==43)al=.42f*(fabsf(rep(p.x*0+p.y,.22f))<.008f?.6f:1);if(SC==47)al=.2f*(fabsf(rep(p.y,.22f))<.015f?.6f:1);if(SC==52)al=.4f*(p.z<.02f?1.4f:s);if(SC==42||SC==44)al=.45f*s;if(SC==46)al=.4f;}
 if(m==11)al=SC==49&&VAR==0&&p.y>2.3f&&p.z>4&&fabsf(p.x)<.62f?.012f:.17f;if(m==12)al=SC==46?.13f:.3f;if(m==37)al=.85f;if(m==38)al=.3f;if(m==39)al=.6f;if(m==14)al=0;if(m==13)al=.7f;if(m==4)al=SC==45?.1f:SC==47?.3f:SC==50||SC==53?.32f:.12f;
 if(m==30&&SC==40&&VAR==3)al=.05f;else if(m==30)al=.13f+.13f*fabsf(sinf(p.y*95+3*sinf(p.x*43)+2*sinf(p.z*47)));if(m==31)al=.75f;if(m==33)al=.82f;if(m==35)al=.42f+.2f*(fabsf(rep(p.x+p.y,.11f))<.025f);if(m==36)al=SC==45?0:.7f;
 if(SC==46&&VAR==2&&m==13&&len(sub(p,V(1.1f,.76f,.54f)))<.17f&&p.y>.737f){float z=(p.z-.54f)/1.35f;al=.5f;if(z<-.05f)al=.75f-.35f*(fabsf(rep(p.x,.016f))<.004f);else if(fabsf(rep(z-.03f,.05f))<.009f)al=.12f;}
 if(SC==44&&m==36){float x=p.x,y=p.y-1.17f;static const float PX[8]={-.42f,-.31f,-.19f,-.06f,.17f,.29f,.40f,.05f},PK[8]={.52f,.6f,.42f,.66f,.62f,.44f,.55f,.34f};al=.72f-.25f*len(V(x,y-.3f,0));
  for(int i=0;i<8;i++){float t0=.12f+.15f*i;float g=i==7?1:1-ss(t0,t0+.09f,T);if(g<=0)continue;float k=PK[i]*(1+.12f*(1-g));float s=homme2(x-PX[i],y,k);al=mix(al,.03f,g*ss(.004f,-.002f,s));}}
 if(SC==48&&m==36){float x=p.x,y=p.y-1.9f,r=sqrtf(x*x+y*y),a=atan2f(x,y);al=.75f;float h=fabsf(rep(a,.5236f))*r,mi=fabsf(rep(a,.10472f))*r;if((r>.27f&&r<.335f&&h<.012f)||(r>.345f&&r<.36f&&mi<.004f)||fabsf(r-.367f)<.003f)al=.03f;}
 if(SC==51&&m==36){float s=.115f,th;float e=plan2(p.x/s,(p.z+.44f)/s,NP1,&th);float g=.7f+.3f*sinf(p.x*900)*sinf(p.z*700);al=mix(.78f,.08f,g*ss(th*.8f,th*.35f,e));}
 return al;}
static float neigeF(float x,float y){float b=1.0f+.18f*y;float h=.35f+.18f*sinf(x*1.3f)+.1f*sinf(x*3.1f+1);if(y<h)return 1.25f;for(int i=0;i<2;i++){float px=rep(x+i*.8f,1.7f+i*.6f);float hh=1.5f+.5f*sinf(floorf((x+i*.8f)/(1.7f+i*.6f)+.5f)*2.3f);float w=.42f*(1-(y-h)/hh);if(y<h+hh&&fabsf(px)<w*(.75f+.25f*(1-fmodf((y-h)*4,1))))b=mn(b,.62f+.2f*i);}return b;}
static float emis_n(v3 p,v3 r,int m){
 if(SC==40&&(m==2||m==11)&&p.y>1.5f){float g=ss(-3,8.5f,p.z);return (p.y>4.9f?.12f+.5f*g*g:fabsf(p.x)>4.3f?.1f+.42f*g*g*ss(1.5f,2.5f,p.y):.16f)*(m==11?.45f:1);}
 if(SC==46&&m==2){if(p.z>6.5f)return .95f-.12f*(fabsf(rep(p.x,.16f))<.04f)-.25f*fabsf(p.y-1.3f);return .16f*ss(1.5f,2.6f,p.y);}
 if(m==32){float tw=.75f+.25f*sinf(T*7+p.x*13+p.y*17+p.z*11);return SC==45?2.2f:3.2f*tw*(SC==47&&fabsf(p.x)>3?NOFF:1);}
 if(m==31)return SC==40?.1f:.05f;
 if(m==34){if(SC==40)return neigeF(p.x,p.y-.45f)*1.9f;if(SC==42)return 1.35f;if(SC==43)return (VAR==1?1.4f:VAR==0?.42f:.12f)*neigeF(p.x*1.4f,p.y-.75f);if(SC==46)return .22f+.12f*sinf(p.z*2);if(SC==50)return (VAR==2?.75f:.6f)*neigeF(p.x*1.2f,p.y-.8f);if(SC==52)return .35f;if(SC==53)return .5f*neigeF(p.x,p.y-.8f);return 1;}
 if(m==36&&SC==45){float x=p.x-3,y=p.y-17,rr=len(V(x,y,0));float R=36;float c=fbm2(x*.09f+7,y*.09f+3);if(rr<R)return .95f+.45f*(c-.45f)*2*(1)-.1f*(rr/R)*(rr/R);return .06f+.4f*expf(-(rr-R)*.06f)+(hash((unsigned)(floorf(x*1.2f)*7919+floorf(y*1.2f)*10007))>.996f?.6f:0);}
 if(SC==48&&m==36)return .12f;
 if(SC==53&&m==36){float a=homme2(p.x+.16f-.02f*sinf(T*2),p.y-.75f,1.18f),b=homme2(p.x-.2f,p.y-.75f,.93f);return mix(.12f,1.0f-.35f*(p.y-1.3f),ss(-.02f,.035f,mn(a,b)));}
 if(SC==53&&VAR==0&&m==1&&p.z<2.1f){float z=2.1f-p.z;float L_=.3f+2.6f*NP1;float s=0;static const float FT[4]={-.27f,-.12f,.13f,.27f};for(int i=0;i<4;i++){float x=FT[i]*(1+z*.35f);s=mx(s,ss(.075f+z*.03f,.035f,fabsf(p.x-x))*ss(L_,L_*.8f,z));}float w=ss(.62f+z*.35f+.05f,.5f+z*.35f,fabsf(p.x));return .95f*w*expf(-z*.75f)*(1-.95f*s);}
 if(m==14){if(SC==40)return 1.6f+.8f*sinf(p.y*30-T*14+p.z*9)*sinf(p.z*25);if(SC==46)return .9f;if(SC==50)return .8f;if(SC==53)return 2.2f;
  if(SC==41&&p.z>5){float x=p.x/.76f,y=(p.y-1.12f)/.43f;float fl=(fmodf(T*9,1)<.35f)?1:0;float s=1e9f;float bx=x*1.7f+.9f,by=y+1.05f;s=homme2(bx,by,1.65f);s=mn(s,mx(fabsf(bx)-.34f,fabsf(by-1.53f)-.03f));s=mn(s,mx(fabsf(bx)-.17f,fabsf(by-1.63f)-.1f));s=mn(s,mx(fabsf(y+.02f+.05f*(x))-.045f,fabsf(x+.1f)-.4f));s=mn(s,len(V(x+.2f,(y+.16f)*.6f,0))-.07f);
   float g=.75f-.35f*fabsf(x-.2f)-.2f*fabsf(y);g*=.8f+.2f*(fabsf(rep(x+y*.5f,.3f))<.1f);float v=mix(.02f,g,ss(0,.03f,s));v+=fl*1.6f*expf(-len(V((x-.36f)*1.5f,y+.03f,0))*7);return (v*.95f+.04f)*(.9f+.1f*sinf(p.y*480));}
  if(SC==47){if(p.z>38)return 1.7f;float j=roundf((p.z-4)/9.5f);int id=(int)j*2+(p.x>0);return VAR==3?1.5f*(T<.18f+.2f*id?1:.012f):VAR>=4?.012f:(hash(id+3)>.55f?1.1f:.02f);}
  return 1;}
 if(SC==52&&m==2&&p.z>.02f&&p.y>0){int f=p.y>5.7f?3:(int)(p.y/1.9f);float lx=f==0?-.3f:f==1?(p.x<.35f?-.9f:1.2f):f==2?(p.x<-.4f?-1.2f:.8f):0;float yy=p.y-f*1.9f-1.35f;return NLUM[f]*(.18f+.75f*expf(-((p.x-lx)*(p.x-lx)*.9f+yy*yy*1.1f+(2.4f-p.z)*.5f)));}
 return 0;}
static void setup_n(float T){memset(&K1,0,sizeof K1);K1.k=1;K1.pos=V(0,1e3f,0);K2=K3=K1;ADN=0;FARZ=0;NOFF=1;NP1=NP2=0;VANP=V(0,1e3f,0);VANA=0;DOORA=0;WATCH.pos=V(0,1e3f,0);YOU.pos=V(0,1e3f,0);CLKS=floorf(T)+20;TVF=1;ABK=SC==41?.42f:1;
 fogD=.03f;amb=.1f;bgG=0;TM=30;
 if(SC==40){float ya=0;if(VAR==1)ya=3.1416f*eo((T-.05f)/.3f);kid(&K1,V(.0f,0,VAR==1?2.4f:2.5f),ya);
  if(VAR==0){float u=eo(T/1.9f),z=.13f*ss(1.4f,1.53f,T);K1.head.x=.012f*sinf(T*2);cam(V(.55f*(1-u)+HX*.4f,.72f+.2f*(1-u)+HY*.4f,-2.6f+2.75f*u),V(0,mix(1.95f,1.5f,u),6.3f),.0f,1.18f*(1+z));NEARZ=1.1f;}
  if(VAR==1){for(int s=0;s<2;s++){K1.e[s].x*=1+.6f*hit(T,.1f,4);K1.w[s].y+=.25f*hit(T,.1f,4);K1.w[s].x*=1+.5f*hit(T,.1f,4);}float z=.14f*ss(.2f,.33f,T);cam(V(.1f+HX*.4f,.88f+HY*.4f,1.12f),V(.02f,.97f,2.4f),.02f,1.3f*(1+z));NEARZ=0;FARZ=2.2f;}
  if(VAR==3){kid(&K1,V(.0f,0,2.6f),0);K1.head.z=.03f;cam(V(1.15f+HX*.3f,4.55f-.25f*T+HY*.3f,6.0f-.1f*T),V(.0f,.35f,2.75f),.06f,1.1f*(1+.12f*ss(.3f,.43f,T)));NEARZ=4.4f;}
  if(VAR==2){float x=-.7f+.75f*T;kid(&K1,V(x,0,4.1f-1.6f*T),3.1416f+.35f);krun(&K1,T*13,.8f);for(int s=0;s<2;s++){float g=s?1:-1;K1.e[s]=V(g*.25f,1.03f,0);K1.w[s]=V(g*.31f,1.25f+.03f*sinf(T*15),.03f);}cam(V(-.1f+HX,.55f+HY,.15f),V(x*.5f,1.35f,4),.03f*sinf(T*7),1.25f);NEARZ=.0f;}
  LI(V(0,4.8f,-1.5f),V(0,1.6f,6.5f),.5f,-.2f,VAR==1?30:80,0,0);LI(V(0,5.5f,8.7f),V(0,.2f,1.8f),.75f,.35f,VAR==1?30:85,9,1);LI(V(3.7f,.6f,4.2f),V(0,.8f,3),-2,-3,1.8f,.2f,0);amb=.24f;fogD=.025f;}
 if(SC==41){kid(&K1,V(-.3f,.45f,4.05f),-.08f);ksit(&K1);float b=ss(0,.35f,fmodf(T,.7f))*ss(.7f,.45f,fmodf(T,.7f));K1.w[1]=mix3(V(.17f,.4f,.24f),V(.09f,.57f,.17f),b);K1.e[1]=V(.24f,.33f,.08f);
  if(VAR==20){float z=.0f;cam(V(.18f-.06f*T+HX*.3f,1.42f+HY*.3f,2.35f+.2f*T),V(.02f,.98f,4.6f),.0f,1.4f+z);NEARZ=.9f;}
  else{cam(V(.1f-.04f*T+HX*.15f,1.16f+HY*.15f,2.75f),V(.07f,.91f,4.2f),-.04f,1.4f*(1+.12f*ss(.45f,.58f,T)));}
  float fl=(fmodf(T*9,1)<.35f)?1.35f:.85f;LI(V(0,1.2f,5.5f),V(0,1.0f,2.0f),.2f,-.5f,11*fl,1.4f*fl,1);LI(V(1.15f,1.55f,4.55f),V(.27f,.75f,3.86f),.95f,.85f,2.6f*fl,.1f,0);LI(V(-.75f,1.75f,2.7f),V(.27f,.75f,3.86f),.975f,.93f,1.3f*fl,0,0);amb=.1f;fogD=.05f;TM=14;}
 if(SC==42){if(VAR<22){// 5 adultes bien separes : 2 de chaque cote, 1 au fond, 2 dans l'escalier ; 2 enfants au milieu. Personne a moins de 2,3 m de la camera.
   #define ADU(X,Y,Z,A,K,W,P,H) {adult(V(X,Y,Z),A,K,W,P);ADK[ADN-1]=H;}
   float s0=5.0f-.7f*T;float ys=.185f*(floorf((s0-2.0f)/.25f)+1);
   ADU(-.55f,0,3.4f+.3f*T,.1f,.98f,.28f,T*7,2);ADU(.88f,0,3.0f,2.9f-.4f*T,1.04f,.0f,0,3);ADU(-.06f,0,6.1f-.35f*T,3.1416f,.97f,.32f,T*7+2,1);
   ADU(-1.15f,ys,s0,3.1416f,.9f,.2f,T*6,4);{float s1=3.0f-.7f*T;kid(&K3,V(-1.12f,.185f*(floorf((s1-2.0f)/.25f)+1),s1),3.1416f);K3.bon=1;krun(&K3,T*11,.4f);}
   kid(&K1,V(.5f,0,3.2f+.6f*T),.05f);krun(&K1,T*14,.6f);K1.bon=1;}
  if(VAR==20){cam(V(.33f-.05f*T+HX*.6f,1.0f+HY*.6f,.5f+.2f*T),V(-.22f,1.3f,4.2f),.03f*sinf(T*6),1.3f);NEARZ=.0f;}
  else{float u=VAR==21?eo(T/.6f):1;cam(V(.1f+HX*.4f,1.3f+HY*.4f,VAR==22?.55f+.25f*T:.55f),V(mix(-2.6f,.02f,u),mix(1.35f,1.0f,u),5),.0f,1.35f*(VAR==22?1+.12f*ss(.72f,.85f,T):1));}
  LI(V(-.05f,1.35f,6.95f),V(0,.5f,1.0f),.8f,.3f,VAR==22?34:44,7,1);LI(V(.1f,2.0f,4.6f),V(0,1,5),-2,-3,VAR==22?1.6f:4.5f,.5f,0);LI(V(.2f,2.2f,1.2f),V(0,1,5),-2,-3,1.6f,0,0);amb=.24f;fogD=.035f;TM=12;}
 if(SC==43){if(VAR==0){kid(&K1,V(.0f,.52f,2.75f),3.1416f-.25f);ksit(&K1);K1.head.y+=.015f*sinf(T*2);K1.w[0]=V(-.03f,.36f,.26f);K1.w[1]=V(.03f,.36f,.26f);cam(V(.55f-.1f*T+HX*.2f,1.05f+HY*.2f,-.4f+.35f*T),V(0,1.25f,4.0f),.0f,1.45f);
   LI(V(.25f,2.0f,4.35f),V(0,.45f,2.0f),.75f,.3f,14,2.6f,1);amb=.07f;fogD=.05f;}
  if(VAR==1){float c=.62f;float t=fmodf(T+.12f,c*2)/(c*2);float h=4*t*(1-t);h=T<.75f?h*1.0f:h;kid(&K1,V(.03f,.55f+.62f*h,2.55f),3.0f+.3f*sinf(T*2));for(int s=0;s<2;s++){float g=s?1:-1;K1.e[s]=V(g*.27f,.98f+.06f*h,0);K1.w[s]=V(g*.46f,1.08f+.12f*h,.02f);K1.kn[s]=V(g*.17f,.37f+.06f*h,.12f*h);K1.an[s]=V(g*.24f,.12f+.1f*h,-.1f*h);}
   cam(V(-.25f+HX*.5f,.75f+HY*.5f,.0f),V(0,1.45f,3.2f),.05f*sinf(T*3),1.25f);LI(V(.2f,2.0f,4.35f),V(0,.7f,1.6f),.6f,.1f,26,3.2f,1);LI(V(0,2.4f,-1),V(0,1,3),-2,-3,2.2f,0,0);amb=.2f;fogD=.035f;}
  if(VAR==2){kid(&K1,V(.05f,0,2.7f),1.5708f+3.1416f);K1.hip=V(0,.13f,-.3f);K1.chest=V(0,.15f,-.02f);K1.head=V(0,.21f,.2f);for(int s=0;s<2;s++){float g=s?1:-1;K1.kn[s]=V(g*.12f,.09f,-.5f);K1.an[s]=V(g*.08f,.06f,-.28f-.4f);K1.e[s]=V(g*.18f,.06f,.12f);K1.w[s]=V(g*.05f,.07f,.28f);}
   cam(V(2.05f+HX*.1f,.2f+HY*.1f,2.35f+.05f*T),V(0,.3f,2.7f),.03f,1.35f);NEARZ=0;float a=-1.1f+1.7f*T;LI(V(2.6f,1.6f,1.0f),V(-2.9f,.55f,1.6f+1.5f*T),.982f,.95f,90,5,1);LI(V(-2.3f,.3f,2.2f+1.1f*T),V(2,.22f,2.7f),.5f,-.1f,16,1.6f,1);LI(V(1.9f,1.9f,1.4f),V(0,.4f,2.7f),-2,-3,1.2f,0,0);amb=.14f;fogD=.05f;}
  TM=14;}
 if(SC==44){cam(V(.28f-.2f*T+HX*.15f,1.42f+HY*.15f,-2.0f+.22f*T),V(0,1.47f,0),.04f-.03f*T,1.5f);LI(V(-1.1f,2.7f,-1.5f),V(.05f,1.42f,0),.93f,.8f,9.5f,.8f,1);LI(V(-.46f,1.06f,-.25f),V(0,1.3f,0),-2,-3,.12f,.02f,0);amb=.07f;fogD=.05f;TM=6;}
 if(SC==45){NP1=-10.5f+7.6f*T;NP2=2.6f+.9f*T;cam(V(HX*.5f,1.0f+HY*.5f,0),V(.3f*T,3.2f,30),.02f,1.5f);LI(V(12,60,130),V(0,0,25),.8f,.5f,9000,0,0);LI(V(-5,-2,8),V(0,2,30),-2,-3,14,0,0);amb=.05f;fogD=.004f;TM=420;}
 if(SC==46){if(VAR==1){float u=eo((T-.12f)/.22f);adult(V(.62f,-.62f+.62f*u,2.33f),0,.97f,0,0);AD[0].e[0]=V(-.3f,1.2f,.12f);AD[0].w[0]=V(-.36f,1.02f,.32f);AD[0].e[1]=V(.3f,1.2f,.12f);AD[0].w[1]=V(.36f,1.02f,.32f);
   float z=ss(.12f,.25f,T);cam(V(.05f+HX*(1+3*hit(T,.15f,6)),1.42f+HY*(1+3*hit(T,.15f,6)),-.1f+.15f*T),V(.5f,1.42f,3),.03f,mix(1.2f,1.42f,z));}
  if(VAR==0)cam(V(-.02f+HX*.3f,1.5f+HY*.3f,-.7f+.65f*T),V(.05f,1.15f,5),.0f,1.3f);
  if(VAR==2)cam(V(.98f+HX*.1f,1.5f+HY*.1f,.02f+.06f*T),V(1.08f,.78f,.6f),.12f,1.35f*(1+.1f*ss(.5f,.62f,T)));
  if(VAR==2){LI(V(3.2f,2.2f,1.3f),V(1.05f,.72f,.5f),.9f,.7f,9,2,0);LI(V(.0f,1.9f,.3f),V(1.1f,.7f,.5f),-2,-3,.7f,0,0);amb=.08f;}else{LI(V(0,1.7f,6.3f),V(0,.9f,1),.3f,-.3f,16,2.2f,1);LI(V(0,1.85f,.0f),V(0,1,3),-2,-3,1.3f,0,0);amb=.14f;}fogD=.05f;TM=12;}
 if(SC==47){
  LI(V(-14,30,55),V(0,0,14),-2,-3,1500,0,1);
  if(VAR==0){VANP=V(-1.0f,.03f,21-5.5f*T);VANA=0;cam(V(1.6f+HX*.4f,3.2f-.3f*T+HY*.4f,-7.5f+.9f*T),V(-.1f,2.6f,18),.0f,1.45f);}
  if(VAR==1){float z=13-2.85f*T;VANP=V(-.7f,.03f,z);VANA=0;cam(V(1.9f+HX*.4f,1.0f+HY*.4f,3.2f),V(-.5f,1.35f,z),.04f,1.35f);}
  if(VAR==0||VAR==1){for(int s=-1;s<2;s+=2){v3 l=add(VANP,V(s*.65f,.85f,-2.42f));LI(l,add(l,V(s*.25f+.12f*sinf(T*2),-.12f,-4)),.955f,.86f,VAR==1?45:90,VAR==1?7:16,0);}}
  if(VAR==2){VANP=V(.0f,.03f,24.8f);VANA=0;adult(V(-.5f,.06f,18.6f-.55f*T),3.1416f,.88f,.22f,T*5.5f);adult(V(.5f,.06f,18.9f-.55f*T),3.1416f,1.09f,.22f,T*5.5f+1.8f);AD[1].e[1]=V(.27f,1.16f,.02f);AD[1].w[1]=V(.3f,.98f,.2f);
   for(int s=-1;s<2;s+=2){v3 l=add(VANP,V(s*.65f,.85f,-2.42f));LI(l,V(s*.5f,.9f,14),.93f,.8f,80,16,1);}cam(V(.15f+HX*.4f,.62f+HY*.4f,14.6f),V(0,1.15f,18.6f),.02f,1.4f*(1+.12f*ss(.45f,.57f,T)));}
  if(VAR==3)cam(V(HX*.3f,6.8f-.5f*T+HY*.3f,-9.5f+1.2f*T),V(0,2.6f,20),.0f,1.55f);
  if(VAR==4)cam(V(-1.6f+.5f*T+HX*.3f,1.1f+HY*.3f,27.0f+1.1f*T),V(0,4.0f,42),.02f,1.35f);
  if(VAR==5){adult(V(-.42f,.06f,25.6f),0,.88f,0,0);adult(V(.42f,.06f,25.4f),0,1.09f,0,0);AD[1].e[1]=V(.27f,1.16f,.02f);AD[1].w[1]=V(.3f,.98f,.2f);AD[1].pos.x+=.02f*sinf(T*3);cam(V(.1f+HX*.3f,1.45f+HY*.3f,22.9f+.25f*T),V(0,2.5f,42),.0f,1.35f);}
  if(VAR>=2){LI(V(0,3.0f,39.5f),V(0,.5f,30),-2,-3,VAR==5?60:VAR==4?45:40,VAR==5?3:1,VAR==5);}
  bgG=.13f;amb=.12f;fogD=.018f;TM=70;}
 if(SC==48){NP1=20*60+59+eo((T-.45f)/.1f)+.25f*hit(T,.55f,9)*sinf((T-.55f)*50)*(T>.55f);if(VAR==1)NP1=21*60;float k=VAR==1?hit(fmodf(T,.12f),0,20)*.5f*(T<1.1f):0;
  if(VAR==0)cam(V(.25f-.1f*T+HX*.1f,1.72f+HY*.1f,-1.5f+.25f*T),V(0,1.88f,0),.03f,1.75f*(1+.13f*ss(.45f,.58f,T)));else cam(V(-.35f+.12f*T+HX*(.3f+k),1.35f+HY*(.3f+k),-1.55f+.14f*T),V(0,1.68f+.03f*T,0),-.06f+.02f*T,1.35f);
  LI(V(-1.3f,2.9f,-1.9f),V(.05f,1.75f,0),.93f,.8f,13,1,1);LI(V(.62f,1.2f,-.5f),V(0,1.8f,0),-2,-3,.18f,.02f,0);amb=.06f;fogD=.045f;TM=6;}
 if(SC==49){if(VAR==0){kid(&K1,V(0,2.6f,5.25f),3.1416f);K1.kn[0].x=-.12f;K1.an[0].x=-.17f;K1.kn[1].x=.12f;K1.an[1].x=.17f;for(int s=0;s<2;s++){float g=s?1:-1;K1.e[s]=V(g*.27f,.72f,-.05f);K1.w[s]=V(g*.13f,.6f,.06f);}
   cam(V(.35f+HX*.3f,1.45f+HY*.3f,-.1f+.5f*eo(T/1.2f)),V(0,4.1f,5.6f),.04f,1.12f*(1+.12f*ss(.07f,.2f,T)+.12f*ss(1.2f,1.33f,T)));LI(V(-.12f,2.75f,4.25f),V(0,4.0f,6.5f),.3f,-.05f,24,.8f,1);LI(V(0,2.0f,-1),V(0,1.5f,3),-2,-3,1.5f,0,0);amb=.07f;}
  else{float z=4.6f-3.1f*T,y=(z-1.0f)*RISE/RUN+.36f+.03f*fabsf(sinf(T*28));kid(&K1,V(.0f,y,z),3.1416f);ksit(&K1);for(int s=0;s<2;s++){float g=s?1:-1;K1.kn[s]=V(g*.12f,.2f,.22f);K1.an[s]=V(g*.12f,.02f,.42f);K1.e[s]=V(g*.26f,.56f,0);K1.w[s]=V(g*.36f,.76f,.02f);}
   cam(V(.45f+HX*.6f,.55f+HY*.6f,-.75f),V(0,mix(2.2f,1.3f,cl(T/1.2f,0,1)),3.2f),.05f,1.3f);LI(V(0,5.4f,7.6f),V(0,1.6f,2.0f),.9f,.55f,75,7,1);LI(V(0,2.4f,-1),V(0,1.5f,3),-2,-3,5.0f,0,0);amb=.18f;}fogD=.035f;TM=14;}
 if(SC==50){if(VAR==0){NP1=.17f*cosf(T*3.4f);cam(V(.15f+HX*.3f,.85f+HY*.3f,-.05f),V(.0f,1.62f,2.1f),.03f,1.5f);LI(V(.4f,5.2f,6.0f),V(0,1.2f,1.6f),.8f,.5f,85,8,1);LI(V(-1.5f,2.2f,-.5f),V(0,1.6f,2),-2,-3,1.6f,0,0);amb=.1f;}
  if(VAR==1){NP1=-.07f-.07f*sinf(T*7);cam(V(.5f-.1f*T+HX*.12f,.42f+HY*.12f,.05f),V(-.02f,.12f,1.2f),.06f,1.6f);LI(V(0,-1.6f,1.6f),V(0,1.0f,1.3f),.7f,.3f,9,2.5f,0);LI(V(.3f,2.5f,4.3f),V(0,0,.8f),.7f,.3f,34,3,1);LI(V(-1.4f,1.5f,.2f),V(0,.1f,1),-2,-3,1.6f,0,0);amb=.12f;}
  if(VAR==2){cam(V(.2f+HX*.2f,.4f+HY*.2f,-.35f+.2f*T),V(0,.75f,3.2f),.03f,1.35f);LI(V(.2f,2.1f,4.35f),V(0,.0f,1.6f),.6f,.1f,34,3.5f,1);LI(V(0,2.2f,-.5f),V(0,.2f,2),-2,-3,2.6f,0,0);amb=.13f;}fogD=.04f;TM=14;}
 if(SC==51){NP1=cl(T/.82f,0,1);NP2=.26f*eo((T-.86f)/.45f);float u=ss(.8f,1.4f,T);cam(add(V(-.12f+HX*.1f,1.35f,-.55f),V(-.3f*u,-.35f*u,-.32f*u)),V(0,.05f*u,.02f),.05f,1.75f);LI(V(-.75f,1.0f,.8f),V(0,.02f,0),.8f,.5f,2.6f,.25f,1);LI(V(.8f,1.4f,-.9f),V(0,0,0),-2,-3,.25f,0,0);amb=.06f;fogD=.05f;TM=5;}
 if(SC==52){float a=T/.8f;int f=T<.72f?0:T<1.42f?1:2;float t=f==0?T/.72f:f==1?(T-.72f)/.7f:(T-1.42f)/.7f;float x=f==0?mix(.2f,1.5f,eo(t)):f==1?mix(.1f,-1.5f,eo(t)):mix(-.1f,.75f,eo(t));(void)a;
  kid(&K1,V(x,f*1.9f+.08f,.45f),f==1?1.5708f:-1.5708f);K1.k=1.0f;if(t<.85f)krun(&K1,T*15,.8f);else{K1.e[1]=V(.24f,.95f,.05f);K1.w[1]=V(.2f,1.15f,.12f);}
  NLUM[0]=.55f+.45f*ss(0,.1f,T);NLUM[1]=.16f+.84f*ss(.7f,.76f,T);NLUM[2]=.16f+.84f*ss(1.4f,1.46f,T);NLUM[3]=.3f;
  adult(V(-2.75f,.0f,.75f),-1.5708f,.98f,0,0);adult(V(-3.4f,.0f,.95f),-1.5708f,1.22f,0,0);AD[1].e[1]=V(.24f,1.16f,.06f);AD[1].w[1]=V(.22f,.98f,.24f);
  cam(V(.5f-.35f*T+HX*.5f,3.5f+HY*.5f,-11.6f+.55f*T),V(-.5f,3.75f,1),.0f,1.75f);
  LI(V(-9,7,7),V(-1,1,0),-2,-3,190,0,1);LI(V(.0f,4.0f,-9),V(0,3,1),-2,-3,14,0,0);LI(V(-.3f,1.4f,.6f),V(0,0,1),-2,-3,.7f*NLUM[0],.1f,0);LI(V(-.6f,3.3f,.6f),V(0,2,1),-2,-3,.7f*NLUM[1],.1f,0);LI(V(.6f,5.2f,.6f),V(0,4,1),-2,-3,.7f*NLUM[2],.1f,0);bgG=.09f;amb=.08f;fogD=.01f;TM=40;}
 if(SC==53){if(VAR==0){NP1=ss(.05f,1.0f,T);cam(V(.1f+HX*.15f,.42f+HY*.15f,-.95f+.12f*T),V(0,.72f,2.0f),.02f,1.3f);LI(V(-1.5f,2.3f,.2f),V(0,1.0f,2),-2,-3,.5f,0,0);amb=.05f;fogD=.05f;TM=6;}
  else{NP1=.75f*ss(.85f,1.5f,T);kid(&K1,V(.62f,0,3.9f),3.1416f);cam(V(.33f+HX*.05f,1.12f+HY*.05f,.42f),V(.17f,1.03f,1.3f),.02f,1.25f);FARZ=1.7f;LI(V(.7f,2.4f,6.9f),V(.2f,1.0f,1.0f),.7f,.4f,75,5,1);LI(V(1.3f,1.7f,.6f),V(.05f,1.05f,1.0f),-2,-3,2.6f,0,0);LI(V(1.4f,2.3f,5.2f),V(.05f,1.05f,1.0f),-2,-3,6,.5f,0);amb=.2f;fogD=.04f;TM=10;}}
}
static void flocon(float*im,float*dp,v3 c,v3 b,int n,float r,float I){for(int i=0;i<n;i++){float y=fmodf(hash(i*3+1)*2*b.y+8*b.y-T*(.55f+.5f*hash(i+9)),2*b.y)-b.y;v3 p=V(c.x+b.x*(2*hash(i*3+2)-1)+.15f*sinf(T*1.5f+i),c.y+y,c.z+b.z*(2*hash(i*3+3)-1));splat(im,dp,p,r*(.6f+.8f*hash(i+5)),I,1);}}
static void fx_n(float*im,float*dp){if(getenv("FOG0"))return;
 if(SC==40){flocon(im,dp,V(0,2.5f,9.0f),V(4,2.5f,.02f),0,.02f,.5f);dust(im,dp,V(0,2,3),3,160,.25f);for(int i=0;i<9;i++)splat(im,dp,V(0,.9f+i*.45f,6.3f-1.7f*(1-i/9.f)),.5f,.05f,1);}
 if(SC==43){if(VAR==1)for(int i=0;i<46;i++){float a=T+.35f;float an=hash(i+50)*6.28f,s=.5f+1.1f*hash(i+51),e=1-expf(-a*2.2f);v3 p=V(cosf(an)*s*e*.9f,.7f+(.5f+1.3f*hash(i+53))*e-.22f*a*a*.8f,2.4f-1.0f*e*hash(i+52)+.4f*sinf(an));float r=i*1.7f+T*(2+2*hash(i));quad(im,dp,p,V(.05f*cosf(r),.02f*sinf(r*1.3f),.05f*sinf(r)),V(-.012f*sinf(r),.014f,.012f*cosf(r)),.85f);}dust(im,dp,V(0,1.4f,2.5f),1.6f,160,.3f);}
 if(SC==45){v3 l=V(NP1-2.0f,NP2,21.5f);splat(im,dp,l,.12f,1.6f*(fmodf(T,1)<.12f),0);}
 if(SC==47){flocon(im,dp,VAR>=4?V(0,3,32):VAR==2?V(0,2,18):V(0,3,6),V(6,3.5f,VAR==2?4:9),420,.022f,.45f);if(VAR<3)for(int s=-1;s<2;s+=2){v3 h=add(VANP,V(s*.65f,.85f,-2.5f));splat(im,dp,h,.15f,2.6f,1);flare(im,dp,h,.5f,.22f,.004f);}}
 if(SC==52)flocon(im,dp,V(0,4,-1.5f),V(5,5,2.5f),320,.022f,.4f);
 if(SC==42||SC==46||SC>=48&&SC!=52)dust(im,dp,SC==51?V(0,.3f,0):V(0,1.6f,SC==49?3:SC==48||SC==44?-1:2),SC==51?.5f:1.6f,120,.22f);}
