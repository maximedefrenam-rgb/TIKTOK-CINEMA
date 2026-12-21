// DECOR 12 : coursives sur trois etages. Detenus derriere les barreaux qui se tournent vers toi, puits de lumiere du toit.
static float map_coursives(v3 p,int*mm){float d=1e9f;float ax=fabsf(p.x);U(p.y,1);
 float cz=rep(p.z,2.4f);int ci=(int)floorf(p.z/2.4f+.5f);int tj=(int)floorf(p.y/3.0f);if(tj<0)tj=0;if(tj>2)tj=2;float ly=p.y-3*tj;
 {float win=mx(fabsf(cz)-.3f,fabsf(ly-2.0f)-.36f);if(p.y>9)win=1;U(mx(fabsf(ax-5.75f)-.15f,-win),2);}
 {float yk=roundf(p.y/3);if(yk<1)yk=1;if(yk>2)yk=2;U(mx(fabsf(p.y-3*yk)-.1f,1.65f-ax),2);
  if(p.y>1.5f){float ry=p.y-3*yk;U(mx(sqrtf((ax-1.75f)*(ax-1.75f)+(ry-1.0f)*(ry-1.0f))-.03f,-1e3f),4);U(sqrtf((ax-1.75f)*(ax-1.75f)+(ry-.5f)*(ry-.5f))-.018f,4);
   float rz=rep(p.z,1.2f);U(mx(sqrtf((ax-1.75f)*(ax-1.75f)+rz*rz)-.025f,fabsf(ry-.5f)-.5f),4);}}
 U(mx(fabsf(rep(p.z-1.2f,2.4f))-.1f,mx(2.6f-ax,mx(ax-5.6f,p.y-9))),2);
 {float bz=rep(p.z,.16f);float b=sqrtf((ax-2.6f)*(ax-2.6f)+bz*bz)-.02f;b=mx(b,fabsf(cz)-1.1f);U(mx(b,p.y-9),4);
  U(mx(fabsf(ax-2.6f)-.12f,mx(2.6f-ly,p.y-9)),2);U(mx(mx(fabsf(ax-2.6f)-.03f,fabsf(ly-1.1f)-.03f),fabsf(cz)-1.1f),4);}
 U(mx(fabsf(p.y-9.3f)-.1f,1.2f-ax),2);U(mx(mx(fabsf(p.y-9.3f)-.14f,fabsf(rep(p.z,2.4f))-.09f),ax-1.4f),2);
 U(p.z+14,2);{float w2=mx(ax-1.5f,fabsf(p.y-4.6f)-3.2f);U(mx(fabsf(p.z-32)-.2f,-w2),2);U(mx(mx(fabsf(p.z-32)-.05f,mn(fabsf(rep(p.x,.5f))-.03f,fabsf(rep(p.y,.8f))-.03f)),w2),2);}
 if(ax>1.8f&&ax<2.55f&&p.y<9&&ci>-6&&ci<14){int sd=p.x>0;float hs=hash(ci*7+tj*131+sd*977+5);
  if(hs>.3f){Fig G;memset(&G,0,sizeof G);G.pos=V(2.17f,tj?.1f:0,(hash(ci*3+tj+sd)-.5f)*.9f);
   float t0=.2f+.16f*(ci+3)+.22f*tj+.35f*hash(ci+tj*5+sd*11),tu=ss(t0,t0+.5f,T);float a=mix(-1.5708f,2.5f,tu);
   G.cy=cosf(a);G.sy=sinf(a);G.bow=.02f;G.e[0]=V(-.25f,1.13f,-.02f);G.w[0]=V(-.26f,.88f,.06f);G.e[1]=V(.25f,1.13f,-.02f);G.w[1]=V(.26f,.88f,.06f);
   if(hs>.75f){G.e[0]=V(-.3f,1.12f,.05f);G.w[0]=V(-.16f,1.02f,.2f);G.e[1]=V(.3f,1.12f,.05f);G.w[1]=V(.16f,1.02f,.2f);}
   U(fig(V(ax,p.y-3*tj,cz),&G),3);}}
 return d;}
static void setup_coursives(float T){shake(T);float z=mix(-6.0f,-2.4f,ss(-.5f,3.8f,T));
 cam(V(.12f*sinf(T*.6f)+HX,1.5f+.025f*sinf(T*9.5f)+HY,z),V(.25f*sinf(T*.4f),2.9f+.3f*ss(0,3.6f,T),z+10),.03f*sinf(T*1.1f),1.2f);
 LI(V(3.5f,30,9),V(0,0,7),.995f,.987f,450,260,1);LI(V(0,6,50),V(0,1.5f,4),.98f,.95f,420,170,1);LI(V(3.0f,4.5f,24),V(2.2f,3.5f,-4),.985f,.95f,300,170,1);LI(V(-3.0f,4.5f,24),V(-2.2f,3.5f,-4),.985f,.95f,300,170,1);
 fogD=.07f;amb=.03f;bgG=1.3f;TM=45;}
