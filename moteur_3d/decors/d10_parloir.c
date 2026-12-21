// DECOR 10 : parloir (vitre, comptoir, homme seul) + chambre de la chaise electrique (x+40)
// VAR0 : homme derriere la vitre, un gardien traverse le rayon. VAR1 : chaise vide, la lampe s'allume et avance, l'ombre grandit.
static float LAMP;static v3 LP;
static float map_parloir(v3 p,int*mm){float d=1e9f;
 if(p.x<20){U(p.y,1);
  float side=(p.z>0?2.7f:1.6f)-fabsf(p.x),ceil=(p.z>0?3.0f:2.8f)-p.y;if(p.z>3.6f)side=ceil=1e3f;U(mn(side,ceil),2);
  float win=mx(fabsf(p.x-.35f)-.5f,fabsf(p.y-2.3f)-.38f);U(mx(mx(3.3f-p.z,p.z-3.6f),-win),2);
  {float b=sqrtf(rep(p.x-.35f,.16f)*rep(p.x-.35f,.16f)+(p.z-3.45f)*(p.z-3.45f))-.016f;U(mx(b,win),4);}
  float op=mx(fabsf(p.x)-.55f,fabsf(p.y-1.48f)-.46f);U(mx(fabsf(p.z)-.06f,-op),2);
  U(mx(mx(fabsf(p.z)-.08f,mx(fabsf(p.x)-.6f,fabsf(p.y-1.48f)-.51f)),-op),4);
  U(box(p,V(0,1.48f,0),V(.016f,.46f,.03f),.004f),4);
  U(box(p,V(0,1.0f,0),V(1.6f,.03f,.42f),.01f),2);U(box(p,V(0,.5f,-.39f),V(1.6f,.5f,.03f),0),2);U(box(p,V(0,.5f,.39f),V(1.6f,.5f,.03f),0),2);
  {float x=fabsf(p.x)-.95f;U(box(V(x,p.y,p.z),V(0,1.25f,-.2f),V(.03f,1.25f,.6f),.01f),2);}
  U(box(p,V(-.9f,1.45f,-.3f),V(.04f,.11f,.05f),.01f),4);U(cap(p,V(-.87f,1.36f,-.37f),V(-.87f,1.56f,-.37f),.024f,.024f),4);
  U(fig(p,&F),3);U(fig(p,&F2),3);
 }else{v3 q=sub(p,V(40,0,0));U(q.y,1);U(3.0f-q.z,2);U(3.2f-fabsf(q.x),2);U(4.0f-q.y,2);
  v3 m=V(fabsf(q.x),q.y,q.z);
  U(box(q,V(0,.52f,1.2f),V(.34f,.05f,.3f),.02f),3);U(box(q,V(0,1.2f,1.5f),V(.34f,.66f,.05f),.02f),3);
  U(box(m,V(.3f,.25f,.94f),V(.045f,.26f,.045f),.01f),3);U(box(m,V(.3f,.25f,1.46f),V(.045f,.26f,.045f),.01f),3);
  U(box(m,V(.37f,.8f,1.18f),V(.05f,.035f,.32f),.01f),3);U(box(m,V(.37f,.66f,.92f),V(.035f,.13f,.035f),.01f),3);
  U(box(m,V(.37f,.83f,1.02f),V(.068f,.03f,.035f),.005f),4);U(box(m,V(.3f,.3f,.94f),V(.07f,.03f,.07f),.005f),4);
  U(box(q,V(0,.7f,1.46f),V(.36f,.035f,.04f),.005f),4);
  U(cap(q,V(0,1.88f,1.53f),V(0,1.84f,1.36f),.022f,.022f),4);U(ell(q,V(0,1.76f,1.34f),V(.13f,.075f,.13f)),4);
  U(cap(q,V(0,1.82f,1.34f),V(.55f,2.35f,1.95f),.014f,.014f),4);U(cap(q,V(.55f,2.35f,1.95f),V(.95f,0,2.1f),.014f,.014f),4);
  U(box(q,V(.95f,1.4f,2.15f),V(.22f,.3f,.05f),.01f),4);
 }
 return d;}
static void setup_parloir(float T){shake(T);
 if(VAR==0){F.pos=V(.2f,-.25f,.75f);F.cy=-1;F.sy=0;F.bow=.05f*(1-ss(2.45f,3.0f,T));
  arms(0,V(-.27f,1.27f,.24f),V(-.09f,1.29f,.44f));arms(1,V(.27f,1.27f,.24f),V(.09f,1.29f,.44f));
  {Fig s=F;F=F2;F.pos=V(mix(-2.5f,2.5f,cl((T-.4f)/3.4f,0,1)),0,2.55f);F.cy=0;F.sy=-1;F.wa=.32f;F.wp=F.pos.x*4.2f;
   arms(0,V(-.26f,1.13f,-.02f+.05f*sinf(F.wp)),V(-.27f,.88f,.06f+.1f*sinf(F.wp)));arms(1,V(.26f,1.13f,-.02f-.05f*sinf(F.wp)),V(.27f,.88f,.06f-.1f*sinf(F.wp)));F2=F;F=s;}
  if(T<.4f||T>3.8f)F2.pos.x=9;
  cam(V(-.55f+.5f*eo(T/4.3f)+HX,1.38f+HY,mix(-2.3f,-1.05f,eo(T/4.3f))),V(0,1.42f,1.0f),.03f*sinf(T*.6f),1.5f);
  LI(V(1.1f,5.2f,9.5f),V(0,1.2f,1.0f),.985f,.955f,520,640,1);LI(V(-1.2f,2.4f,-2.6f),V(0,1.3f,.5f),.7f,.3f,2.0f,0,1);
  fogD=.12f;amb=.03f;bgG=1.4f;TM=14;}
 else{float on=ss(.12f,.2f,T);if(T>2.8f&&T<2.92f)on*=.15f;LAMP=on;
  LP=mix3(V(40.1f,.75f,-2.4f),V(40.05f,.62f,-.1f),ss(.2f,4.6f,T));
  cam(V(40-.4f+.5f*eo(T/4.6f)+HX*.7f,.5f+HY*.7f,mix(-3.0f,-2.2f,eo(T/4.6f))),V(40,1.2f,1.8f),-.02f+.02f*sinf(T*.5f),1.45f);
  LI(LP,V(40,1.4f,3.0f),.85f,.5f,9*on,2.0f*on,1);LI(V(40,3.9f,2.0f),V(40,0,1.2f),.6f,.2f,.4f,.5f,1);
  fogD=.10f;amb=.01f;bgG=0;TM=12;}}
static void fx_parloir(float*im,float*dp,int f){
 if(VAR==0){dust(im,dp,V(.3f,1.6f,2.2f),.8f,240,.55f);
  #pragma omp parallel for
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){v3 r=ray(x+.5f,y+.5f);if(r.z<=0)continue;float t=-ro.z/r.z;if(t<=0||t>dp[y*W+x])continue;v3 q=add(ro,mul(r,t));
   if(fabsf(q.x)>.53f||fabsf(q.y-1.48f)>.44f)continue;float u=q.x*.8f+q.y*1.1f+T*.05f;
   im[y*W+x]=im[y*W+x]*.93f+.012f+.07f*ss(.025f,0,fabsf(rep(u,.9f)-.1f))+.03f*ss(.09f,0,fabsf(rep(u+.3f,.9f)));}}
 else{dust(im,dp,V(40,1.3f,.6f),.9f,240,.6f);splat(im,dp,LP,.03f,6*LAMP,1);splat(im,dp,LP,.15f,.6f*LAMP,1);}}
