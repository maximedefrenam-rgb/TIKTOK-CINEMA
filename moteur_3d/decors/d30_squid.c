// DECORS 30 et 31 (episode 03, Squid Game). Une seule lumiere principale par plan, 3 couches.
// Les joueurs : meme survetement (bandes blanches aux manches et aux jambes, t-shirt blanc, dossard numerote dans le dos et sur la poitrine).
// Le rose (symboles rond / triangle / carre, gardes) passe dans le calque RMK que rendu.py colore a part (variable RED).
// SC 30 dortoir geant : murs de lits superposes (6 etages) de chaque cote, echelles, couvertures, neons au plafond,
//   grande porte au fond, foule en survetement au milieu, toi = 456.
//   VAR 0 tu te reveilles (profil en contre-jour sous les neons, zoom arriere brutal)   VAR 1 travelling arriere rapide, la salle entiere
//   VAR 2 plongee sur la foule   VAR 3 panoramique rapide de dos en dos (numeros)   VAR 4 ton dos, le 456, zoom brutal
// SC 31 quai de metro la nuit : carrelage, piliers, banc, poubelle, cadres d'affiches vides, lampes au plafond, voies, rame.
//   VAR 0 toi seul sur le quai, lettres qui tombent, une rame passe   VAR 1 l'homme en costume sur le banc, mallette ouverte
//   VAR 2 la mallette : carres de papier plies et liasses   VAR 3 au sol : un carre de papier retourne l'autre
//   VAR 4 la gifle, en silhouette devant la rame eclairee   VAR 5 billets qui tombent au ralenti dans la lumiere
//   VAR 6 la main tend une carte vers toi   VAR 7 gros plan sur la carte : rond, triangle, carre (en rose), l'un apres l'autre
static Fig HERO,MAN,EXF[4];static float TRAINZ,TRAINON,SYM[3],DDK,SLAP,NEON,CARDZ;static int CROWD,NOBED;static float DOOR,FILL,WSYM[3],NIGHT;
static float map_s2(v3 p,int*mm),paint_s2(v3 p),alb_s2(v3 p,v3 n,int m,float al),emis_s2(v3 p,v3 r,int m);static void setup_s2(float T),fx_s2(float*im,float*dp);static float player(v3 p,const Fig*G);static float CYAW,CYAWS,CCS=1.15f,CDEN=.8f;static v3 CR0,CR1;
static const unsigned short GLY[10]={0x7B6F,0x2C97,0x73E7,0x73CF,0x5BC9,0x79CF,0x79EF,0x7292,0x7BEF,0x7BCF};
static float digits(int num,float u,float v){if(u<0||u>=1||v<0||v>=1)return 0;int dg=(int)(u*3);int n=dg==0?num/100:dg==1?(num/10)%10:num%10;
 float uu=u*3-dg;int col=(int)(uu*4);if(col>2)return 0;int row=(int)(v*5);return (GLY[n]>>(14-(row*3+col)))&1;}
// survetement : col montant + fermeture eclair sur le personnage de base
static float player(v3 p,const Fig*G){float d=figX(p,G,5);if(d>.1f)return d;float k=G->k>0?G->k:1;v3 l=figL(G,p);
 float r=sqrtf(l.x*l.x+l.z*l.z*1.2f);float col=mx(fabsf(r-.075f)-.012f,fabsf(l.y-1.5f)-.035f);return mn(d,col*k);}
static float cheapP(v3 p,v3 c){v3 q=sub(p,c);float b=cap(q,V(0,.25f,0),V(0,1.4f,0),.17f,.2f);b=smin(b,ell(q,V(0,1.68f,0),V(.08f,.1f,.09f)),.05f);return b;}
// un joueur de la foule par case (cs) : present ou non, decalage, orientation, pose, numero
static int cellFig(int i,int j,Fig*G,int*num){unsigned h=(unsigned)(i*73856093)^(unsigned)(j*19349663);if(hash(h)>CDEN)return 0;memset(G,0,sizeof(Fig));
 float jx=(hash(h+1)-.5f)*.3f,jz=(hash(h+2)-.5f)*.3f;G->pos=V(i*CCS+jx,0,j*CCS+jz);float a=CYAW+(hash(h+3)-.5f)*CYAWS;G->cy=cosf(a);G->sy=sinf(a);G->k=.94f+.1f*hash(h+4);
 int pose=(int)(hash(h+5)*3);if(pose==0){G->e[0]=V(-.22f,1.1f,.05f);G->w[0]=V(-.24f,.82f,.08f);G->e[1]=V(.22f,1.1f,.05f);G->w[1]=V(.24f,.82f,.08f);}
 else if(pose==1){G->e[0]=V(-.24f,1.12f,.12f);G->w[0]=V(.02f,1.18f,.2f);G->e[1]=V(.24f,1.12f,.12f);G->w[1]=V(-.02f,1.22f,.2f);}
 else{G->e[0]=V(-.2f,1.15f,-.08f);G->w[0]=V(-.12f,.98f,-.16f);G->e[1]=V(.22f,1.1f,.05f);G->w[1]=V(.25f,.84f,.1f);}
 G->bow=.03f*hash(h+6);*num=1+(int)(hash(h+7)*454.99f);return 1;}
static float crowd(v3 p){if(!CROWD||p.y>2.1f||p.x<CR0.x||p.x>CR1.x||p.z<CR0.z||p.z>CR1.z)return 1e9f;
 int i=(int)floorf(p.x/CCS+.5f),j=(int)floorf(p.z/CCS+.5f);float dc=CCS*.5f-mx(fabsf(p.x-i*CCS),fabsf(p.z-j*CCS));Fig G;int n;
 if(!cellFig(i,j,&G,&n)||(HERO.pos.y<100&&len(sub(G.pos,V(HERO.pos.x,0,HERO.pos.z)))<.9f))return dc+.16f;float far=len(sub(p,ro));float f=far>11?cheapP(p,G.pos):player(p,&G);return mn(f,dc+.16f);}
static float ddakji(v3 q,float s){return box(q,V(0,.006f,0),V(s,.006f,s),.002f);}
// ---------------- SC 30 : dortoir
static float bunks(v3 p){float d=1e9f;float ax=fabsf(p.x);if(ax<4.25f||p.z<-9||p.z>19)return mx(4.25f-ax,0)+.02f;
 float z=rep(p.z,1.05f);int lv=(int)floorf((p.y-.15f)/1.15f);float yl=.15f+cl(lv,0,5)*1.15f;
 d=mn(d,box(V(ax,p.y,fabsf(z)),V(4.48f,3.3f,.48f),V(.035f,3.3f,.035f),.005f));                    // montants
 d=mn(d,box(V(ax,p.y,z),V(5.55f,yl+.12f,0),V(1.05f,.05f,.46f),.01f));                             // sommier
 d=mn(d,box(V(ax,p.y,fabsf(z)),V(5.55f,yl+.42f,.48f),V(1.05f,.02f,.02f),.004f));                  // rambardes
 d=mn(d,box(V(ax,p.y,z),V(4.48f,yl+.42f,0),V(.02f,.02f,.48f),.004f));
 int col=(int)floorf(p.z/1.05f+.5f);
 if((col&3)==1){float r=fabsf(rep(p.y-.3f,.33f))-.012f;d=mn(d,mx(mx(r,fabsf(z)-.18f),fabsf(ax-4.4f)-.012f));d=mn(d,box(V(ax,p.y,fabsf(z)),V(4.4f,3.3f,.18f),V(.014f,3.3f,.014f),0));}
 return d;}
static float bedstuff(v3 p,int*mm){float d=1e9f;float ax=fabsf(p.x);if(ax<4.3f||p.z<-9||p.z>19)return 1e9f;
 float z=rep(p.z,1.05f);int col=(int)floorf(p.z/1.05f+.5f);int lv=(int)floorf((p.y-.15f)/1.15f);lv=lv<0?0:lv>5?5:lv;float yl=.15f+lv*1.15f;unsigned h=(unsigned)(col*131+lv*977+(p.x>0?5:0));
 {float m=box(V(ax,p.y,z),V(5.55f,yl+.21f,0),V(1.0f,.05f,.43f),.04f);U(m,13);}            // matelas + couverture
 if(hash(h)>.45f&&!(col==0&&lv==0&&p.x<0)){float b=ell(V(ax,p.y,z),V(5.4f+.4f*hash(h+1),yl+.34f,(hash(h+2)-.5f)*.3f),V(.55f,.11f,.2f));U(b,15);} // quelqu'un allonge
 if(hash(h+3)>.7f){float c=box(V(ax,p.y,z),V(4.5f,yl-.05f,.3f*(hash(h+4)-.5f)),V(.015f,.3f,.2f),.01f);U(c,13);}         // couverture qui pend
 return d;}
static float map_dortoir(v3 p,int*mm){float d=1e9f;
 U(p.y,1);U(-box(p,V(0,3.6f,5.5f),V(6.7f,3.6f,14.5f),0),2);
 U(bunks(p),4);UM(bedstuff(p,&m_));
 // neons (3 rangees), grande porte du fond, tirelire en verre suspendue
 {float nz=rep(p.z-.5f,3.0f);float n=box(V(rep(p.x,2.4f),p.y,nz),V(0,7.05f,0),V(.06f,.04f,1.1f),.02f);if(fabsf(p.x)<3.7f)U(n,14);U(box(V(fabsf(p.x),p.y,nz),V(5.5f,7.1f,0),V(.06f,.04f,1.1f),.02f),14);}
 U(mx(box(p,V(0,2.3f,19.95f),V(1.7f,2.3f,.1f),.0f),-box(p,V(0,2.2f,19.9f),V(1.5f,2.2f,.3f),0)),4);
 {float o=DOOR*1.45f;U(box(V(fabsf(p.x),p.y,p.z),V(.75f+o,2.2f,19.9f),V(.75f,2.2f,.04f),.0f),11);}U(box(p,V(0,2.2f,19.995f),V(1.5f,2.2f,.004f),0),23);
 {v3 q=sub(p,V(.4f,6.35f,VAR==5?4.9f:3.6f));U(mx(len(V(q.x,q.y,q.z))-.34f,-q.y-.05f)*.8f,11);U(cap(q,V(0,0,0),V(0,.8f,0),.03f,.03f),4);U(mx(cap(q,V(0,-.02f,0),V(0,-.32f,0),.12f,.34f),-cap(q,V(0,-.1f,0),V(0,-.4f,0),.1f,.32f)),11);}
 {v3 q=sub(p,V(0,5.3f,9));float r=len(q);float az=atan2f(q.x,q.z)*1.1f/.0f+0;az=atan2f(q.x,q.z);float la=asinf(cl(q.y/(r+1e-6f),-1,1));float rib=mn(fabsf(rep(az,.3927f))*r,fabsf(rep(la,.3927f))*r)-.012f;float s=mx(fabsf(r-1.1f)-.012f,rib);U(s,9);U(mx(fabsf(r-1.1f)-.02f,fabsf(q.y-.55f)-.04f),4);U(cap(p,V(0,6.4f,9),V(0,7.2f,9),.02f,.02f),4);if(FILL>0)U(mx(len(sub(p,V(0,5.3f,9)))-1.08f,p.y-(4.2f+FILL+.02f*sinf(p.x*9)*sinf(p.z*7))),13);}
 U(crowd(p),15);
 if(HERO.pos.y<100){if(VAR==0||VAR==11){v3 q=sub(p,HERO.pos);float lift=.42f*SLAP;v3 l=V(-q.z,q.x,q.y);if(l.y>.95f){float c=cosf(lift),s=sinf(lift);float y=l.y-.95f,zz=l.z;l.y=.95f+y*c-zz*s;l.z=y*s+zz*c;}
   Fig G=HERO;G.pos=V(0,0,0);G.cy=1;G.sy=0;U(fig(l,&G),3);}else U(player(p,&HERO),15);}
 for(int i=0;i<4;i++)if(EXF[i].pos.y<100)U(player(p,&EXF[i]),15);
 return d;}
static float wallSym(float u,float v,float w,int all){float c=0;float W0=all?1:WSYM[0],W1=all?1:WSYM[1],W2=all?1:WSYM[2];        // symboles geants sur le mur du fond (u,v en metres, centre)
 if(W0>0){float r=sqrtf((u+1.5f)*(u+1.5f)+v*v);c=mx(c,ss(w,w*.4f,fabsf(r-.55f))*W0);}
 if(W1>0){float y=v+.15f;float tr=mx(fabsf(u)*.866f+y*.5f,-y)-.33f;c=mx(c,ss(w,w*.4f,fabsf(tr))*W1);}
 if(W2>0){float sq=mx(fabsf(u-1.5f),fabsf(v))-.5f;c=mx(c,ss(w,w*.4f,fabsf(sq))*W2);}return c;}
// ---------------- SC 31 : quai de metro
static float train(v3 p){if(TRAINON<=0)return 1e9f;v3 q=V(p.x-3.55f,p.y,rep(p.z-TRAINZ,18.5f));float b=box(q,V(0,.65f,0),V(1.35f,1.55f,9.0f),.25f);
 float w=box(V(q.x,q.y,rep(q.z,1.6f)),V(-1.36f,1.05f,0),V(.04f,.45f,.6f),.03f);return mx(b,-w);}
static float map_metro(v3 p,int*mm){float d=1e9f;
 U(mx(p.y,p.x-1.85f),1);U(mx(p.y+1.1f,1.85f-p.x),1);
 U(p.x+2.45f,2);U(6.2f-p.x,2);U(3.45f-p.y,2);
 {float z=rep(p.z,6.0f);U(box(V(p.x,p.y,z),V(.75f,1.7f,0),V(.17f,1.75f,.17f),.02f),11);}                 // piliers
 U(box(V(p.x,p.y,fabsf(p.z+.2f)),V(2.8f,-1.02f,0),V(.04f,.05f,40),.0f),4);U(box(V(p.x,p.y,p.z),V(4.3f,-1.02f,0),V(.04f,.05f,40),.0f),4);  // rails
 {float z=rep(p.z-3,7.0f);U(box(V(p.x,p.y,z),V(-2.42f,1.5f,0),V(.03f,.55f,.8f),.01f),11);U(box(V(p.x,p.y,z),V(-2.4f,1.5f,0),V(.012f,.5f,.75f),.0f),13);}  // cadres d'affiches vides
 {float z=rep(p.z,3.0f);U(box(V(p.x,p.y,z),V(-.4f,3.38f,0),V(.12f,.05f,1.1f),.02f),14);}                // lampes
 U(box(p,V(-2.1f,.43f,4.2f),V(.24f,.03f,1.25f),.01f),11);U(box(p,V(-2.32f,.75f,4.2f),V(.03f,.3f,1.25f),.01f),11);
 U(box(V(p.x,p.y,fabsf(p.z-4.2f)),V(-2.1f,.21f,1.1f),V(.2f,.21f,.03f),.0f),4);
 U(mx(cap(p,V(.4f,0,6.6f),V(.4f,.75f,6.6f),.2f,.2f),-cap(p,V(.4f,.3f,6.6f),V(.4f,.9f,6.6f),.18f,.18f)),4);    // poubelle
 U(train(p),16);
 if(MAN.pos.y<100){if(VAR==1||VAR==2){UM(seated(p,&m_,MAN.pos,MAN.bow));}else U(figX(p,&MAN,3),3);}
 if(HERO.pos.y<100)U(player(p,&HERO),15);
 if(VAR==1||VAR==2){v3 c=V(-2.1f,.46f,4.95f);v3 q=sub(p,c);U(mx(box(q,V(0,.05f,0),V(.22f,.05f,.16f),.01f),-box(q,V(0,.08f,0),V(.2f,.05f,.14f),0)),12);
  {float a=1.1f;v3 r=sub(q,V(0,.1f,.16f));float c2=cosf(a),s2=sinf(a);v3 l=V(r.x,r.y*c2+r.z*s2,-r.y*s2+r.z*c2);U(box(l,V(0,.0f,-.16f),V(.22f,.012f,.16f),.008f),12);}
  for(int i=0;i<3;i++)U(box(q,V(-.1f+i*.075f,.07f,-.04f),V(.03f,.025f,.065f),.003f),13);
  U(ddakji(sub(q,V(.12f,.065f,.05f)),.045f),13);U(ddakji(sub(q,V(.12f,.078f,.04f)),.045f),11);}
 if(VAR==3){v3 a=V(.45f,0,1.0f);U(ddakji(sub(p,a),.06f),13);
  {float f=DDK;v3 q=sub(p,V(.55f,0,1.08f));float c=cosf(f*3.14159f),s=sinf(f*3.14159f);v3 l=V(q.x,q.y*c+(q.z+.06f)*s,-q.y*s+(q.z+.06f)*c-.06f);l.y-=.004f;U(ddakji(l,.06f),11);}
  {float y=mx(0,.7f*(1-ss(.0f,.32f,T)));v3 q=sub(p,V(.62f,y+.02f,1.1f));U(ddakji(q,.06f),13);}}
 if(VAR==6||VAR==7){v3 c=V(0,1.3f,CARDZ);v3 q=sub(p,c);U(box(q,V(0,0,0),V(.045f,.028f,.0015f),.001f),13);
  v3 w=V(.1f,1.27f,CARDZ+.02f);U(hand(p,w,nrm(V(-1,.15f,.05f)),V(0,0,-1),.55f,1),3);U(cap(p,w,add(w,V(.6f,-.1f,.3f)),.045f,.06f),3);}
 return d;}
static float map_s(v3 p,int*mm){return SC==30?map_dortoir(p,mm):SC==31?map_metro(p,mm):map_s2(p,mm);}
// --- dessins des symboles sur la carte (en coordonnees de la carte : u,v en metres, centre)
static float symbols(float u,float v){float c=0,w=.0018f;
 if(SYM[0]>0){float r=sqrtf((u+.026f)*(u+.026f)+v*v);c=mx(c,ss(w,w*.4f,fabsf(r-.0085f))*SYM[0]);}
 if(SYM[1]>0){float x=u,y=v+.003f;float tr=mx(fabsf(x)*.866f+y*.5f,-y)-.0055f;c=mx(c,ss(w,w*.4f,fabsf(tr))*SYM[1]);}
 if(SYM[2]>0){float x=u-.026f,y=v;float sq=mx(fabsf(x),fabsf(y))-.0078f;c=mx(c,ss(w,w*.4f,fabsf(sq))*SYM[2]);}
 return c;}
static float paint_s(v3 p){if(SC>=32)return paint_s2(p);
 if(SC==30&&VAR==7&&p.z>19.8f&&p.z<19.95f&&fabsf(p.x)<1.5f+DOOR*1.45f){float o=DOOR*1.45f*(p.x>0?1:-1);return wallSym((p.x-o)*1.45f,(p.y-3.2f)*1.45f,.09f,1);}
 if(SC==30&&VAR==13&&p.z>19.84f&&p.y>4.5f){return wallSym(p.x,p.y-5.6f,.05f,0);}
 if(SC==31&&(VAR==6||VAR==7)){v3 q=sub(p,V(0,1.3f,CARDZ));if(fabsf(q.z+.0015f)<.0012f&&fabsf(q.x)<.045f&&fabsf(q.y)<.028f)return symbols(q.x,q.y);}return 0;}
static int whichFig(v3 p,Fig*G,int*num){if(HERO.pos.y<100&&fig(p,&HERO)<.03f){*G=HERO;*num=456;return 1;}
 for(int i=0;i<4;i++)if(EXF[i].pos.y<100&&fig(p,&EXF[i])<.03f){*G=EXF[i];*num=(int)EXF[i].wp;return 1;}
 if(!CROWD)return 0;int i=(int)floorf(p.x/CCS+.5f),j=(int)floorf(p.z/CCS+.5f);return cellFig(i,j,G,num);}
static float alb_s(v3 p,v3 n,int m,float al){
 if(m==15){Fig G;int num=0;al=.17f;if(SC==30&&(VAR==0||VAR==11)&&HERO.pos.y<100&&p.y<1.5f&&len(sub(p,HERO.pos))<2.2f)return .17f;
  if(whichFig(p,&G,&num)){v3 l=figL(&G,p);v3 sx=V(G.cy,0,G.sy);float side=dot(n,mul(sx,l.x>0?1:-1));
   if(side>.8f&&l.y>.35f&&l.y<1.45f)al=.75f;                                                     // bandes blanches
   if(l.z>0&&fabsf(l.x)<.045f&&l.y>1.15f&&l.y<1.46f)al=.7f;                                       // t-shirt blanc
   if(l.z<0&&fabsf(l.x)<.105f&&l.y>1.17f&&l.y<1.37f){float u=(l.x+.09f)/.18f,v=(1.34f-l.y)/.14f;al=(u>0&&u<1&&v>0&&v<1&&digits(num,u,v))?.05f:.82f;}   // dossard
   if(l.z>0&&l.x>.04f&&l.x<.14f&&l.y>1.25f&&l.y<1.32f){float u=(l.x-.05f)/.08f,v=(1.315f-l.y)/.055f;al=(u>0&&u<1&&v>0&&v<1&&digits(num,u,v))?.05f:.8f;}}
  return al;}
 if(SC>=32)return alb_s2(p,n,m,al);
 if(m==1){if(SC==30){al=.14f*(fabsf(rep(p.x,1.5f))<.01f||fabsf(rep(p.z,1.5f))<.01f?.6f:1);}
  if(SC==31){al=.12f;if(p.x>1.5f&&p.x<1.82f&&p.y>-.01f)al=.42f*((fabsf(rep(p.z,.08f))<.02f)?.7f:1);if(p.y<-.5f)al=.05f;}}
 if(m==2){if(SC==30)al=.2f;if(SC==31){float g=mn(fabsf(rep(p.y,.15f)),fabsf(rep(p.z,.15f)));al=.3f*(g<.006f?.45f:1);if(p.y>3.3f)al=.06f;}}
 if(m==13&&SC==30)al=.32f;if(m==13&&SC==31)al=.55f;
 if(m==11&&SC==31)al=.1f;
 if(SC==31&&(VAR==1||VAR==2)&&m==13&&p.y>.5f&&p.y<.56f){al=.6f;if(fabsf(rep(p.z,.03f))<.004f)al=.2f;}
 if(SC==31&&VAR==3&&(m==13||m==11)&&p.y<.05f){float u=rep(p.x,.12f),v=rep(p.z,.12f);float ln=mn(fabsf(u-v),fabsf(u+v));al=(m==13?.62f:.12f)*(ln<.003f?.55f:1);}
 if(m==16)al=.1f;
 {float c=paint_s(p);if(c>0)al=mix(al,.95f,c);}
 return al;}
static float emis_s(v3 p,v3 r,int m){if(SC>=32)return emis_s2(p,r,m);
 if(m==23)return 4.0f*DOOR;if(SC==30&&(m==2||m==4||m==11)&&(VAR==7||VAR==13)){float c=paint_s(p);if(c>0)return c*(VAR==13?2.5f:.6f);}
 if(m==14){if(SC==30)return 1.6f*NEON;if(SC==31)return .9f;}
 if(m==16&&TRAINON>0){v3 q=V(p.x-3.55f,p.y,rep(p.z-TRAINZ,18.5f));if(q.x<-1.2f&&fabsf(q.y-1.05f)<.47f&&fabsf(rep(q.z,1.6f))<.62f&&fabsf(q.z)<8.6f)return 2.2f*TRAINON;}
 return 0;}
static void setup_s(float T){memset(&HERO,0,sizeof HERO);HERO.pos=V(0,1e3f,0);HERO.k=1;memset(&MAN,0,sizeof MAN);MAN.pos=V(0,1e3f,0);MAN.k=1;
 for(int i=0;i<4;i++){memset(&EXF[i],0,sizeof(Fig));EXF[i].pos=V(0,1e3f,0);EXF[i].k=1;}
 CROWD=0;CYAW=0;CYAWS=6.28f;CDEN=.8f;CCS=1.15f;DOOR=0;FILL=0;WSYM[0]=WSYM[1]=WSYM[2]=0;NIGHT=0;TRAINON=0;TRAINZ=0;SYM[0]=SYM[1]=SYM[2]=0;DDK=0;SLAP=0;NEON=1;CARDZ=0;
 #define ARMS(G) {(G).e[0]=V(-.22f,1.1f,.05f);(G).w[0]=V(-.24f,.82f,.08f);(G).e[1]=V(.22f,1.1f,.05f);(G).w[1]=V(.24f,.82f,.08f);}
 if(SC==30){CROWD=1;CR0=V(-4.0f,0,-7);CR1=V(4.0f,0,18);NEON=.92f+.08f*sinf(T*31)*sinf(T*7.7f)-(fmodf(T,1.7f)<.06f?.25f:0);
  if(VAR==0){CROWD=1;CR0=V(-4.0f,0,-7);CR1=V(4.0f,0,18);HERO.pos=V(-6.45f,.44f,0);ARMS(HERO);SLAP=2.6f*ss(.15f,1.3f,T);float z=eo(cl((T-.05f)/.35f,0,1));
   NEON=T<.12f?0:T<.2f?.6f:T<.27f?.1f:1;cam(V(-6.55f+HX*.03f,.95f+HY*.03f,.35f),V(-4.4f,.95f,-.1f),.04f,mix(2.4f,1.35f,z));NEARZ=1.3f;
   LI(V(-1.0f,6.8f,.5f),V(-4.4f,.8f,0),.9f,.7f,700*NEON,60*NEON,1);}
  if(VAR==1){HERO.pos=V(.3f,0,2.2f);HERO.cy=-1;HERO.sy=0;ARMS(HERO);float u=eo(T/1.3f);cam(V(.2f+HX*.3f,1.7f+.6f*u+HY*.3f,1.0f-6.5f*u),V(0,1.9f,12),.0f,1.35f);NEARZ=.8f;
   CYAWS=6.28f;}
  if(VAR==2){float a=.15f*T;cam(V(1.5f*cosf(a)+HX*.3f,6.4f+HY*.3f,3.0f+1.5f*sinf(a)),V(0,0,7.0f),.25f+.08f*T,1.25f);NEARZ=.0f;}
  if(VAR==3){CROWD=0;for(int i=0;i<4;i++){EXF[i].pos=V(-1.6f+i*.62f+.05f*sinf(i*3.f),0,3.0f+.12f*sinf(i*5.f));EXF[i].cy=1;EXF[i].sy=.05f*(i-1.5f);ARMS(EXF[i]);EXF[i].wp=i==0?218:i==1?67:i==2?101:199;}
   CDEN=.85f;CROWD=1;CR0=V(-4,0,4.5f);CR1=V(4,0,18);CYAW=3.14159f;CYAWS=1.2f;
   float u=T/1.6f;cam(V(-1.9f+2.0f*u+HX*.2f,1.45f+HY*.2f,1.75f),V(-1.4f+2.0f*u,1.25f,3.0f),.0f,1.6f);NEARZ=.0f;}
  if(VAR==4){CROWD=1;CR0=V(-4,0,4.5f);CR1=V(4,0,18);CYAW=0;CYAWS=6.28f;HERO.pos=V(0,0,2.6f);HERO.cy=1;HERO.sy=0;ARMS(HERO);HERO.bow=.02f;
   float z=ss(1.36f,1.49f,T);cam(V(.05f+HX*(1+2*hit(T,1.4f,7)),1.32f+HY*(1+2*hit(T,1.4f,7)),1.25f+.1f*T),V(0,1.27f,2.6f),.0f,mix(1.55f,2.4f,z));NEARZ=.0f;}
  if(VAR==5){float a=.2f*T;cam(V(.6f+HX*.2f,6.75f+HY*.2f,3.6f+.25f*T),V(-.3f,0,9.5f),.3f+.05f*T,1.3f);NEARZ=1.6f;}
  if(VAR==6){float v=.012f*sinf(T*90)*ss(.1f,.3f,T);cam(V(1.3f+HX*.3f,1.55f+HY*.3f,1.2f+.15f*T),V(.4f+v,6.0f+v,3.6f),.06f,1.5f);NEARZ=1.2f;CR0=V(-4,0,1.9f);}
  if(VAR==7){DOOR=ss(.08f,.7f,T)*.85f;CR0=V(-4,0,-7);CR1=V(4,0,17.5f);CYAW=0;CYAWS=.6f;float u=eo(T/1.4f);cam(V(.2f+HX*.3f,1.65f+HY*.3f,11.0f+1.6f*u),V(0,2.6f,20),.0f,1.45f+.1f*hit(T,.08f,6));NEARZ=1.4f;}
  if(VAR==8){FILL=.25f+.06f*T;cam(V(1.6f+HX*.2f,1.6f+HY*.2f,5.0f+.3f*T),V(0,5.2f,9),.08f,1.4f);NEARZ=1.3f;}
  if(VAR==9){FILL=.35f+.06f*T;cam(V(1.05f+HX*.1f,4.7f+HY*.1f,6.8f+.2f*T),V(0,5.0f,9),.05f,1.6f);NEARZ=0;}
  if(VAR==10){FILL=.4f+.12f*T;cam(V(1.3f+HX*.05f,6.8f+HY*.05f,7.7f+.1f*T),V(0,4.6f,9),.03f,1.7f);NEARZ=0;}
  if(VAR>=11){NIGHT=1;NEON=0;}
  if(VAR==11){CROWD=1;HERO.pos=V(-6.45f,.44f,0);ARMS(HERO);SLAP=0;cam(V(-6.5f+HX*.03f,.86f+HY*.03f,-.55f+.06f*T),V(-4.6f,.66f,.12f),.03f,1.45f+.05f*T);NEARZ=0;}
  if(VAR==12){CROWD=0;for(int i=0;i<4;i++){float a=3.14159f*ss(.15f+.22f*i,.9f+.22f*i,T);EXF[i].pos=V(-2.6f+i*1.05f+.2f*sinf(i*2.f),0,3.0f+1.3f*i-.25f*ss(.9f,2.0f,T));EXF[i].cy=cosf(a);EXF[i].sy=sinf(a);ARMS(EXF[i]);EXF[i].wp=1;}
   cam(V(-4.0f+HX*.1f,.95f+HY*.1f,-.2f+.15f*T),V(-1.0f,1.25f,5.0f),.02f,1.45f);NEARZ=1.0f;}
  if(VAR==13){CROWD=1;CR0=V(-4,0,4);CR1=V(4,0,17);for(int i=0;i<3;i++)WSYM[i]=ss(.05f+.22f*i,.1f+.22f*i,T);float z=.03f*(hit(T,.05f,8)+hit(T,.27f,8)+hit(T,.49f,8));
   cam(V(.2f+HX*.2f,1.7f+HY*.2f,8.0f+.4f*T+z*8),V(0,4.6f,20),.0f,1.35f);NEARZ=1.2f;}
  // lumiere principale : grande lampe au plafond, un peu derriere la camera (on lit les dos), neons en lumiere d'appoint
  if(VAR==1||VAR==2||VAR==5){LI(V(0,6.8f,19),V(0,0,4),.85f,.6f,VAR==1?1500:1400,VAR==1?110:90,1);}
  if(VAR==6)LI(V(-.6f,6.9f,6.5f),V(.4f,5.6f,3.6f),.9f,.7f,60,25,1);
  if(VAR==7)LI(V(0,2.2f,19.8f),V(0,1.2f,10),.4f,.0f,500*DOOR+5,120*DOOR+2,1);
  if(VAR>=8&&VAR<=10)LI(V(0,6.9f,9.3f),V(0,4.5f,9),.9f,.6f,VAR==10?1.5f+2*T:VAR==9?45:80,VAR==8?25:10,1);
  if(VAR==11)LI(V(0,2.2f,6),V(-3,.5f,0),.6f,.2f,900,60,1);if(VAR==12)LI(V(0,2.5f,19.5f),V(-2,.8f,2),.6f,.3f,600,40,1);
  if(VAR==13)LI(V(0,5.6f,19.0f),V(0,1.2f,9),.3f,.0f,40*(WSYM[0]+WSYM[1]+WSYM[2])+4,12*(WSYM[0]+WSYM[1]+WSYM[2]),1);
  if(VAR==3||VAR==4){LI(V(.6f,6.8f,12),V(0,0,3),.9f,.75f,900,90,1);LI(V(1.8f,3.2f,-1.2f),V(0,1.25f,2.8f),.8f,.5f,VAR==4?2.2f:2.6f,0,0);}
  if(!NIGHT&&VAR!=9&&VAR!=10)LI(V(0,6.9f,12),V(0,0,12),.6f,.2f,180,25,0);LI(V(0,3,-4),V(0,1,4),-2,-3,NIGHT?.15f:.5f,0,0);
  fogD=.035f;amb=.08f;bgG=0;TM=32;}
 if(SC==31){
  if(VAR==0){HERO.pos=V(.9f,0,2.0f);float a=-1.45f;HERO.cy=cosf(a);HERO.sy=sinf(a);ARMS(HERO);HERO.bow=.05f;TRAINON=1;TRAINZ=-30+28*T;
   cam(V(-1.35f+.15f*T+HX*.2f,1.05f+HY*.2f,-.4f+.25f*T),V(1.4f,1.25f,2.3f),.02f,1.45f);NEARZ=.9f;}
  if(VAR==1){MAN.pos=V(-2.15f,-.09f,4.2f);MAN.bow=-1.5708f;float u=T/1.5f;cam(V(.9f-.5f*u+HX*.15f,1.25f+HY*.15f,1.6f+.6f*u),V(-2.0f,.95f,4.4f),.0f,1.5f);NEARZ=1.0f;}
  if(VAR==2){MAN.pos=V(-2.15f,-.09f,4.2f);MAN.bow=-1.5708f;cam(V(-1.35f+HX*.05f,1.0f+HY*.05f,5.1f+.05f*T),V(-2.1f,.5f,4.95f),.0f,1.9f);NEARZ=.0f;}
  if(VAR==3){DDK=ss(.32f,.62f,T);cam(V(.2f+HX*.03f,.22f+HY*.03f,.55f+.03f*T),V(.55f,.0f,1.06f),.05f+.05f*hit(T,.32f,6),1.9f);NEARZ=.0f;}
  if(VAR==4){TRAINON=1;TRAINZ=-6;HERO.pos=V(.5f,0,2.25f);HERO.cy=1;HERO.sy=0;ARMS(HERO);
   SLAP=hit(T,.3f,5);float ty=.45f*(1-expf(-cl(T-.3f,0,9)*14))*(T>.3f);float a=ty;HERO.cy=cosf(a);HERO.sy=sinf(a);
   MAN.pos=V(.5f,0,3.05f);MAN.cy=-1;MAN.sy=0;ARMS(MAN);float s=ss(.05f,.3f,T);MAN.e[1]=mix3(V(.22f,1.1f,.05f),V(.5f,1.45f,-.1f),s*(1-ss(.3f,.5f,T)))  ;MAN.w[1]=mix3(V(.24f,.82f,.08f),mix3(V(.65f,1.55f,.1f),V(-.1f,1.62f,.55f),ss(.2f,.32f,T)),s);
   cam(V(-2.0f+HX*(1+3*SLAP),1.45f+HY*(1+3*SLAP),2.6f),V(.6f,1.5f,2.65f),.0f,1.75f);NEARZ=.0f;}
  if(VAR==5){HERO.pos=V(.6f,0,3.3f);HERO.cy=1;HERO.sy=0;HERO.e[0]=V(-.25f,1.1f,.12f);HERO.w[0]=V(-.3f,1.1f,.35f);HERO.e[1]=V(.25f,1.1f,.12f);HERO.w[1]=V(.3f,1.1f,.35f);HERO.bow=-.04f;
   cam(V(.4f+HX*.1f,1.3f+HY*.1f,.9f+.06f*T),V(.6f,1.9f,3.3f),.0f,1.35f);NEARZ=.0f;}
  if(VAR==6){float u=eo(T/1.4f);CARDZ=2.0f-.6f*u;cam(V(-.03f+HX*.05f,1.33f+HY*.05f,.95f),V(0,1.3f,3),.0f,1.6f+.3f*ss(.6f,1.5f,T));NEARZ=.0f;}
  if(VAR==7){CARDZ=1.35f;SYM[0]=ss(.38f,.44f,T);SYM[1]=ss(1.14f,1.2f,T);SYM[2]=ss(2.4f,2.46f,T);float z=.04f*(hit(T,.38f,8)+hit(T,1.14f,8)+hit(T,2.4f,8));
   cam(V(.003f+HX*.004f,1.3f+HY*.004f,1.35f-.2f+.012f*T+z*.3f),V(0,1.3f,1.35f),.0f,2.0f);NEARZ=.0f;}
  // lumiere principale : une lampe du plafond au-dessus de la scene ; la rame eclairee quand elle est la
  {v3 tg=VAR==1||VAR==2?V(-2.0f,.6f,4.5f):VAR==3?V(.55f,0,1.05f):VAR>=6?V(0,1.3f,CARDZ):V(.6f,.5f,2.5f);if(VAR!=5){LI(V(tg.x+.3f,3.3f,tg.z+(VAR==6?.6f:-.6f)),tg,.85f,.65f,VAR==7?14:VAR==6?6:VAR==3?18:VAR==4?20:80,VAR>=6?.8f:VAR==3?2:14,1);}}
  if(TRAINON>0)LI(V(2.3f,1.4f,VAR==4?2.6f:2.0f+8*sinf(T*.5f)),V(-2,1.2f,2.4f),.3f,-.3f,VAR==4?28:16,VAR==4?6:3,0);
  if(VAR>=6)LI(V(.3f,1.6f,CARDZ+1.6f),V(0,1.3f,CARDZ),.9f,.75f,VAR==7?.25f:6,VAR==7?0:25,1);
  if(VAR==6)LI(V(-.3f,1.45f,.5f),V(0,1.3f,CARDZ),.95f,.85f,.35f,0,0);
  if(VAR==5)LI(V(.7f,3.2f,5.2f),V(.6f,1.2f,3.0f),.85f,.6f,90,20,1);
  LI(V(0,2.5f,-3),V(0,1,4),-2,-3,.35f,0,0);
  fogD=.04f;amb=.06f;bgG=0;TM=30;}
 if(SC>=32)setup_s2(T);
}
static void notesS(float*im,float*dp,int n,float t0,float sp,v3 c,float s,float I){for(int i=0;i<n;i++){float a=(T-t0)*sp;if(a<0)continue;
 float y=c.y+1.6f*s-fmodf(a*(.35f+.2f*hash(i+3))+hash(i+9)*3.2f*s,3.2f*s);float r=i*1.3f+a*(1.5f+2*hash(i+4)),q=i*2.1f+a*1.7f;
 v3 p=V(c.x+s*(hash(i*5+1)*2-1)+.15f*sinf(q),y,c.z+s*(hash(i*5+2)*2-1)+.1f*cosf(r));v3 A=V(cosf(r)*.075f,sinf(q)*.02f,sinf(r)*.075f),B=V(-sinf(r)*.034f,cosf(q)*.03f,cosf(r)*.034f);
 v3 nn=nrm(crs(A,B));float lit=ss(1.6f,.2f,len(V(p.x-c.x,0,p.z-c.z)));quad(im,dp,p,A,B,I*(.05f+.6f*lit*powf(fabsf(dot(nn,nrm(V(.1f,1,.2f)))),1.5f)));}}
static void fx_s(float*im,float*dp){if(getenv("FOG0"))return;if(SC>=32){fx_s2(im,dp);return;}
 if(SC==30&&VAR>=8&&VAR<=10)notesS(im,dp,40,0,.5f,V(0,5.6f,9),.6f,1.0f);
 if(SC==30)dust(im,dp,VAR==0?V(-4.6f,1.2f,-1.2f):V(0,2.5f,4),VAR==0?.5f:3.0f,220,.3f);
 if(SC==31){if(VAR==0)notesS(im,dp,26,0,.6f,V(.8f,1.6f,2.0f),1.2f,.9f);if(VAR==5)notesS(im,dp,70,0,.35f,V(.6f,1.7f,3.3f),1.0f,1.2f);
  dust(im,dp,VAR>=6?V(0,1.3f,CARDZ+.5f):V(0,1.6f,3),VAR>=6?.3f:2.0f,180,.3f);}}
