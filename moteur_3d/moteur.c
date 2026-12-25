// Moteur 3D "silhouettes" : lumiere, fumee, reflets. Sort des images en luminance (la couleur est mise par rendu.py).
// Usage : ./moteur LARGEUR HAUTEUR IMAGE_DEBUT IMAGE_FIN PAS   (lance par rendu.py)
// Contient les 6 scenes de l'exemple Prison Break (SC 0 a 5). Voir MODE_EMPLOI.md pour en ajouter.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>
typedef struct{float x,y,z;}v3;
#define V(a,b,c) ((v3){a,b,c})
static inline v3 add(v3 a,v3 b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline v3 sub(v3 a,v3 b){return V(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline v3 mul(v3 a,float s){return V(a.x*s,a.y*s,a.z*s);}
static inline float dot(v3 a,v3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float len(v3 a){return sqrtf(dot(a,a));}
static inline v3 nrm(v3 a){return mul(a,1/(len(a)+1e-9f));}
static inline v3 crs(v3 a,v3 b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline v3 mix3(v3 a,v3 b,float t){return add(a,mul(sub(b,a),t));}
static inline float cl(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float mn(float a,float b){return a<b?a:b;}
static inline float mx(float a,float b){return a>b?a:b;}
static inline float mix(float a,float b,float t){return a+(b-a)*t;}
static inline float ss(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static inline float eo(float x){x=1-cl(x,0,1);return 1-x*x*x;}
static inline float smin(float a,float b,float k){float h=mx(k-fabsf(a-b),0)/k;return mn(a,b)-h*h*k*.25f;}
static inline float hash(unsigned n){n=(n<<13)^n;n=n*(n*n*15731u+789221u)+1376312589u;return (n&0x7fffffff)/2147483647.f;}
static inline float ell(v3 p,v3 c,v3 r){p=sub(p,c);v3 a=V(p.x/r.x,p.y/r.y,p.z/r.z),b=V(a.x/r.x,a.y/r.y,a.z/r.z);float k0=len(a),k1=len(b);return k0*(k0-1)/(k1+1e-6f);}
static inline float cap(v3 p,v3 a,v3 b,float ra,float rb){v3 pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba),0,1);return len(sub(pa,mul(ba,h)))-mix(ra,rb,h);}
static inline float box(v3 p,v3 c,v3 b,float r){p=sub(p,c);v3 q=V(fabsf(p.x)-b.x+r,fabsf(p.y)-b.y+r,fabsf(p.z)-b.z+r);
 return len(V(mx(q.x,0),mx(q.y,0),mx(q.z,0)))+mn(mx(q.x,mx(q.y,q.z)),0)-r;}
static inline float rep(float x,float s){return x-s*roundf(x/s);}

static int SC;static float T; // scene, local time
static float *plan,*rd2,*rp2,*title,*route;static int nroute;
static float tex(float*t,int W,int H,float x,float y){x=cl(x,0,W-1.01f);y=cl(y,0,H-1.01f);int i=x,j=y;float u=x-i,v=y-j;float*q=t+j*W+i;return (q[0]*(1-u)+q[1]*u)*(1-v)+(q[W]*(1-u)+q[W+1]*u)*v;}

// ---------- characters
typedef struct{v3 pos;float cy,sy;v3 e[2],w[2];float bow;int gun;float k,wa,wp;}Fig;static Fig F,F2;static int VAR,PLAN;static float EXPO=1,INK,RVM;
static v3 figW(const Fig*G,v3 l){float k=G->k>0?G->k:1;return add(G->pos,mul(V(l.x*G->cy-l.z*G->sy,l.y,l.x*G->sy+l.z*G->cy),k));}
static float fig(v3 p,const Fig*G){float k=G->k>0?G->k:1;
 p=mul(sub(p,G->pos),1/k);v3 q=V(p.x*G->cy+p.z*G->sy,p.y,-p.x*G->sy+p.z*G->cy);p=q;
 float b=cap(p,V(0,.3f,0),V(0,1.9f,0),.55f,.6f);if(b>.12f)return b*k;
 float d;
 {// jacket
  float y=p.y,r=y>1.12f?mix(.158f,.2f,ss(1.12f,1.38f,y)):mix(.182f,.158f,ss(.8f,1.12f,y));
  float l=sqrtf(p.x*p.x+p.z*p.z*2.6f);d=mx((l-r)*.72f,fabsf(y-1.1f)-.31f);}
 float ax=fabsf(p.x);v3 m=V(ax,p.y,p.z);d=smin(d,ell(p,V(0,1.37f,0),V(.17f,.13f,.085f)),.06f);
 d=smin(d,cap(m,V(.0f,1.5f,0),V(.175f,1.425f,0),.05f,.062f),.07f);
 if(G->wa>0){float ph=G->wp+(p.x>0?0:3.14159f),a=G->wa*sinf(ph),bd=G->wa*1.1f*mx(0,sinf(ph+1.3f)),a2=a-bd;
  v3 hp=V(.085f,.9f,0),kn=add(hp,V(.02f,-.4f*cosf(a),.4f*sinf(a))),an=add(kn,V(.015f,-.4f*cosf(a2),.4f*sinf(a2)));
  d=smin(d,cap(m,hp,kn,.092f,.07f),.04f);d=mn(d,cap(m,kn,an,.069f,.058f));d=smin(d,cap(m,add(an,V(0,-.05f,-.04f)),add(an,V(.045f,-.06f,.15f)),.052f,.047f),.03f);}
 else{ d=smin(d,cap(m,V(.085f,.9f,0),V(.105f,.5f,.01f),.092f,.07f),.04f);
 d=mn(d,cap(m,V(.105f,.5f,.01f),V(.12f,.1f,-.01f),.069f,.058f));
 d=smin(d,cap(m,V(.12f,.05f,-.05f),V(.165f,.04f,.14f),.052f,.047f),.03f);}
 for(int s=0;s<2;s++){float g=s?1:-1;v3 sh=V(g*.185f,1.41f,0);
  d=smin(d,cap(p,sh,G->e[s],.066f,.052f),.04f);d=smin(d,cap(p,G->e[s],G->w[s],.051f,.036f),.02f);
  v3 h=nrm(sub(G->w[s],G->e[s])),c=add(G->w[s],mul(h,.06f));
  d=smin(d,cap(p,G->w[s],add(c,mul(h,.03f)),.026f,.036f),.015f);if(!(s&&G->gun))for(int k=0;k<4;k++)d=smin(d,cap(p,add(c,V((k-1.5f)*.017f,0,0)),add(add(c,mul(h,.115f-.008f*fabsf(k-1.4f))),V((k-1.5f)*.026f,0,0)),.012f,.009f),.008f);
  d=smin(d,cap(p,c,add(c,add(mul(h,.05f),V(-g*.035f,0,0))),.016f,.012f),.012f);
  if(s==1&&G->gun){v3 a=add(c,mul(h,.03f));
   d=mn(d,cap(p,a,add(a,V(-.02f,.03f,0)),.02f,.02f));
   d=mn(d,box(p,add(a,V(-.015f,.11f,0)),V(.017f,.1f,.013f),.004f));
   d=mn(d,box(p,add(a,V(.03f,.02f,0)),V(.05f,.02f,.012f),.005f));}}
 float bz=G->bow;
 d=smin(d,cap(p,V(0,1.46f,0),V(0,1.58f,bz*.5f),.056f,.053f),.05f);
 float hd=ell(p,V(0,1.7f,.0f+bz),V(.077f,.103f,.095f));hd=smin(hd,ell(p,V(0,1.635f,.022f+bz),V(.056f,.066f,.07f)),.04f);
 hd=smin(hd,ell(m,V(.08f,1.675f,bz),V(.012f,.03f,.018f)),.01f);
 return smin(d,hd,.025f)*k;
}
#define person(p) fig(p,&F)
static float backside(v3 p){
 float ax=sqrtf(p.x*p.x+1e-5f);v3 m=V(ax,p.y,p.z);
 float d=ell(p,V(0,1.27f,.01f),V(.17f,.22f,.105f));
 d=smin(d,ell(p,V(0,1.0f,.005f),V(.14f,.22f,.092f)),.08f);
 d=smin(d,ell(m,V(.105f,1.23f,-.01f),V(.088f,.17f,.08f)),.05f);
 d=smin(d,cap(m,V(.0f,1.53f,-.015f),V(.175f,1.43f,-.01f),.05f,.052f),.06f);
 d=smin(d,ell(m,V(.214f,1.385f,0),V(.076f,.09f,.08f)),.04f);
 d=smin(d,ell(m,V(.092f,1.335f,-.066f),V(.056f,.085f,.034f)),.06f);d=smin(d,cap(m,V(.05f,1.27f,-.082f),V(.15f,1.4f,-.062f),.016f,.02f),.05f);
 d=smin(d,cap(m,V(.036f,.92f,-.066f),V(.034f,1.28f,-.078f),.03f,.024f),.03f);
 d=smin(d,cap(m,V(.225f,1.37f,0),V(.292f,1.1f,.01f),.068f,.05f),.04f);
 d=smin(d,ell(m,V(.266f,1.24f,-.02f),V(.056f,.105f,.06f)),.03f);
 d=smin(d,cap(m,V(.29f,1.1f,.01f),V(.31f,.85f,.06f),.046f,.032f),.03f);
 float g=cap(p,V(0,.9f,-.118f),V(0,1.5f,-.125f),.016f,.014f);d=-smin(-d,g,.035f);
 d=smin(d,cap(p,V(0,1.46f,0),V(0,1.6f,.02f),.06f,.057f),.05f);
 float hd=ell(p,V(0,1.715f,.03f),V(.078f,.105f,.098f));hd=smin(hd,ell(p,V(0,1.65f,.03f),V(.06f,.06f,.07f)),.04f);
 hd=smin(hd,ell(m,V(.082f,1.685f,.03f),V(.011f,.032f,.02f)),.01f);
 d=smin(d,hd,.02f);
 {float l=sqrtf(p.x*p.x+p.z*p.z*2.1f);d=mn(d,mx((l-.168f)*.8f,p.y-.955f));d=mn(d,mx((l-.174f)*.8f,fabsf(p.y-.938f)-.02f));}return d;
}
// ---------- world
static float map_parloir(v3 p,int*mm),map_tribunal(v3 p,int*mm),map_coursives(v3 p,int*mm),map_cellule(v3 p,int*mm),map_tribunal2(v3 p,int*mm),map_m(v3 p,int*mm);
static v3 GPOS;static float GROT;static int GON,PSC;
static float gateX,wallH,titleZ;
static int M; // material written by mapm
#define U(e,id) {float q_=(e);if(q_<d){d=q_;if(mm)*mm=id;}}
static float map_(v3 p,int*mm){
 float d=1e9f;
 if(SC==0){
  U(p.y,1);U(5.6f-p.y,2);U(3.9f-fabsf(p.x),2);
  {float z=rep(p.z-1.0f,2.7f),x=fabsf(p.x)-2.05f;if(p.z>9.5f)z=p.z-9.1f;float l=sqrtf(x*x+z*z);
   U(mx(l-.27f-.012f*cosf(atan2f(z,x)*14),p.y-6)*.9f,2);U(box(V(x,p.y,z),V(0,.15f,0),V(.38f,.15f,.38f),.03f),2);U(box(V(x,p.y,z),V(0,4.3f,0),V(.42f,.2f,.42f),.04f),2);}
  {float w=fabsf(p.z-11)-.15f,ox=fabsf(p.x),oy=p.y;float o=oy>3.5f?sqrtf(ox*ox+(oy-3.5f)*(oy-3.5f))-1.85f:mx(ox-1.85f,.5f-oy);
   U(mx(w,-o),2);U(mx(mx(fabsf(p.z-11)-.05f,mn(fabsf(rep(p.x,.62f))-.035f,fabsf(rep(p.y,.7f))-.035f)),o),2);}
  U(person(p),3);
  if(VAR==1&&GON){v3 q=sub(p,GPOS);float c=cosf(GROT),sn=sinf(GROT);q=V(q.x*c+q.y*sn,-q.x*sn+q.y*c,q.z);U(mn(box(q,V(0,.1f,0),V(.017f,.1f,.013f),.004f),box(q,V(.035f,.0f,0),V(.05f,.02f,.012f),.005f)),4);}
 }else if(SC==1){
  U(p.y,1);
  {float x=fabsf(p.x)-1.75f,z=p.z+1.1f;U(box(V(x,p.y,z),V(.5f,2,0),V(.5f,2.6f,.22f),.02f),2);U(box(p,V(0,3.35f,-1.1f),V(3,.35f,.25f),.02f),2);}
  for(int s=0;s<2;s++){float g=s?1:-1;v3 q=sub(p,V(g*1.75f,0,6.6f));float a=g*.28f,c=cosf(a),n=sinf(a);q=V(q.x*c+q.z*n,q.y,-q.x*n+q.z*c);
   float b=box(q,V(0,.8f,1.2f),V(1.05f,.9f,2.4f),.1f);if(b>.4f){U(b,2);}else{
   U(smin(box(q,V(0,.62f,1.1f),V(.9f,.32f,2.2f),.16f),box(q,V(0,1.08f,1.6f),V(.68f,.32f,1.1f),.22f),.12f),4);
   U(box(q,V(0,1.47f,1.5f),V(.5f,.07f,.12f),.04f),5+s);U(cap(q,V(-.75f,.3f,-.2f),V(-.6f,.3f,-.2f),.3f,.3f),2);U(cap(q,V(.75f,.3f,-.2f),V(.6f,.3f,-.2f),.3f,.3f),2);}}
  U(person(p),3);
 }else if(SC==2){
  float room=mn(mn(p.y,2.75f-p.y),1.35f-fabsf(p.x));if(p.z<0)room=mn(mn(p.y,3.4f-p.y),3.4f-fabsf(p.x));if(p.z>3.0f){float c=mn(2.75f-p.y,1.35f-fabsf(p.x));room=mn(p.y,mx(c,p.z-3.05f));}
  U(p.y,1);U(room,2);
  {float f=mx(fabsf(p.z)-.1f,-mx(fabsf(p.x)-1.2f,p.y-2.5f));U(f,2);}
  {float o=mx(fabsf(p.x)-.42f,fabsf(p.y-2.12f)-.3f);U(mx(fabsf(p.z-3.1f)-.14f,-o),2);
   float b=sqrtf(rep(p.x-.1f,.2f)*rep(p.x-.1f,.2f)+(p.z-3.1f)*(p.z-3.1f))-.018f;U(mx(b,fabsf(p.y-2.12f)-.31f),2);}
  U(box(p,V(-1.02f,.5f,2.0f),V(.33f,.05f,.95f),.03f),2);U(box(p,V(-1.02f,1.45f,2.0f),V(.33f,.05f,.95f),.03f),2);U(cap(p,V(-.7f,0,1.08f),V(-.7f,1.6f,1.08f),.02f,.02f),2);
  U(box(p,V(.98f,.75f,2.75f),V(.22f,.1f,.2f),.05f),2);
  {float x=p.x-gateX,z=p.z+.16f;float rx=rep(x,.155f);float b=sqrtf(rx*rx+z*z)-.0165f;b=mx(b,fabsf(x)-1.22f);
   U(mx(b,p.y-2.5f),4);U(box(V(x,p.y,z),V(0,1.12f,0),V(1.24f,.035f,.022f),.005f),4);U(box(V(x,p.y,z),V(0,2.35f,0),V(1.24f,.035f,.022f),.005f),4);
   U(box(V(x,p.y,z),V(0,.12f,0),V(1.24f,.035f,.022f),.005f),4);U(box(V(x,p.y,z),V(-1.05f,1.12f,-.03f),V(.1f,.13f,.05f),.01f),4);}
  U(person(p),3);if(VAR==1)U(fig(p,&F2),3);
 }else if(SC==3){U(backside(p),6);U(mx(3.2f-p.z,.5f),2);
 }else if(SC==4){
  U(p.y,7);
  if(p.y<wallH+.6f){float s=tex(plan,680,1040,(p.x+6.8f)*50,(10.4f-p.z)*50)/50;float o=mx(fabsf(p.x)-6.75f,fabsf(p.z)-10.35f);s=mx(s,o);
   float dy=p.y-wallH;float e=(s>0&&dy>0)?sqrtf(s*s+dy*dy):mx(s,dy);U(e*.9f,8);}
  else U(p.y-wallH,8);
  if(VAR==3)U(fig(p,&F),3);
 }else if(SC>=10){d=SC==10?map_parloir(p,mm):SC==11?map_tribunal(p,mm):SC==12?map_coursives(p,mm):SC==13?map_cellule(p,mm):SC==14?map_tribunal2(p,mm):map_m(p,mm);
 }else{
  U(p.y,1);
  float X=(p.x+1.02f)*490,Y=(2.36f-p.y)*490;float o=mx(fabsf(p.x)-1.0f,mx(p.y-2.36f,.3f-p.y));
  float s;if(o>.05f)s=o;else s=tex(title,1000,1000,X,Y)/490;
  float z=fabsf(p.z-titleZ)-.16f;float e=(s>0&&z>0)?sqrtf(s*s+z*z):mx(s,z);U(e*.9f,9);
 }
 return d;
}
static inline float map(v3 p){return map_(p,0);}
static float alb_cellule(v3 p,v3 n,int m,float al),alb_tribunal2(v3 p,v3 n,int m,float al),alb_m(v3 p,v3 n,int m,float al),emis_m(v3 p,v3 r,int m),paint_m(v3 p);static float*RMK,*DPB;
static float FARZ,NEARZ;  // flou de premier plan : tout ce qui est plus pres que NEARZ (0 = pas de flou)
// ---------- lights
typedef struct{v3 p,d;float cosi,coso,I,fogI;int sh;}Li;static Li L[6];static int nL;static float amb,fogD,phg;
static float shadow(v3 p,v3 l,float dist,int n,float k){float r=1,t=.03f;for(int i=0;i<n&&t<dist;i++){float h=map(add(p,mul(l,t)));if(h<.0015f)return 0;r=mn(r,k*h/t);t+=cl(h,.02f,1.5f);}return cl(r,0,1);}
static float hard(v3 p,v3 l,float dist){float t=.06f;for(int i=0;i<26&&t<dist;i++){float h=map(add(p,mul(l,t)));if(h<.006f)return 0;t+=mx(h,.05f);}return 1;}
static inline float spot(const Li*l,v3 toL){float c=-dot(toL,l->d);return ss(l->coso,l->cosi,c);}
static inline float phase(float c){float g=phg;return (1-g*g)/powf(1+g*g-2*g*c,1.5f)*.25f;}
static v3 normal(v3 p,float e){float a=map(add(p,V(e,-e,-e))),b=map(add(p,V(-e,-e,e))),c=map(add(p,V(-e,e,-e))),d=map(add(p,V(e,e,e)));
 return nrm(V(a-b-c+d,-a-b+c+d,-a+b-c+d));}
static float march(v3 o,v3 r,float tm,int n){float t=.02f;for(int i=0;i<n;i++){float h=map(add(o,mul(r,t)));if(h<.0006f*t+.0004f)return t;t+=h*.95f;if(t>tm)return tm;}return t;}
static float tatt,cop[2],routeP,edgeG,bgG;
static float shade(v3 p,v3 r,float t,int refl);
static float emis(v3 p,v3 r,int m){
 if(SC>=15)return emis_m(p,r,m);
 if(m==5)return cop[0]*2.5f;if(m==6&&p.z<-.01f){float X=(p.x+.17f)*2000,Y=(1.5f-p.y)*2000;if(X<4||Y<4||X>676||Y>1036)return 0;
  float s=tex(plan,680,1040,X,Y);float rv=RVM>0?Y/1040*.97f+.03f*fabsf(X-340)/340:fabsf(X-340)/340*.45f+fabsf(Y-430)/600*.6f;float k=ss(rv-.02f,rv+.08f,tatt*1.25f);float fr=ss(.12f,0,fabsf(tatt*1.25f-rv-.02f));
  return k*(ss(1.5f,-1.5f,s)*(1.25f+2.2f*fr)+.12f*expf(-mx(s,0)*.09f));}
 return 0;}
static float shade(v3 p,v3 r,float t,int refl){
 int m=0;map_(p,&m);float e=emis(p,r,m);if(m==5||m==6+0&&SC==1)return m==5?cop[0]*3:cop[1]*3;
 v3 n=normal(p,mx(.0007f,.0008f*t));
 float al=.35f,sp=.25f,gl=24;
 if(m==1){al=SC==13?.16f:.10f;sp=(SC==13||SC==16||SC==18)?.1f:SC==17?.02f:SC>=15?.12f:.5f;gl=SC==13?10:60;}if(m==2){al=.30f;sp=.08f;gl=10;}if(m==3){al=SC>=13?.004f:.05f;sp=SC==14||SC>=15?.008f:SC>=13?.035f:.22f;gl=14;}if(m==4){al=.08f;sp=.9f;gl=50;}
 if(m==6){al=.16f;sp=.3f;gl=18;}if(m==6&&p.y<.96f){al=.05f;sp=.2f;gl=12;}if(m==6&&(p.y>1.7f||(p.z<.02f&&p.y>1.655f))&&fabsf(p.x)<.074f){al=.07f;sp=.07f;gl=8;}if(m==7){al=.16f;sp=.2f;gl=20;}if(m==11){al=.2f;sp=SC>=15?.05f:.25f;gl=30;}if(m==12){al=.3f;sp=.03f;gl=6;}if(m==13){al=.7f;sp=.1f;gl=10;}if(m==8){al=.42f;sp=.15f;gl=12;}if(m==9){al=.34f;sp=.8f;gl=30;}if(m==15){sp=.05f;gl=8;}if(m==16){sp=.35f;gl=40;}if(m>=30&&SC>=40){sp=m==31?.55f:.04f;gl=m==31?40:8;}
 if(m==6&&INK>0&&p.z<-.01f){float X=(p.x+.17f)*2000,Y=(1.5f-p.y)*2000;if(X>4&&Y>4&&X<676&&Y<1036)al*=1-INK*ss(1.5f,-1.5f,tex(plan,680,1040,X,Y));}
 if(SC==13)al=alb_cellule(p,n,m,al);if(SC==14)al=alb_tribunal2(p,n,m,al);if(SC>=15)al=alb_m(p,n,m,al);
 if(m==2&&(SC==2||SC==13)){float br=mn(fabsf(rep(p.y,.21f)),fabsf(rep((fabsf(n.x)>.5f?p.z:p.x)+(((int)floorf(p.y/.21f+.5f))&1?.2f:0),.4f)));al*=.55f+.45f*ss(.004f,.014f,br);}
 if(m==1&&SC!=17&&SC!=33&&SC<40){float a=rep(p.x,.9f),b=rep(p.z,.9f);float g=mn(fabsf(a),fabsf(b));al*=.5f+.5f*ss(.004f,.015f,g);}
 if(SC==49&&VAR==0&&m!=2&&m<30&&p.z>3.2f&&(p.y>2.0f)&&(m==3||fabsf(p.x)<.64f||(p.y<2.66f&&fabsf(p.x)<1.2f))){al=.004f;sp=0;}
 float ndv=mx(0,-dot(n,r)),c=0;float fr=powf(1-ndv,4);
 for(int i=0;i<nL;i++){v3 l=sub(L[i].p,p);float D=len(l);l=mul(l,1/D);float s=spot(&L[i],l);if(s<=0||L[i].I<=0)continue;float nl=dot(n,l);
  float a=L[i].I*s/(D*D);if(a<.0008f)continue;
  float wrap=m==6?mx(0,(nl+.15f)/1.15f):mx(0,nl);if(wrap<=0&&fr<.02f)continue;
  float vis=L[i].sh&&!refl?shadow(add(p,mul(n,.004f)),l,D,SC>=15?72:34,SC>=15?400:18):1;
  v3 h=nrm(sub(l,r));float spc=powf(mx(0,dot(n,h)),gl)*sp*(gl*.12f)*(nl>0);
  c+=a*vis*(al*wrap+spc+fr*sp*.9f*(nl>-.2f));}
 c+=amb*al*(.5f+.5f*n.y);
 if(m==7){float X=(p.x+6.8f)*50,Y=(10.4f-p.z)*50;float in=mx(fabsf(p.x)-6.8f,fabsf(p.z)-10.4f)<0;
  float R=tex(rd2,680,1040,X,Y),q=tex(rp2,680,1040,X,Y);e+=in*(q<routeP)*(ss(5.5f,3,R)*2.4f+.35f*expf(-R*.09f));
  float gx=mn(fabsf(rep(p.x,.5f)),fabsf(rep(p.z,.5f)));e+=.05f*ss(.02f,.0f,gx)*expf(-len(V(p.x,0,p.z))*.08f);
  float s=tex(plan,680,1040,X,Y);if(in)e+=.10f*edgeG*expf(-mx(s,0)*.12f);}
 if(m==8){if(n.y>.6f)e+=edgeG;}
 return c+e;
}
// ---------- camera & image
static int W,H;static v3 ro,cu,cv,cw;static float fo;
static v3 ray(float x,float y){float u=(2*x-W)/H,v=(H-2*y)/H;return nrm(add(add(mul(cu,u),mul(cv,v)),mul(cw,fo)));}
static void cam(v3 o,v3 ta,float roll,float f){ro=o;fo=f;cw=nrm(sub(ta,o));v3 up=V(sinf(roll),cosf(roll),0);if(fabsf(cw.y)>.995f)up=V(0,0,1);cu=nrm(crs(up,cw));cv=crs(cw,cu);}
static int proj(v3 p,float*x,float*y,float*z){v3 q=sub(p,ro);*z=dot(q,cw);if(*z<.05f)return 0;*x=(dot(q,cu)/ *z*fo*H+W)*.5f;*y=(H-dot(q,cv)/ *z*fo*H)*.5f;return 1;}
static float TM=26;
static float bg_b(v3 r);static float bg(v3 r){return SC>=60?bg_b(r):bgG;}
static float pixel(float x,float y,float*dz){v3 r=ray(x,y);float t=march(ro,r,TM,120);*dz=t;int rk=RMK&&dz>=DPB&&dz<DPB+W*H;if(rk)RMK[dz-DPB]=0;if(t>=TM)return bg(r);
 v3 p=add(ro,mul(r,t));if(rk&&SC>=15)RMK[dz-DPB]=paint_m(p)*expf(-t*fogD*.45f);float c=shade(p,r,t,0);int m=0;map_(p,&m);
 if((m==1&&SC!=13&&SC!=16&&SC!=18&&SC!=15&&SC!=17&&SC<19)||m==7&&0){v3 n=V(0,1,0);v3 rr=V(r.x,-r.y,r.z);rr.x+=.010f*sinf(p.z*31+2*sinf(p.x*9+p.z*5))+.006f*sinf(p.x*23-p.z*57);rr.y+=.008f*sinf(p.z*43+p.x*11);rr=nrm(rr);v3 q=V(p.x,.004f,p.z);float t2=march(q,rr,TM,50);
  float R=t2>=TM?bg(rr):shade(add(q,mul(rr,t2)),rr,t2,1);float gl=0;for(int i=0;i<nL;i++){v3 l=sub(L[i].p,q);float D=len(l);l=mul(l,1/D);gl+=L[i].fogI*spot(&L[i],l)*powf(mx(0,dot(l,rr)),70)*.35f/(1+D*D*.05f)*(D<t2+1);}
  float fr=.18f+.75f*powf(1-mx(0,-r.y),5);c+=fr*(mn(R,2)+gl*.12f);}
 return c*expf(-t*fogD*.45f);}
static float vol(float x,float y,float tm,int seed){v3 r=ray(x,y);float N=22,j=hash(seed),a=0;if(tm>16)tm=16;float dt=tm/N;
 for(int i=0;i<N;i++){float t=(i+j)*dt;v3 p=add(ro,mul(r,t));float den=fogD*(.75f+.25f*sinf(p.x*2.1f+T*.9f+sinf(p.y*2.7f+p.z))*sinf(p.z*1.7f-T*.6f+p.y*1.3f));float s=0;
  for(int k=0;k<nL;k++){if(L[k].fogI<=0)continue;v3 l=sub(L[k].p,p);float D=len(l);l=mul(l,1/D);float c=spot(&L[k],l);if(c<.004f)continue;
   float b=L[k].fogI*c/(D*D+.15f)*phase(dot(r,l));if(b*den*dt<2e-5f)continue;if(L[k].sh)b*=hard(p,l,D);s+=b;}
  a+=s*den*dt*expf(-t*fogD*.5f);}
 return a;}
static void splat(float*im,float*dp,v3 p,float rad,float I,int occ){float x,y,z;if(!proj(p,&x,&y,&z))return;float R=rad*fo*H*.5f/z;if(R<.7f){I*=R*R/.49f;R=.7f;}if(R>H*.5f)R=H*.5f;
 int a=x-R*2.5f,b=x+R*2.5f+1,c=y-R*2.5f,d=y+R*2.5f+1;for(int j=c<0?0:c;j<=d&&j<H;j++)for(int i=a<0?0:a;i<=b&&i<W;i++){if(occ&&dp[j*W+i]<z-.02f)continue;float q=((i-x)*(i-x)+(j-y)*(j-y))/(R*R);im[j*W+i]+=I*expf(-q*1.2f);}}
static float seen(float*dp,v3 p){float x,y,z;if(!proj(p,&x,&y,&z))return 0;int n=0,k=0;for(int j=-6;j<=6;j+=3)for(int i=-6;i<=6;i+=3){int a=x+i,b=y+j;k++;if(a>=0&&b>=0&&a<W&&b<H&&dp[b*W+a]>z-.45f)n++;}return (float)n/k;}
static void flare(float*im,float*dp,v3 p,float I,float wx,float wy){float x,y,z;if(!proj(p,&x,&y,&z))return;I*=seen(dp,p);if(I<.01f)return;wx*=W;wy*=H;
 for(int j=0;j<H;j++){float v=(j-y)/wy;if(fabsf(v)>3)continue;float ev=expf(-v*v);for(int i=0;i<W;i++){float u=fabsf(i-x)/wx;im[j*W+i]+=I*ev*expf(-u*1.8f);}}}
static void quad(float*im,float*dp,v3 c,v3 a,v3 b,float I){float X[4],Y[4],z;v3 q[4]={add(add(c,a),b),add(sub(c,a),b),sub(sub(c,a),b),sub(add(c,a),b)};for(int i=0;i<4;i++)if(!proj(q[i],X+i,Y+i,&z))return;
 float x0=1e9,x1=-1e9,y0=1e9,y1=-1e9;for(int i=0;i<4;i++){x0=mn(x0,X[i]);x1=mx(x1,X[i]);y0=mn(y0,Y[i]);y1=mx(y1,Y[i]);}
 for(int j=mx(0,y0);j<=y1&&j<H;j++)for(int i=mx(0,x0);i<=x1&&i<W;i++){if(dp[j*W+i]<z)continue;int s=0;for(int k=0;k<4;k++){int l=(k+1)&3;s+=((X[l]-X[k])*(j-Y[k])-(Y[l]-Y[k])*(i-X[k]))>0;}if(s==0||s==4)im[j*W+i]=im[j*W+i]*.12f+I;}}

static const float ST[7]={0,2.4f,4.5f,6.2f,8.5f,11.1f,13.4f};
static float hit(float t,float t0,float k){return t<t0?0:expf(-(t-t0)*k);}
static void arms(int s,v3 e,v3 w){F.e[s]=e;F.w[s]=w;}
static v3 GUN;static float FL;
static void setup_parloir(float),setup_tribunal(float),setup_coursives(float),setup_cellule(float),setup_tribunal2(float),setup_m(float),setup_sc0b(float),setup_sc1b(float),setup_sc2b(float),setup_sc3b(float),setup_sc4b(float);
static void fx_plan(float*im,float*dp,int f);
static float TSC=1;  // vitesse du temps en mode plan (variable TSCALE : 0.7 = ralenti)
static float TOFF=0;static void setup(float t){
 if(PLAN){SC=PSC;T=t*TSC+TOFF;}else{SC=0;while(SC<5&&t>=ST[SC+1]-1e-4f)SC++;T=t-ST[SC];}nL=0;NEARZ=0;FARZ=0;EXPO=1;INK=0;RVM=0;GON=0;amb=.02f;fogD=.09f;phg=.55f;bgG=0;TM=26;cop[0]=cop[1]=0;
 memset(&F,0,sizeof F);F.cy=1;memset(&F2,0,sizeof F2);F2.cy=1;
 arms(0,V(-.25f,1.13f,-.02f),V(-.26f,.88f,.06f));arms(1,V(.25f,1.13f,-.02f),V(.26f,.88f,.06f));
 float hx=.012f*sinf(t*7.3f)+.008f*sinf(t*13.1f),hy=.010f*sinf(t*8.9f+1)+.007f*sinf(t*15.7f);
#define LI(P,TA,ci,co,i,fi,s) {v3 p_=P;L[nL++]=(Li){p_,nrm(sub(TA,p_)),ci,co,i,fi,s};}
 if(SC>=10){if(SC==10)setup_parloir(T);else if(SC==11)setup_tribunal(T);else if(SC==12)setup_coursives(T);else if(SC==13)setup_cellule(T);else if(SC==14)setup_tribunal2(T);else setup_m(T);}
 else if(SC==0&&VAR==1)setup_sc0b(T);else if(SC==1&&VAR==1)setup_sc1b(T);else if(SC==2&&VAR==1)setup_sc2b(T);else if(SC==3&&VAR>=1)setup_sc3b(T);else if(SC==4&&VAR>=1)setup_sc4b(T);
 else if(SC==0){
  float g=eo(T/.28f);arms(1,mix3(V(.27f,1.16f,.03f),V(.30f,1.62f,.03f),g),mix3(V(.24f,1.0f,.2f),V(.25f,1.9f,.02f),g));F.gun=1;float a=.35f;F.cy=cosf(a);F.sy=sinf(a);
  v3 h=nrm(sub(F.w[1],F.e[1])),q=add(add(F.w[1],mul(h,.09f)),V(-.015f,.23f,0));GUN=V(q.x*F.cy-q.z*F.sy,q.y,q.x*F.sy+q.z*F.cy);
  FL=hit(T,.36f,16)+hit(T,.98f,16);float k=hit(T,.36f,9)+hit(T,.98f,9);
  float m=eo(T/1.3f);v3 o=mix3(V(1.7f,.22f,-4.6f),V(-.62f,.34f,-3.1f),m);o.z+=.35f*ss(1.0f,2.4f,T);o.x+=hx+k*.05f*sinf(T*90);o.y+=hy+k*.05f*cosf(T*77);
  cam(o,V(.05f+hx,mix(1.0f,1.30f,m),0),.10f*(1-m)-.03f+k*.02f*sinf(T*60),1.55f);
  LI(V(1.3f,6.2f,19),V(0,1.7f,-1),.97f,.90f,430,560,1);
  LI(GUN,V(GUN.x,GUN.y+1,GUN.z),-2,-3,8*FL,1.6f*FL,0);amb=.05f;fogD=.075f;bgG=1.5f;
 }else if(SC==1){
  float g=ss(.35f,1.0f,T);F.pos=V(0,0,.2f);arms(0,mix3(V(-.27f,1.13f,-.02f),V(-.40f,1.52f,.02f),g),mix3(V(-.28f,.88f,.06f),V(-.33f,1.80f,.0f),g));arms(1,mix3(V(.27f,1.13f,-.02f),V(.40f,1.50f,.02f),g),mix3(V(.28f,.88f,.06f),V(.34f,1.78f,.0f),g));
  float m=eo(T/2.1f);cam(V(.18f*(1-m)+hx,.42f+hy,mix(-4.9f,-3.1f,m)),V(0,mix(1.0f,1.2f,m),0),.02f*sinf(T*2),1.5f);
  float on=ss(0,.12f,T);LI(V(-1.15f,.72f,4.0f),V(0,1.1f,-1),.86f,.6f,20*on,8.5f*on,1);LI(V(1.15f,.72f,4.0f),V(0,1.1f,-1),.86f,.6f,20*on,8.5f*on,1);
  float b=sinf(T*17);cop[0]=ss(-.1f,.4f,b)*1.0f+.05f;cop[1]=ss(-.1f,.4f,-b)+.05f;
  LI(V(-1.75f,1.75f,7.6f),V(0,1,-3),-2,-3,20*cop[0],3.2f*cop[0],0);LI(V(1.75f,1.75f,7.6f),V(0,1,-3),-2,-3,20*cop[1],3.2f*cop[1],0);
  fogD=.12f;amb=.03f;bgG=.05f;
 }else if(SC==2){
  F.pos=V(.0f,0,1.15f);F.cy=-1;F.sy=0;F.bow=.035f*(1-ss(.75f,1.2f,T));float Ts=T-(VAR==2?.95f:0);float c=cl(Ts/.42f,0,1);gateX=2.6f*(1-c*c*c);if(Ts>.42f)gateX=.02f*expf(-(Ts-.42f)*9)*sinf((Ts-.42f)*60);
  float k=hit(Ts,.42f,8);cam(V(-.35f+.12f*T+hx+k*.05f*sinf(T*85),1.15f+hy+k*.04f*cosf(T*70),mix(-1.5f,-2.05f,eo(T/1.7f))),V(.03f,1.38f,1.2f),.03f*k*sinf(T*50),1.4f);
  LI(V(.75f,4.7f,8.6f),V(.0f,1.25f,1.0f),.985f,.95f,520,620,1);LI(V(-1.9f,2.6f,-2.9f),V(0,1.2f,.4f),.6f,.2f,3.4f,.0f,1);fogD=.13f;amb=.05f;bgG=1.3f;TM=12;
 }else if(SC==3){
  float m=ss(0,2.3f,T);tatt=cl((T-.25f)/1.35f,0,1);v3 o=mix3(V(.62f,1.32f,-1.45f),V(0,1.243f,-.95f),eo(T/1.5f));o.z+=.52f*ss(1.55f,2.3f,T);o.x+=hx*.4f;o.y+=hy*.4f;
  cam(o,mix3(V(0,1.36f,0),V(0,1.24f,0),m),-.05f*(1-m),1.6f);
  LI(V(1.5f,2.3f,1.1f),V(0,1.3f,0),.5f,.2f,5.5f,5,1);LI(V(-1.7f,1.9f,.75f),V(0,1.3f,0),.5f,.2f,4.5f,4,1);LI(V(-1.5f,2.1f,-.75f),V(0,1.2f,0),.6f,.2f,2.6f*(1-.6f*ss(1.5f,2.3f,T)),0,1);
  fogD=.10f;amb=.02f;TM=6;bgG=.0f;
 }else if(SC==4){
  wallH=.02f+.95f*eo((T-.2f)/1.0f);edgeG=mix(1.35f,.5f,ss(.1f,1.2f,T));routeP=ss(.55f,2.35f,T);
  int i=cl(routeP,0,.999f)*nroute;v3 hd=V(route[1+2*i]/50-6.8f,.25f,10.4f-route[2+2*i]/50);
  float m=ss(0,1.35f,T);float an=mix(0,.75f,m)+.12f*T;float el=mix(1.569f,.62f,m),ds=mix(17.5f,10.5f,ss(0,2.5f,T));v3 ta=mix3(V(0,0,0),V(hd.x*.9f,0,hd.z*.9f),m);
  cam(add(ta,V(ds*cosf(el)*sinf(-an)+hx,ds*sinf(el),-ds*cosf(el)*cosf(an))),ta,.06f*m,1.65f);
  LI(V(-9,9.5f,9),V(6*sinf(T*1.5f-1.2f),0,-2+2*T),.955f,.90f,420*m,330*m,1);LI(hd,V(hd.x,-1,hd.z),-2,-3,2.6f*(routeP>0),1.6f,0);
  LI(V(10,12,6),V(0,0,0),.6f,.3f,75*m,0,1);
  fogD=.035f;amb=.02f;TM=40;bgG=0;
 }else{
  float z=cl(T/.22f,0,1);titleZ=mix(-3.2f,0,z*z);float k=hit(T,.22f,7);
  cam(V(.25f*sinf(T*.8f-.7f)+hx*.6f+k*.06f*sinf(T*90),.95f+hy*.6f+k*.06f*cosf(T*74),-4.15f+.22f*T),V(0,1.32f,0),.02f*k*sinf(T*55),1.52f);
  LI(V(1.6f*sinf(T*.9f-1.0f),1.9f,5.2f),V(0,1.3f,-1),.75f,.3f,40,17,1);LI(V(-2.2f,1.9f,-3.6f),V(.1f,1.1f,0),.7f,.3f,46,0,1);fogD=.12f;amb=.03f;bgG=.02f;
 }
}
static void frame(int f,float*im,float*dp){
 setup(f/30.f);int qw=W/4+1,qh=H/4+1;float*vq=malloc(qw*qh*4),*vd=malloc(qw*qh*4),*vb=malloc(qw*qh*4);
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)im[y*W+x]=pixel(x+.5f,y+.5f,dp+y*W+x);
 float*o=malloc(W*H*4);memcpy(o,im,W*H*4);
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++){int i=y*W+x;float a=o[i],e=0,z=dp[i];int nb[4]={i-1,i+1,i-W,i+W};for(int k=0;k<4;k++){float b=o[nb[k]];e=mx(e,fabsf(mn(a,1.5f)-mn(b,1.5f))/(.12f+mn(a,b)));if(fabsf(dp[nb[k]]-z)>.06f*z)e=1;}
  if(e>.5f){float s=0,q;s+=mn(2,pixel(x+.2f,y+.4f,&q));s+=mn(2,pixel(x+.6f,y+.2f,&q));s+=mn(2,pixel(x+.8f,y+.6f,&q));s+=mn(2,pixel(x+.4f,y+.8f,&q));im[i]=s*.25f;}}
 free(o);
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<qh;y++)for(int x=0;x<qw;x++){int X=x*4,Y=y*4;if(X>=W)X=W-1;if(Y>=H)Y=H-1;float d=dp[Y*W+X];vd[y*qw+x]=d;vq[y*qw+x]=vol(X+.5f,Y+.5f,d,f*1000003+y*qw+x);}
 for(int pass=0;pass<2;pass++){
 #pragma omp parallel for
 for(int y=0;y<qh;y++)for(int x=0;x<qw;x++){float s=0,w=0,d=vd[y*qw+x];for(int k=-3;k<=3;k++){int a=pass?x:x+k,b=pass?y+k:y;if(a<0||b<0||a>=qw||b>=qh)continue;float g=expf(-k*k*.16f)/(.02f+fabsf(vd[b*qw+a]-d)/d);s+=g*vq[b*qw+a];w+=g;}vb[y*qw+x]=s/w;}
 memcpy(vq,vb,qw*qh*4);}
 #pragma omp parallel for
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){int a=x/4,b=y/4;float u=(x&3)/4.f,v=(y&3)/4.f,d=dp[y*W+x],s=0,w=0;for(int k=0;k<4;k++){int i=a+(k&1),j=b+(k>>1);if(i>=qw)i=qw-1;if(j>=qh)j=qh-1;float g=((k&1)?u:1-u)*((k>>1)?v:1-v)+.001f;g/=.01f+fabsf(vd[j*qw+i]-d)/d;s+=g*vq[j*qw+i];w+=g;}im[y*W+x]+=s/w;}
 // particles
 float t=f/30.f;
 if(SC!=4&&SC<10)for(int i=0;i<260;i++){float s=SC==3?.35f:1;v3 c=SC==3?V(0,1.3f,0):V(0,1.4f,SC==2?.6f:-.8f);float sp=SC==5?mix(1,3,hit(T,.22f,2)):1;
  v3 p=V(c.x+s*(hash(i*7+1)*4-2+.15f*sinf(t*.8f+i)),c.y+s*(fmodf(hash(i*7+2)*3+t*.09f*sp*(hash(i+99)-.3f)+3,3)-1.5f),c.z+s*(hash(i*7+3)*4-2+.1f*cosf(t*.7f+i*2)));splat(im,dp,p,.0035f*s*(1+2*hash(i+5)),.55f*hash(i*3+8)*(.6f+.4f*sinf(t*3+i)),1);}
 if(SC==0){
  splat(im,dp,GUN,.10f,5*FL,0);splat(im,dp,GUN,.34f,.45f*FL,0);flare(im,dp,GUN,2.2f*FL,.45f,.004f);if(FL>.2f)for(int k=0;k<14;k++){float a=hash(k+f*31)*6.28f,l=.12f+.3f*hash(k*5+f);for(int j=1;j<9;j++)splat(im,dp,add(GUN,V(cosf(a)*l*j/8,fabsf(sinf(a))*l*j/8+.02f*j/8,0)),.014f*(1.1f-j/9.f),1.8f*FL,0);}
  if(VAR==0)for(int i=0;i<90;i++){float t0=(i&1?.40f:1.02f)+.12f*hash(i+400),a=T-t0;if(a<0)continue;float y=4.9f-.6f*a-3.6f*a*a;if(y<0)continue;v3 p=V(hash(i*3+7)*2.6f-1.3f,y,hash(i*3+9)*3.4f-2.0f);float s=.008f+.03f*hash(i+77)*hash(i+78);float r=t*9+i;quad(im,dp,p,V(cosf(r)*s,sinf(r)*s,0),V(-sinf(r)*s*.8f,cosf(r)*s*.8f,s*.4f),.03f+.35f*hash(i+1)*(i%3==0));}
  for(int i=0;i<34;i++){float a=T+.4f;float y=fmodf(3.6f*hash(i+900)+3.6f-.75f*a,3.6f);float r=i*1.7f+T*(2+3*hash(i+3)),q=i*2.3f+T*2.6f;float px=hash(i*5+70)*3.0f-1.5f;px+=px>0?.5f:-.5f;v3 p=V(px+.18f*sinf(q),y,hash(i*5+71)*4.6f-2.2f);v3 A=V(cosf(r)*.078f,sinf(q)*.03f,sinf(r)*.078f),B=V(-sinf(r)*.02f,cosf(q)*.034f,cosf(r)*.02f);v3 n=nrm(crs(A,B));quad(im,dp,p,A,B,.03f+.55f*powf(fabsf(dot(n,nrm(V(.1f,.45f,1)))),2));}
 }
 if(SC==1){for(int s=-1;s<=1;s+=2){for(int k=0;k<2;k++){v3 p=V(s*(1.15f+k*1.2f),.72f,4.25f+k*.35f);float o=ss(0,.12f,T);splat(im,dp,p,.10f,3.2f*o,1);flare(im,dp,p,.55f*o,.32f,.0035f);}v3 b=V(s*1.75f,1.55f,7.9f);float c=cop[s>0];splat(im,dp,b,.5f,.5f*c,1);flare(im,dp,b,.5f*c,.5f,.005f);}}
 if(SC==4){v3 h=L[1].p;if(routeP>0.001f&&routeP<.999f){h.y=.1f;splat(im,dp,h,.16f,3,0);splat(im,dp,h,.6f,.5f,0);flare(im,dp,h,.5f,.2f,.003f);}}
 if(SC==5)for(int i=0;i<160;i++){float a=T-.22f;if(a<0)break;float an=hash(i+50)*6.28f,s=1.2f+3*hash(i+51);float e=1-expf(-a*3);v3 p=V(hash(i+52)*2-1+cosf(an)*s*e*.5f,.3f+hash(i+53)*2+sinf(an)*s*e*.3f-.35f*a*a,-.2f-s*e*.55f);splat(im,dp,p,.006f+.007f*hash(i+54),2.2f*expf(-a*(1.0f+hash(i+55)))*hash(i+56),1);}
 fx_plan(im,dp,f);
 if(NEARZ>0||FARZ>0){// flou du premier plan : image et masque floutes (3 passes de boite), puis melange
  int R=H*.0065f+1;float*b=malloc(W*H*4),*mk=malloc(W*H*4),*tmp=malloc(W*H*4);
  for(int i=0;i<W*H;i++){b[i]=im[i];mk[i]=(NEARZ>0?ss(NEARZ,NEARZ*.45f,dp[i]):0)+(FARZ>0?ss(FARZ,FARZ*1.6f,dp[i]):0);}
  for(int it=0;it<3;it++)for(int ch=0;ch<2;ch++){float*a=ch?mk:b;
   #pragma omp parallel for
   for(int y=0;y<H;y++){float s=0;for(int x=-R;x<=R;x++)s+=a[y*W+(x<0?0:x>=W?W-1:x)];for(int x=0;x<W;x++){tmp[y*W+x]=s/(2*R+1);int x0=x-R,x1=x+R+1;s+=a[y*W+(x1>=W?W-1:x1)]-a[y*W+(x0<0?0:x0)];}}
   #pragma omp parallel for
   for(int x=0;x<W;x++){float s=0;for(int y=-R;y<=R;y++)s+=tmp[(y<0?0:y>=H?H-1:y)*W+x];for(int y=0;y<H;y++){a[y*W+x]=s/(2*R+1);int y0=y-R,y1=y+R+1;s+=tmp[(y1>=H?H-1:y1)*W+x]-tmp[(y0<0?0:y0)*W+x];}}}
  for(int i=0;i<W*H;i++){float k=cl(mk[i]*1.6f,0,1);if(NEARZ>0)k=mx(k,ss(NEARZ,NEARZ*.45f,dp[i]));im[i]=im[i]*(1-k)+b[i]*k;}
  free(b);free(mk);free(tmp);}
 if(EXPO!=1)for(int i=0;i<W*H;i++)im[i]*=EXPO;
 free(vq);free(vd);free(vb);
}
#include "decors/variantes_prison.c"
#include "decors/d10_parloir.c"
#include "decors/d11_tribunal.c"
#include "decors/d12_coursives.c"
#include "decors/d13_cellule.c"
#include "decors/d14_tribunal2.c"
#include "decors/d15_mentalist.c"
#include "decors/d20_mentalist2.c"
#include "decors/d30_squid.c"
#include "decors/d32_squid2.c"
#include "decors/d40_noel.c"
#include "decors/d60_breaking.c"

static float*ld(const char*n,int*c){FILE*f=fopen(n,"rb");if(!f){fprintf(stderr,"fichier manquant : %s\n",n);exit(1);}fseek(f,0,2);long s=ftell(f);rewind(f);float*b=malloc(s);fread(b,1,s,f);fclose(f);if(c)*c=s/4;return b;}
int main(int c,char**v){W=atoi(v[1]);H=atoi(v[2]);int a=atoi(v[3]),b=atoi(v[4]),s=atoi(v[5]);plan=ld("plan.f32",0);rd2=ld("rd.f32",0);rp2=ld("rp.f32",0);title=ld("title.f32",0);route=ld("route.f32",0);nroute=route[0];if(c>7){PLAN=1;PSC=atoi(v[6]);VAR=atoi(v[7]);}if(getenv("TSCALE"))TSC=atof(getenv("TSCALE"));if(getenv("TOFF"))TOFF=atof(getenv("TOFF"));
 float*im=malloc(W*H*4),*dp=malloc(W*H*4);DPB=dp;if(getenv("RED"))RMK=calloc(W*H,4);for(int f=a;f<b;f+=s){double t=omp_get_wtime();frame(f,im,dp);fwrite(im,4,W*H,stdout);if(RMK)fwrite(RMK,4,W*H,stdout);fflush(stdout);fprintf(stderr,"%d %.2fs\n",f,omp_get_wtime()-t);}return 0;}
