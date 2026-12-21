// DECOR 11 : tribunal vu d'en bas. Juge immense derriere une estrade haute, trois grandes fenetres en arc, toi de dos menotte.
static v3 MW,MD;
static float map_tribunal(v3 p,int*mm){float d=1e9f;U(p.y,1);
 U(mn(mn(5.0f-fabsf(p.x),9.0f-p.y),p.z+6),2);
 {float ox=fabsf(rep(p.x,2.6f)),oy=p.y;if(fabsf(p.x)>3.9f)ox=9;float o=oy>5.9f?sqrtf(ox*ox+(oy-5.9f)*(oy-5.9f))-.8f:mx(ox-.8f,2.6f-oy);
  U(mx(fabsf(p.z-7.2f)-.2f,-o),2);U(mx(mx(fabsf(p.z-7.2f)-.05f,mn(fabsf(rep(p.x,.31f))-.025f,fabsf(rep(p.y,.6f))-.025f)),o),2);}
 {float x=fabsf(p.x)-4.2f,z=rep(p.z-.5f,2.6f);float l=sqrtf(x*x+z*z);U(mx(l-.32f,p.y-9),2);U(box(V(x,p.y,z),V(0,.2f,0),V(.42f,.2f,.42f),.03f),2);}
 U(box(p,V(0,1.12f,4.3f),V(2.3f,1.12f,.45f),.03f),2);U(box(p,V(0,2.26f,4.2f),V(2.45f,.05f,.62f),.02f),2);
 {float g=fabsf(rep(p.x,.55f))-.03f;U(mx(box(p,V(0,1.1f,3.83f),V(2.25f,.95f,.04f),.0f),-mx(g,fabsf(p.y-1.1f)-.85f)+.0f),2);}
 
 U(fig(p,&F),3);U(fig(p,&F2),3);
 U(cap(p,MW,add(MW,mul(MD,.5f)),.035f,.035f),4);{v3 c=add(MW,mul(MD,.52f)),a=nrm(crs(MD,V(0,0,1)));U(cap(p,sub(c,mul(a,.2f)),add(c,mul(a,.2f)),.1f,.1f),4);}
 U(cap(p,V(.75f,2.31f,3.75f),V(.75f,2.37f,3.75f),.17f,.17f),4);
 return d;}
static void setup_tribunal(float T){shake(T);float H0=1.55f;
 F.k=2.6f;F.pos=V(0,-.9f,5.0f);F.cy=-1;F.sy=0;F.bow=.03f;
 arms(0,V(-.3f,1.22f,.22f),V(-.18f,1.27f,.42f));
 float up=ss(.15f,1.15f,T),dn=cl((T-(H0-.13f))/.13f,0,1);dn=dn*dn*dn;
 v3 e=mix3(V(.3f,1.22f,.22f),V(.36f,1.64f,.14f),up),w=mix3(V(.22f,1.27f,.42f),V(.3f,2.02f,.34f),up);
 e=mix3(e,V(.3f,1.24f,.26f),dn);w=mix3(w,V(.32f,1.27f,.5f),dn);if(T>H0){float b=hit(T,H0,9)*.04f;w.y+=b;}arms(1,e,w);
 MW=figW(&F,F.w[1]);MD=nrm(sub(figW(&F,add(F.w[1],nrm(sub(F.w[1],F.e[1])))),MW));
 {Fig s=F;memset(&F,0,sizeof F);F.cy=1;F.pos=V(-.85f,0,.55f);arms(0,V(-.2f,1.05f,-.12f),V(-.06f,.92f,-.2f));arms(1,V(.2f,1.05f,-.12f),V(.06f,.92f,-.2f));F2=F;F=s;}
 float k=hit(T,H0,7);float m=eo(T/3.5f);
 cam(V(.3f-.2f*m+HX+k*.06f*sinf(T*90),.55f+.2f*m+HY+k*.05f*cosf(T*77),mix(-2.2f,-1.6f,m)),V(.0f,mix(2.6f,2.9f,m),4.5f),.05f*(1-m)+k*.025f*sinf(T*55),1.2f);
 LI(V(.8f,6.5f,21),V(0,2.2f,3),.975f,.93f,520,640,1);LI(V(-2.5f,5.5f,6.4f),V(0,3,4.8f),.8f,.4f,22,3,1);LI(V(2.6f,4.2f,6.6f),V(0,3.2f,4.8f),.8f,.4f,14,2,1);LI(MW,V(MW.x,MW.y+1,MW.z),-2,-3,2.5f*hit(T,H0,14),.8f*hit(T,H0,14),0);
 fogD=.085f;amb=.04f;bgG=1.6f;TM=30;}
