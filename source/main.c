// Angel, Echoes of Oblivion — boucle principale, menus et scène 1 : « Le matin ». La scène 2 est dans cabinet.c, la 3 dans rue.c, la 4 dans boul.c et combat.c, les 5 et 6 dans soir.c, le chapitre 1 dans chap1.c. Jeu et univers : DidiKaria.
#include "jeu.h"
#ifdef AUTOTEST
static FILE*jl;void J(const char*f,...){va_list a;va_start(a,f);if(jl){vfprintf(jl,f,a);fputc('\n',jl);fflush(jl);}va_end(a);}
#endif
#define DTF (GX_TRANSFER_FLIP_VERT(0)|GX_TRANSFER_OUT_TILED(0)|GX_TRANSFER_RAW_COPY(0)|GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8)|GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8)|GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))
int etat=TITRE;float tEtat;Entrees In;Perso A,E_;
bool pause_,journal_;static int selP,selT,selM,selS;static bool neuve,confirme;static float tSauve;static bool sauveOk;
static int forme;static float mue;static bool mueFaite;      // mue : temps restant du changement de forme
float noir=1,noirBut=0;                      // fondu
static float porteA;static int tasse;               // 0 dans la main d'Elior, 1 sur le bureau
static int dossier;static float tBras;              // 0 sur l'étagère, 1 dans la main d'Angel, 2 rangé
static bool reveille,debout;bool camVite;static float tCine;
static int mPorte,mTasse,mBouil,mDossier,mDecor,mPalier,mDehors,mSoleil,mRayons;
bool dans(int x,int y,int w,int h){return In.touche&&In.tx>=x&&In.tx<x+w&&In.ty>=y&&In.ty<y+h;}
void va(int e){etat=e;tEtat=0;J("etat %d",e);}

static void entrees(void){
	hidScanInput();u32 d=hidKeysDown(),h=hidKeysHeld();circlePosition c;hidCircleRead(&c);touchPosition t;hidTouchRead(&t);memset(&In,0,sizeof In);
	float x=c.dx/150.f,z=-c.dy/150.f;if(h&KEY_DLEFT)x=-1;if(h&KEY_DRIGHT)x=1;if(h&KEY_DUP)z=-1;if(h&KEY_DDOWN)z=1;
	float n=hypotf(x,z);if(n<.2f)x=z=0;else if(n>1){x/=n;z/=n;}In.x=x;In.z=z;
	In.a=d&KEY_A;In.y=d&KEY_Y;In.start=d&KEY_START;In.haut=d&KEY_UP;In.bas=d&KEY_DOWN;In.gauche=d&KEY_LEFT;In.droite=d&KEY_RIGHT;In.touche=d&KEY_TOUCH;In.tient=h&KEY_TOUCH;In.b=d&KEY_B;In.x_=d&KEY_X;In.l=d&KEY_L;In.r=d&KEY_R;In.tx=t.px;In.ty=t.py;In.lt=h&KEY_L;In.rt=h&KEY_R;In.bt=h&KEY_B;}

static void place_(Perso*p,const char*pt){lieuPoint(pt,&p->x,&p->z,&p->a);p->vit=0;}
int formeA(void){return forme;}
void formeMet(int f){forme=f;mue=0;A.corps=corpsTenue(f);varMet("forme",f);}
bool mueEnCours(void){return mue>0;}
float mueForce(void){return mue>0?sinf((1.1f-mue)/1.1f*PI):0;}
void mueVers(int f){if(mue>0||f==forme)return;mue=1.1f;mueFaite=false;son(S_FORME,.6f);J("mue vers %d",f);}
// ------------------------------------------------------------------ parties
void noter(void){int n=var("scene");if(n==1||n==3||n==8){varMet("px",A.x*100);varMet("pz",A.z*100);varMet("pa",A.a*100);}varMet("vitesse",vitesseTexte);}
static void ferme(void){va(JEU);noter();sauve();}
static char lieuV[24];static void(*lieuF)(void);
void lieuDemande(const char*n,void(*f)(void)){snprintf(lieuV,24,"%s",n);lieuF=f;noir=noirBut=1;}
static void lieuIndices(void){mDecor=modele(&lieu.decor,"decor");mPalier=modele(&lieu.decor,"palier");mDehors=modele(&lieu.decor,"dehors");mSoleil=modele(&lieu.decor,"soleil");mRayons=modele(&lieu.decor,"rayons");}

// les lignes @action du fichier de textes
static void action(const char*a){
	J("action %s",a);
	if(!strcmp(a,"tasse")){tasse=1;son(S_TASSE,.6f);}
	else if(!strcmp(a,"reveil"))reveille=true;
	else if(!strcmp(a,"debout")){noir=1;noirBut=0;debout=true;A.dort=false;place_(&A,"reveil");place_(&E_,"elior");}
	else if(!strcmp(a,"vu_manuscrit"))varMet("vu_manuscrit",1);
	else if(!strcmp(a,"vu_microscope"))varMet("vu_microscope",1);
	else if(!strcmp(a,"vu_etagere")){varMet("vu_etagere",1);dossier=2;}
	else if(!strcmp(a,"apprend_forme"))varMet("forme_apprise",1);
	else if(!strcmp(a,"prend_dossier")){tBras=1.6f;son(S_PAGE,.6f);}
	else if(!strcmp(a,"a_la_porte")){if(forme!=FEMININE)mueVers(FEMININE);noir=1;noirBut=0;place_(&A,"porte_angel");place_(&E_,"porte_elior");A.a=-1.75f;}      // les cinématiques montrent la forme féminine
	else if(!strcmp(a,"sortir")){}
	else if(etat==SEUIL?!seuilAction(a):etat==SOIR?!soirAction(a):etat==BOUL?!boulAction(a):etat==RUE?!rueAction(a):!cabAction(a))J("ACTION inconnue %s",a);
	varMet("examens_matin",var("vu_manuscrit")+var("vu_microscope")+var("vu_etagere"));}
static void sort(void){va(SORTIE);son(S_PORTE,.7f);}
static void finPorte(void){if(strcmp(D.vers[D.sel],"porte_reste"))sort();}

static void examine(const char*id){
	const char*s=id;
	if(!strcmp(id,"etagere"))s=dossier==2?"etagere_vide":!var("forme_apprise")?"etagere":forme==MASCULINE?"etagere_prise":"etagere_trop_haut";
	if(!strcmp(id,"porte")){s=dossier!=2?"porte_dossier":var("examens_matin")<3?"porte_choix":"porte_sortie";A.vit=0;dialogue(s,!strcmp(s,"porte_dossier")?NULL:!strcmp(s,"porte_choix")?finPorte:sort);return;}
	A.vit=0;dialogue(s,NULL);}

static void scene1(void){      // remet la scène 1 à son début, sans toucher aux variables
	memset(&A,0,sizeof A);memset(&E_,0,sizeof E_);nAnciens=0;tenueAngel=0;textesLit("textes/prologue.txt");forme=FEMININE;mue=0;porteA=0;tasse=0;dossier=0;tBras=0;reveille=debout=false;tCine=0;pause_=journal_=false;D.on=false;D.nc=0;
	A.corps=&corpsAngel[forme];E_.corps=&corpsElior;A.x=2.10f;A.z=1.50f;A.a=0;A.dort=true;E_.x=4.35f;E_.z=2.60f;E_.a=-1.9f;noir=1;noirBut=0;camVite=true;}
static bool reglages,liste;static int selR,rejoue,partieAv=-1;
static void debut(void){scene1();va(CINE);musique("matin");}
static void reprise(void){scene1();A.dort=false;reveille=debout=true;tasse=1;forme=var("forme");A.corps=&corpsAngel[forme];A.x=var("px")/100.f;A.z=var("pz")/100.f;A.a=var("pa")/100.f;if(!lieuLibre(A.x,A.z,.22f))place_(&A,"reveil");place_(&E_,"elior");dossier=var("vu_etagere")?2:0;va(JEU);musique("matin");}
static void retourTitre(void){scene1();va(TITRE);musique("titre");}
static void lanceScene(void){int n=rejoue;varsVide();varMet("scene",n);varMet("forme_apprise",n>1);if(n==1)lieuDemande("appartement",debut);else if(n==2)cabEntre();else if(n==3)rueEntre();else if(n==4)rueReprend();else if(n==5)couloirEntre();else if(n==6)soirEntre();else{varMet("choix_helene",n==8?2:1);varMet("scene",8);chapReprend();}}
static void rejouer(int n){int p=var("pronom");if(partie>=0)partieAv=partie;rejoue=n;partie=-1;noir=1;noirBut=1;lanceScene();varMet("pronom",p);J("rejoue la scene %d",n);}      // sans toucher à la sauvegarde
static int nbRejoue(void){return var("scene")>=9?8:6;}      // le chapitre 1 ne se montre qu'une fois joué
static void titre(void){reglages=liste=false;selR=0;noir=1;noirBut=1;D.on=false;pause_=journal_=false;selP=0;lieuDemande("appartement",retourTitre);}
static bool desParties(void){for(int i=0;i<3;i++)if(resume_(i).pleine)return true;return false;}
static void continuer(int n){if(!charge(n))return;vitesseTexte=borne(var("vitesse"),20,90);son(S_VALIDE,.6f);noir=1;int c=var("scene");if(c<=1)lieuDemande("appartement",reprise);else if(c==2)cabEntre();else if(c==3)rueEntre();else if(c==4){if(var("boul")>=1&&var("boul")<4)boulEntre();else rueReprend();}else if(c==5)couloirEntre();else if(c==6)soirEntre();else if(c==8)chapReprend();else{va(FIN);noirBut=0;musique("matin");}}
static void nouvelle(void){int p=var("pronom");varsVide();varMet("pronom",p);varMet("scene",1);noir=1;lieuDemande("appartement",debut);}

// ------------------------------------------------------------------ mise à jour
void suit(float dt){float d=hypotf(A.x-E_.x,A.z-E_.z),v=0;
	if(d<.62f&&A.vit>.2f){float a=atan2f(E_.x-A.x,E_.z-A.z);lieuGlisse(&E_.x,&E_.z,sinf(a)*2.f*dt,cosf(a)*2.f*dt,.24f);}      // il laisse passer Angel
	static bool va_;if(d>2.1f)va_=true;if(d<1.35f)va_=false;
	if(va_){v=borne((d-1.1f)*2.2f,.6f,A.vit>2.8f?4.6f:2.5f);float a=atan2f(A.x-E_.x,A.z-E_.z),x=E_.x,z=E_.z;lieuGlisse(&E_.x,&E_.z,sinf(a)*v*dt,cosf(a)*v*dt,.24f);float m=hypotf(E_.x-x,E_.z-z)/dt;if(m>.2f)E_.a+=ecart(E_.a,atan2f(E_.x-x,E_.z-z))*(1-expf(-dt*9));E_.vit=m;}
	else{E_.vit=0;E_.a+=ecart(E_.a,atan2f(A.x-E_.x,A.z-E_.z))*(1-expf(-dt*3));}}
static void camera(float dt){
	Camera c;if(etat==RUE)rueCamera(&c);else if(etat==SEUIL)seuilCamera(&c);else if(etat==BOUL)boulCamera(&c);else if(etat==SOIR)soirCamera(&c);else if(etat==CAB)cabCamera(&c);else if(etat==TITRE||etat==PRONOM||etat==PARTIES||etat==FIN||etat==CHAPITRE){float s=sinf(temps*.12f);c=(Camera){4.4f+.5f*s,2.3f,8.7f,3.9f+.2f*s,1.25f,1.5f,40};}
	else if(etat==CINE){float k=doux(tCine/9);c=(Camera){mix(3.5f,2.95f,k),mix(1.95f,1.72f,k),mix(6.3f,5.5f,k),mix(2.6f,2.5f,k),mix(1.2f,1.17f,k),1.8f,34};}
	else{static int k;float x=A.x;if(!k||x<lieu.plan[k].x0-.25f||x>lieu.plan[k].x1+.25f)for(int i=0;i<lieu.np;i++)if(x>=lieu.plan[i].x0&&x<lieu.plan[i].x1)k=i;c=lieu.plan[k].c;c.cx+=(x-c.cx)*.22f;
		if(D.on&&!D.nc){float mx=(A.x+E_.x)/2,mz=(A.z+E_.z)/2;c.x=mix(c.x,mx,.45f);c.z=mix(c.z,mz+4.6f,.45f);c.y-=.25f;c.cx=mix(c.cx,mx,.6f);c.cz=mix(c.cz,mz,.5f);c.cy=.92f;}}      // on se rapproche pendant les dialogues
	float k=camVite?1:1-expf(-dt*(etat==RUE?9:3.2f));camVite=false;float*a=(float*)&cam,*b=(float*)&c;for(int i=0;i<7;i++)a[i]+=(b[i]-a[i])*k;}
static void ambiance(float dt){
	if(etat==RUE){rueAmbiance(dt);particulesMaj(dt);return;}
	if(etat==SEUIL){seuilAmbiance(dt);particulesMaj(dt);return;}
	if(etat==SOIR){soirAmbiance(dt);particulesMaj(dt);return;}
	if(etat==BOUL){boulAmbiance(dt);particulesMaj(dt);return;}
	if(etat==CAB){if(hasard(0,1)<dt*4)particule(hasard(1.8f,4.4f),hasard(.4f,2.3f),hasard(.4f,3.2f),hasard(-.05f,.05f),hasard(-.03f,.05f),hasard(-.03f,.05f),hasard(3,6),.011f,0xFFE8B8C0,T_ROND,true);particulesMaj(dt);return;}
	if(hasard(0,1)<dt*5)particule(hasard(1.2f,4.2f),hasard(.3f,2.3f),hasard(.5f,3.6f),hasard(-.05f,.05f),hasard(-.03f,.05f),hasard(-.03f,.05f),hasard(3,6),.011f,0xFFE8B8D0,T_ROND,true);
	if(hasard(0,1)<dt*6)particule(8.53f,1.10f,3.70f,hasard(-.12f,-.04f),hasard(.16f,.3f),hasard(-.03f,.03f),1.6f,.07f,0xFFFFFF38,T_HALO,false);
	if(tasse&&!debout&&hasard(0,1)<dt*4)particule(2.62f,.88f,2.28f,hasard(-.02f,.02f),hasard(.08f,.14f),0,1.6f,.035f,0xFFFFFF48,T_HALO,false);
	particulesMaj(dt);}
static void poseAssise(Pose*p,bool leve){*p=(Pose){0};p->bas=-.30f;p->lp[0]=p->lp[1]=1.45f;p->lk[0]=p->lk[1]=1.45f;float s=sinf(temps*1.5f);
	if(leve){p->tx=.10f+.01f*s;p->hx=-.06f;p->hy=.42f;p->ap[0]=.75f;p->ap[1]=.85f;p->ae[0]=1.0f;p->ae[1]=.95f;p->ar[0]=p->ar[1]=.12f;}
	else{p->tx=.92f+.015f*s;p->hx=.10f;p->hy=.75f;p->ap[0]=2.0f;p->ap[1]=2.1f;p->ae[0]=.95f;p->ae[1]=.75f;p->ar[0]=.35f;p->ar[1]=.25f;}}
bool mueJoue(float dt,Pose*p){
	if(mue<=0)return false;mue-=dt;if(!mueFaite&&mue<.55f){mueFaite=true;forme=!forme;A.corps=corpsTenue(forme);varMet("forme",forme);}
		poseRepos(p,temps);p->ar[0]=p->ar[1]=.55f;p->ap[0]=p->ap[1]=.1f;p->hx=-.22f;u32 c=forme?0xFF4030FF:0xFFA83CFF;for(int i=0;i<2;i++){float a=hasard(0,2*PI),r=hasard(.35f,.6f);particule(A.x+sinf(a)*r,hasard(0,.5f),A.z+cosf(a)*r,-sinf(a)*.2f,hasard(1.2f,2.6f),-cosf(a)*.2f,.7f,hasard(.03f,.07f),i?0xB060FFFF:c,T_HALO,true);}return true;}
static void joue(float dt){
	Pose p;const Pose*q=NULL;bool libre=etat==JEU&&!D.on&&mue<=0&&noir<.4f;
	if(etat==CINE){tCine+=dt;
		if(!debout){poseAssise(&p,reveille);q=&p;A.dort=!reveille;A.x=2.10f;A.z=1.50f;
			Pose e;const Pose*r=NULL;if(!persoVers(&E_,3.42f,2.10f,1.05f,dt))poseMarche(&e,E_.ph,.3f);else{poseRepos(&e,temps);E_.a+=ecart(E_.a,-1.35f)*(1-expf(-dt*4));if(tCine>2.2f&&!D.on)dialogue("matin_ouverture",ferme);}
			if(!tasse){e.ap[1]=.55f;e.ae[1]=1.15f;}else if(tCine<8&&!reveille&&D.a<6){e.ap[1]=1.1f;e.ae[1]=.4f;e.tx=.2f;}r=&e;if(E_.vit>0)E_.ph+=dt*5.4f;persoMaj(&E_,dt,r);persoMaj(&A,dt,q);return;}}
	if(libre){float v=hypotf(In.x,In.z);
		if(v>0){float a=atan2f(In.x,In.z);A.a+=ecart(A.a,a)*(1-expf(-dt*12));float x=A.x,z=A.z,s=v*2.35f;lieuGlisse(&A.x,&A.z,sinf(a)*s*dt,cosf(a)*s*dt,.22f);A.vit=hypotf(A.x-x,A.z-z)/dt;}else A.vit=0;
		int o=lieuObjet(A.x,A.z,A.a);if(o>=0&&(In.a||dans(12,182,144,46)))examine(lieu.obj[o].id);
		else if((In.y||dans(164,182,144,46))&&var("forme_apprise")){A.vit=0;mueVers(!forme);}
		else if(In.start)pause_=true;}
	else if(etat!=SORTIE)A.vit=0;
	if(etat==SORTIE){porteA=fminf(1.65f,porteA+dt*2.2f);if(tEtat>.7f){persoVers(&A,7.9f,A.z>.75f?.7f:-1.4f,1.5f,dt);if(tEtat>1.2f)persoVers(&E_,7.9f,E_.z>1.05f?1.f:-1.4f,1.5f,dt);}if(tEtat>2.4f)noirBut=1;if(tEtat>3.6f&&!*lieuV)cabEntre();}
	else if(etat==JEU){if(!D.on)suit(dt);else{E_.vit=0;if(!A.dort)E_.a+=ecart(E_.a,atan2f(A.x-E_.x,A.z-E_.z))*(1-expf(-dt*4));if(!strcmp(D.qui,"Angel")||!strcmp(D.qui,"Elior"))if(mue<=0&&tBras<=0&&hypotf(A.x-E_.x,A.z-E_.z)<3)A.a+=ecart(A.a,atan2f(E_.x-A.x,E_.z-A.z)*.5f)*(1-expf(-dt*4));}}
	if(mueJoue(dt,&p))q=&p;
	if(tBras>0){tBras-=dt;poseRepos(&p,temps);A.a+=ecart(A.a,PI)*(1-expf(-dt*14));if(tBras>.7f){p.ap[1]=2.85f;p.ae[1]=.05f;p.hx=-.4f;p.ar[1]=.05f;}else{p.ap[1]=.7f;p.ae[1]=1.2f;}q=&p;if(tBras<.95f&&!dossier)dossier=1;}
	else if(dossier==1){poseRepos(&p,temps);p.ap[1]=.6f;p.ae[1]=1.2f;q=&p;}
	persoMaj(&A,dt,q);persoMaj(&E_,dt,NULL);}

// ------------------------------------------------------------------ dessin
static int d0,d1,d2,d3;
static void ombre(float x,float z,float r){static const u8 o[4]={20,4,16,150};float a[3]={r,0,0},b[3]={0,0,-r};dynQuad(x,.03f,z,a,b,T_HALO,o);}
static void prepare(void){ // ombres, transparences, lumières
	dynDebut();if(etat==CAB){cabOmbres(ombre);d0=dynPos();particulesPrepare(false);d1=dynPos();particulesPrepare(true);d2=d3=dynPos();return;}
	float x[3]={1,0,0},z[3]={0,0,-1};
	if(etat==RUE)rueOmbres(ombre);else if(etat==BOUL)boulOmbres(ombre);else if(etat==SOIR)soirOmbres(ombre);else if(etat==SEUIL)seuilOmbres(ombre);else if(etat==CHAPITRE||etat==FIN){}else{u8 o[4]={20,4,16,150};
#define SOL(X,Y,Z,R,T,C) {float dx[3]={x[0]*(R),0,0},dz[3]={0,0,z[2]*(R)};dynQuad(X,Y,Z,dx,dz,T,C);}
	SOL(A.x,.03f,A.z,.42f*A.corps->taille,T_HALO,o);SOL(E_.x,.028f,E_.z,.42f,T_HALO,o);}
	d0=dynPos();particulesPrepare(false);d1=dynPos();particulesPrepare(true);
	if(mue>0){float k=1-mue/1.1f,r=.75f*doux(k*3);u8 c[4]={forme?255:255,forme?70:170,forme?60:80,(u8)(230*fminf(1,mue*3))};float a=temps*2.2f,dx[3]={cosf(a)*r,0,sinf(a)*r},dz[3]={sinf(a)*r,0,-cosf(a)*r};dynQuad(A.x,.05f,A.z,dx,dz,T_CERCLE,c);
		c[3]*=.6f;float D_[3];droiteCamera(D_);float e=1.15f*sinf(k*PI),dd[3]={D_[0]*e*.8f,0,D_[2]*e*.8f},h[3]={0,e,0};dynQuad(A.x,.95f,A.z,dd,h,T_HALO,c);}
	d2=dynPos();if(etat==RUE)rueReperes();if(etat==BOUL)boulLueurs();if(etat==SOIR)soirLueurs();if(etat==SEUIL)seuilLueurs();
	if(etat==JEU&&!D.on&&mue<=0){int i=lieuObjet(A.x,A.z,A.a);if(i>=0){} for(int k=0;k<lieu.no;k++){char v[24];snprintf(v,24,"vu_%s",lieu.obj[k].id);if(var(v))continue;float s=.075f+.012f*sinf(temps*4+k)+(k==i?.035f:0);float D_[3];droiteCamera(D_);float dd[3]={D_[0]*s,0,D_[2]*s},h[3]={0,s,0};static const float Y[4]={1.25f,2.52f,1.58f,2.05f};u8 c[4]={255,214,120,k==i?255:190};dynQuad(lieu.obj[k].rx,Y[k&3],lieu.obj[k].rz+.12f,dd,h,T_HALO,c);dd[0]*=.45f;dd[2]*=.45f;h[1]*=.45f;dynQuad(lieu.obj[k].rx,Y[k&3],lieu.obj[k].rz+.13f,dd,h,T_ROND,c);}}
	d3=dynPos();}
void porteFermee(void){C3D_Mtx m=place(lieu.porte,0,0,0,1);tampon(&objets);lumiere(.36f,.32f,.40f,.16f,.12f,.10f);dessine(&objets,mPorte,&m);m=place(8.67f,.93f,3.70f,.5f,1);dessine(&objets,mBouil,&m);}      // l'appartement, le soir
static void scene3D(float iod){
	renduDebut(iod);C3D_Mtx m;if(etat==CHAPITRE||etat==FIN)return;if(etat==RUE||etat==BOUL||etat==SOIR||etat==SEUIL){if(etat==RUE)rueDessine();else if(etat==SEUIL)seuilDessine();else if(etat==BOUL)boulDessine();else soirDessine();melangeAlpha(1);tamponDyn();dynDessine(0,d1);melangeAdditif(1);dynDessine(d1,d2);dynDessine(d2,d3);return;}
	Mtx_Identity(&m);tampon(&lieu.decor);lumiere(1,1,1,0,0,0);
	dessine(&lieu.decor,mDehors,&m);if(porteA>0)dessine(&lieu.decor,mPalier,&m);dessine(&lieu.decor,mDecor,&m);
	tampon(&objets);lumiere(.80f,.74f,.78f,.22f,.18f,.14f);
	m=place(lieu.porte,0,0,porteA,1);dessine(&objets,mPorte,&m);
	if(etat==CAB){cabDessine();}else{m=place(8.67f,.93f,3.70f,.5f,1);dessine(&objets,mBouil,&m);
	if(tasse){m=place(2.62f,.775f,2.28f,-.6f,1);dessine(&objets,mTasse,&m);}
	if(!dossier){m=place(4.65f,2.09f,.26f,.12f,1);dessine(&objets,mDossier,&m);}
	lumiere(.66f,.60f,.68f,.40f,.35f,.30f);lampe(2.1f,1.7f,.6f,5.5f,.42f,.30f,.16f);
	if(etat!=TITRE&&etat!=PRONOM&&etat!=PARTIES&&etat!=FIN){
		if(E_.z>-1.35f)persoDessine(&E_,1);
		tampon(&objets);if(!tasse){m=E_.main;Mtx_RotateX(&m,1.6f,true);Mtx_Translate(&m,0,-.02f,.03f,true);dessine(&objets,mTasse,&m);}
		float g=mue>0?sinf((1.1f-mue)/1.1f*PI):0;if(g>0)teinte(1,1,1,.75f*g,.50f*g,.55f*g);if(A.z>-1.35f)persoDessine(&A,1+.03f*g);teinte(1,1,1,0,0,0);tampon(&objets);
		if(dossier==1){m=A.main;Mtx_RotateX(&m,1.5f,true);Mtx_Translate(&m,0,-.10f,.05f,true);dessine(&objets,mDossier,&m);}}}
	melangeAlpha(1);tamponDyn();if(etat!=TITRE&&etat!=PRONOM&&etat!=PARTIES&&etat!=FIN)dynDessine(0,d0);dynDessine(d0,d1);
	melangeAdditif(1);Mtx_Identity(&m);tampon(&lieu.decor);dessine(&lieu.decor,mRayons,&m);melangeAdditif(.20f);dessine(&lieu.decor,mSoleil,&m);
	melangeAdditif(1);tamponDyn();dynDessine(d1,d2);dynDessine(d2,d3);}
static const char*SCENES[10]={"","Le matin","Le cabinet","Rue des Tilleuls","Le fragment","Ailleurs","Le soir","Fin du prologue","Une place vide","Suite du chapitre 1"};
static void carton(const char*a,const char*b,float d){float o=fminf(1,tEtat)*fminf(1,(d-tEtat)*1.5f);rect(0,16,176*doux(o),42,COUL(28,13,26,(int)(200*o)));txt(14,20,1,COUL(255,244,236,(int)(255*o)),GAUCHE,0,"%s",a);txt(14,38,1,COUL(226,178,96,(int)(255*o)),GAUCHE,0,"%s",b);}
static void haut2D(void){
	if(etat==TITRE||etat==PARTIES)logo(8,14,1,etat==TITRE?doux(tEtat):1);
	if(etat==CAB){cabHaut();if(!D.on&&tEtat<3.5f&&var("cab")<2)carton("Le cabinet","Neuf heures",3.5f);}
	if(etat==PRONOM){rect(0,0,400,240,COUL(20,8,20,150));portrait(136,46,128,"Angel",FEMININE,0,false);txt(200,178,2,CLAIR,CENTRE,0,"Comment le jeu doit-il parler d’Angel ?");txt(200,204,1,GRIS,CENTRE,0,"Tu pourras changer d’avis dans le menu Pause.");}
	if(etat==RUE){rueHaut();if(!D.on&&tEtat<4&&!var("rue"))carton("Rue des Tilleuls","Onze heures",4);if(rueMatin()&&!D.on&&tEtat<3&&!var("matin2"))carton("Une place vide","Le lendemain",3);}
	if(etat==CHAPITRE)chapHaut();
	if(etat==SEUIL){seuilHaut();if(!D.on&&tEtat<3&&!var("seuil"))carton("Une place vide","Le lendemain",3);}
	if(etat==BOUL){boulHaut();if(!D.on&&tEtat<3&&var("boul")==1&&!var("note_boul"))carton("Le fragment",lieu.nom,3);}
	if(etat==SOIR){soirHaut();if(!D.on&&tEtat<(var("scene")==5?2.4f:1.6f)&&!var("soir_vu"))carton(SCENES[var("scene")],var("scene")==5?"Un couloir":"Vingt et une heures",var("scene")==5?2.4f:1.6f);}
	if(etat==JEU||etat==CINE||etat==RUE||etat==BOUL||etat==SOIR||etat==SEUIL)bulle(D.on&&mue>.5f?!forme:forme);
	if(etat==JEU&&!D.on&&tEtat<4.5f)carton("Le matin",lieu.nom,4.5f);
	if(etat==FIN){rect(0,0,400,240,FOND);logo(8,34,1,doux((tEtat-.6f)*.6f));if(tEtat>2.6f){txt(200,174,2,CLAIR,CENTRE,0,var("scene")==9?"Chapitre 1 : à suivre":"Fin du prologue");txt(200,198,.9f,OR_,CENTRE,0,var("scene")==9?"Prochaine scène : les archives":"Ensuite : chapitre 1");}}
	if(pause_||journal_)rect(0,0,400,240,COUL(20,8,20,150));
	if(noir>.01f)rect(0,0,400,240,COUL(14,5,12,(int)(255*noir)));}
void bouton(int x,int y,int w,int h,bool actif,const char*k,const char*t){cadre(x,y,w,h,actif?ROUGE_:0xFF2A1826,actif?OR_:0xFF4C3850);if(k){C2D_DrawCircleSolid(x+22,y+h/2,.5f,12,actif?OR_:0xFF4C3850);txt(x+22,y+h/2-8,1,FOND,CENTRE,0,"%s",k);txt(x+42,y+h/2-11,2,actif?CLAIR:0xFF7C6C80,GAUCHE,0,"%s",t);}else txt(x+w/2,y+h/2-11,2,actif?CLAIR:GRIS,CENTRE,0,"%s",t);}
static bool menuT;static C3D_RenderTarget*tG,*tD,*tB;
void conversation(void){txt(16,9,1,OR_,GAUCHE,0,"Conversation");rect(16,29,288,1,0xFF4C3850);if(D.on)for(int i=0,n=nAnciens-1;i<n;i++){float y=35+i*60;if(*anciens[i].qui)txt(16,y,.9f,OR_,GAUCHE,0,"%s",anciens[i].qui);txt(16,y+(*anciens[i].qui?16:0),.9f,GRIS,GAUCHE,288,"%s",anciens[i].t);}if(D.on)txt(304,216,.9f,0xFF7C6C80,DROITE,0,"A : continuer     R : avance rapide");}
static void ecranBas(void){
	C2D_TargetClear(tB,FOND);C2D_SceneBegin(tB);
	if(journal_){journalBas();return;}
	if(pause_&&reglages){static const char*V[3]={"lente","normale","rapide"};int v=vitesseTexte<35?0:vitesseTexte<60?1:2;txt(160,6,2,OR_,CENTRE,0,"Réglages");char b[64];
		for(int i=0;i<5;i++){if(i==0)snprintf(b,64,"Parler d’Angel : %s",var("pronom")?"elle":"il");if(i==1)snprintf(b,64,"Vitesse du texte : %s",V[v]);if(i==4)strcpy(b,"Retour");bool j=i==2||i==3;bouton(40,34+i*40,240,34,i==selP,NULL,j?"":b);
			if(j){int n=i==2?volMus:volBruit;txt(54,40+i*40,2,i==selP?CLAIR:GRIS,GAUCHE,0,"%s",i==2?"Musique":"Bruitages");for(int k=0;k<4;k++)rect(178+k*23,45+i*40+(3-k)*2,17,12-(3-k)*2,k<n?OR_:0xFF4C3850);}}return;}
	if(pause_){txt(160,6,2,OR_,CENTRE,0,"Pause");char b[64];
		for(int i=0;i<4;i++){if(i==0)strcpy(b,"Reprendre");if(i==1)strcpy(b,partie<0?"Scène rejouée : rien à sauver":tSauve<=0?"Sauvegarder":sauveOk?"Partie sauvegardée":"Échec : carte SD ?");if(i==2)strcpy(b,"Réglages");if(i==3)strcpy(b,"Retour au titre");bouton(40,44+i*44,240,34,i==selP,NULL,b);}return;}
	if(etat==TITRE){static bool des;static float vu=-9;if(tEtat<vu||vu<0)des=desParties();vu=tEtat;txt(160,30,2,CLAIR,CENTRE,0,"Prologue et début du chapitre 1");txt(160,56,1,GRIS,CENTRE,0,"Version %s",VERSION);
		menuT=des;if(des)bouton(60,90,200,40,selM==0,NULL,"Continuer");bouton(60,des?138:112,200,40,!des||selM==1,NULL,"Nouvelle partie");txt(160,214,1,ETEINT,CENTRE,0,"Un jeu de DidiKaria");return;}
	if(etat==PARTIES){static Resume R[3];static float vu=9;if(tEtat<vu)for(int i=0;i<3;i++)R[i]=resume_(i);vu=tEtat;
		if(confirme){txt(160,60,2,CLAIR,CENTRE,0,"Effacer la partie %d ?",selS+1);txt(160,86,1,GRIS,CENTRE,0,"Elle sera remplacée par la nouvelle.");bouton(24,130,130,40,selM==0,NULL,"Non");bouton(166,130,130,40,selM==1,NULL,"Oui");return;}
		txt(160,6,2,OR_,CENTRE,0,"%s",neuve?"Où jouer ?":"Quelle partie ?");
		for(int i=0;i<3;i++){int y=36+i*56;bool u=neuve||R[i].pleine;cadre(16,y,288,50,i==selS?ROUGE_:0xFF2A1826,i==selS?OR_:TRAIT);txt(30,y+5,2,u?CLAIR:ETEINT,GAUCHE,0,"Partie %d",i+1);if(!R[i].pleine)txt(30,y+29,1,ETEINT,GAUCHE,0,"Vide");else{txt(30,y+29,1,GRIS,GAUCHE,0,"%s",SCENES[(int)borne(R[i].scene,0,9)]);txt(292,y+9,1,OR_,DROITE,0,"%d h %02d",R[i].minutes/60,R[i].minutes%60);txt(292,y+29,1,GRIS,DROITE,0,"Angel : %s",R[i].pronom?"elle":"il");}}
		bouton(100,208,120,28,false,NULL,"Retour");return;}
	if(etat==CAB){cabBas();return;}
	if(etat==PRONOM){static const char*N[2]={"il","elle"};static const char*X[2]={"« Il est prêt. »","« Elle est prête. »"};for(int i=0;i<2;i++){bouton(22+i*142,72,134,84,i==selT,NULL,"");txt(89+i*142,88,2,i==selT?CLAIR:GRIS,CENTRE,0,"%s",N[i]);txt(89+i*142,122,.95f,i==selT?0xFFA0D0F0:0xFF7C6C80,CENTRE,0,"%s",X[i]);}txt(160,184,.95f,GRIS,CENTRE,0,"Ce choix ne dépend pas de la forme d’Angel.");return;}
	if(etat==FIN&&liste){txt(160,6,2,OR_,CENTRE,0,"Quelle scène ?");{int n=nbRejoue(),h=n>6?40:48;for(int i=0;i<n;i++)bouton(10+(i%2)*152,34+(i/2)*h,148,h-6,i==selR,NULL,i==6?"Le pain d’Hélène":i==7?"Hélène à l’aube":SCENES[i+1]);}txt(160,nbRejoue()>6?189:184,.9f,GRIS,CENTRE,0,"Ta partie sauvegardée ne change pas.");bouton(100,206,120,28,false,NULL,"Retour");return;}
	if(etat==FIN){txt(160,58,2,CLAIR,CENTRE,0,"Merci d’avoir joué.");txt(160,84,1,GRIS,CENTRE,0,"Notes dans le journal : %d",journalNb());if(tEtat>2.6f){int k=0;if(var("scene")==7)bouton(60,108,200,36,selR==k++,NULL,"Chapitre 1");bouton(60,150,200,36,selR==k++,NULL,"Rejouer une scène");bouton(60,192,200,36,selR==k,NULL,"Retour au titre");}return;}
	if(etat==CHAPITRE)return;
	if(D.on&&D.nc){txt(160,18,2,OR_,CENTRE,0,"%s",etat==SOIR||(etat==RUE&&rueMatin())?"Que lui dire ?":etat==SEUIL?"De quoi lui parler ?":"Que faire ?");for(int i=0;i<D.nc;i++)bouton(24,50+i*46,272,38,i==D.sel,NULL,D.choix[i]);return;}
	if(etat==RUE){rueBas();return;}if(etat==BOUL){boulBas();return;}if(etat==SOIR){soirBas();return;}if(etat==SEUIL){seuilBas();return;}
	if(D.on||etat!=JEU){conversation();return;}
	// en jeu : ce qu'il reste à regarder, puis les deux boutons
	txt(16,6,2,CLAIR,GAUCHE,0,"Le matin");txt(304,10,.9f,GRIS,DROITE,0,"START : pause");rect(16,29,288,1,OR_);
	static const char*L[3]={"Le manuscrit","L’étagère haute","Le microscope"},*K[3]={"vu_manuscrit","vu_etagere","vu_microscope"};
	for(int i=0;i<3;i++){bool v=var(K[i]);float y=42+i*24;cadre(18,y,16,16,v?ROUGE_:FOND,v?OR_:0xFF7C6C80);if(v){C2D_DrawLine(21,y+8,CLAIR,25,y+12,CLAIR,2,.5f);C2D_DrawLine(25,y+12,CLAIR,31,y+4,CLAIR,2,.5f);}txt(42,y-2,2,v?GRIS:CLAIR,GAUCHE,0,"%s",L[i]);}
	txt(16,120,.95f,OR_,GAUCHE,288,"%s",dossier==2?"Le dossier est prêt. Rejoins la porte quand tu veux.":var("forme_apprise")?"Change de forme pour atteindre l’étagère.":"Regarde ce que tu veux, dans l’ordre que tu veux.");
	int o=lieuObjet(A.x,A.z,A.a);txt(84,162,.9f,GRIS,CENTRE,0,"%s",o>=0?lieu.obj[o].nom:"");bouton(12,182,144,46,o>=0,"A",o>=0&&!strcmp(lieu.obj[o].id,"porte")?"Sortir":"Regarder");
	bouton(164,182,144,46,var("forme_apprise"),"Y",var("forme_apprise")?"Changer":"...");if(var("forme_apprise"))txt(236,162,.9f,GRIS,CENTRE,0,"%s",forme?"Forme : 1,95 m":"Forme : 1,64 m");}

#ifdef AUTOTEST
#include "robot.h"
#endif
static void menus_(void){
	if(etat==FIN&&partie<0&&partieAv>=0){int p=partieAv;partieAv=-1;if(charge(p))vitesseTexte=borne(var("vitesse"),20,90);J("retour a la partie %d, scene %d",p,var("scene"));}      // la relecture est finie
	if(journal_){journalMaj();return;}
	if(pause_&&reglages){if(In.haut){selP=(selP+4)%5;son(S_BIP,.4f);}if(In.bas){selP=(selP+1)%5;son(S_BIP,.4f);}bool ok=In.a;for(int i=0;i<5;i++)if(dans(40,34+i*40,240,34)){selP=i;ok=true;}
		if(In.start||In.b||(ok&&selP==4)){reglages=false;selP=2;son(S_PAGE,.4f);return;}
		int d=ok||In.droite?1:In.gauche?-1:0;if(d&&selP<4){if(selP==0)varMet("pronom",!var("pronom"));if(selP==1){int v=vitesseTexte<35?0:vitesseTexte<60?1:2;v=(v+d+3)%3;vitesseTexte=v==0?26:v==1?42:80;}if(selP>1){int*n=selP==2?&volMus:&volBruit;*n+=d;if(*n>4)*n=ok?0:4;if(*n<0)*n=0;}son(S_VALIDE,.5f);}return;}
	if(pause_){if(In.haut){selP=(selP+3)%4;son(S_BIP,.4f);}if(In.bas){selP=(selP+1)%4;son(S_BIP,.4f);}bool ok=In.a;for(int i=0;i<4;i++)if(dans(40,44+i*44,240,34)){selP=i;ok=true;}
		if(In.start||In.b){pause_=false;selP=0;return;}
		if(ok){son(S_VALIDE,.5f);if(selP==0)pause_=false;if(selP==1&&partie>=0){noter();sauveOk=sauve();tSauve=1.6f;}if(selP==2){reglages=true;selP=0;}else if(selP==3)titre();}return;}
	if(etat==TITRE&&tEtat>.6f){
		if(menuT&&(In.haut||In.bas)){selM^=1;son(S_BIP,.4f);}int c=In.a||In.start?(menuT?selM:1):-1;if(menuT&&dans(60,90,200,40))c=0;if(dans(60,menuT?138:112,200,40))c=1;
		if(c>=0){son(S_VALIDE,.6f);neuve=c;confirme=false;selS=0;Resume q;if(neuve){while(selS<2&&(q=resume_(selS)).pleine)selS++;if(resume_(selS).pleine)selS=0;}else while(selS<2&&!resume_(selS).pleine)selS++;va(PARTIES);}}
	else if(etat==PARTIES&&tEtat>.2f){
		if(confirme){if(In.gauche||In.droite){selM^=1;son(S_BIP,.4f);}int c=In.a?selM:In.b?0:-1;if(dans(24,130,130,40))c=0;if(dans(166,130,130,40))c=1;if(c>=0){son(S_VALIDE,.5f);confirme=false;if(c){partie=selS;selT=0;va(PRONOM);}}return;}
		if(In.haut){selS=(selS+2)%3;son(S_BIP,.4f);}if(In.bas){selS=(selS+1)%3;son(S_BIP,.4f);}if(In.b||dans(100,208,120,28)){son(S_PAGE,.4f);selM=0;va(TITRE);return;}
		bool ok=In.a;for(int i=0;i<3;i++)if(dans(16,36+i*56,288,50)){selS=i;ok=true;}
		if(ok){bool plein=resume_(selS).pleine;if(!neuve){if(plein)continuer(selS);else son(S_BIP,.5f);}else if(plein){confirme=true;selM=0;son(S_BIP,.5f);}else{son(S_VALIDE,.5f);partie=selS;selT=0;va(PRONOM);}}}
	else if(etat==PRONOM&&tEtat>.3f&&!*lieuV){if(In.b){va(PARTIES);return;}if(In.gauche||In.droite||In.haut||In.bas){selT^=1;son(S_BIP,.4f);}bool ok=In.a;for(int i=0;i<2;i++)if(dans(22+i*142,72,134,84)){selT=i;ok=true;}if(ok){son(S_VALIDE,.6f);varMet("pronom",selT);nouvelle();}}
	else if(etat==CAB&&!D.on){if(cabMenus())memset(&In,0,sizeof In);}
	else if((etat==CINE||etat==JEU||etat==CAB||etat==RUE||etat==BOUL||etat==SOIR||etat==SEUIL)&&D.on){
		if(D.nc){if(In.haut){D.sel=(D.sel+D.nc-1)%D.nc;son(S_BIP,.4f);}if(In.bas){D.sel=(D.sel+1)%D.nc;son(S_BIP,.4f);}bool ok=In.a;for(int i=0;i<D.nc;i++)if(dans(24,50+i*46,272,38)){D.sel=i;ok=true;}if(ok)dialogueSuite();}
		else{static float r;r=In.rt?r+1/30.f:0;if((In.a||In.touche||(r>.35f&&fmodf(r,.12f)<1/30.f))&&noir<.5f&&mue<=0)dialogueSuite();}memset(&In,0,sizeof In);}
	else if(etat==CHAPITRE)chapMaj();
	else if(etat==RUE)rueMenus();else if(etat==BOUL)boulMenus();
	else if(etat==FIN&&tEtat>2.8f&&!*lieuV){
		if(liste){int o=selR;if(In.gauche||In.droite)selR^=1;int nb=nbRejoue(),h=nb>6?40:48;if(In.haut)selR=(selR+nb-2)%nb;if(In.bas)selR=(selR+2)%nb;if(o!=selR)son(S_BIP,.4f);if(In.b||dans(100,206,120,28)){liste=false;selR=0;son(S_PAGE,.4f);return;}bool ok=In.a;for(int i=0;i<nb;i++)if(dans(10+(i%2)*152,34+(i/2)*h,148,h-6)){selR=i;ok=true;}if(ok){int n=selR+1;son(S_VALIDE,.6f);liste=false;selR=0;rejouer(n);}return;}
		int ch=var("scene")==7,nb=2+ch;if(In.haut||In.bas){selR=(selR+(In.bas?1:nb-1))%nb;son(S_BIP,.4f);}int c=In.a||In.start?selR+!ch:-1;if(ch&&dans(60,108,200,36))c=0;if(dans(60,150,200,36))c=1;if(dans(60,192,200,36))c=2;if(c==0){son(S_VALIDE,.6f);selR=0;chapEntre();}if(c==1){liste=true;selR=0;son(S_VALIDE,.5f);}if(c==2)titre();}}

// une touche qui sert à un menu ne doit pas servir aussi au jeu dans la même image
static void menus(void){bool p=pause_||journal_;int e=etat;if(*lieuV){memset(&In,0,sizeof In);return;}menus_();if(p||e!=etat)memset(&In,0,sizeof In);}

int main(void){
	osSetSpeedupEnable(true);gfxInitDefault();gfxSet3D(true);
#ifdef AUTOTEST
	jl=fopen("sdmc:/echoes_test.txt","w");
#endif
	donneesInit();
	C3D_Init(0x80000);C2D_Init(2048);
	tG=C3D_RenderTargetCreate(240,400,GPU_RB_RGBA8,GPU_RB_DEPTH24_STENCIL8);tD=C3D_RenderTargetCreate(240,400,GPU_RB_RGBA8,GPU_RB_DEPTH24_STENCIL8);C3D_RenderTargetSetOutput(tG,GFX_TOP,GFX_LEFT,DTF);C3D_RenderTargetSetOutput(tD,GFX_TOP,GFX_RIGHT,DTF);tB=C2D_CreateScreenTarget(GFX_BOTTOM,GFX_LEFT);
	renduInit();persoInit();interfaceInit();sonInit();actionTexte=action;
	lieuLit("appartement");lieuIndices();
	mPorte=modele(&objets,"porte");mTasse=modele(&objets,"tasse");mBouil=modele(&objets,"bouilloire");mDossier=modele(&objets,"dossier");
	varMet("scene",0);retourTitre();J("pret, memoire lineaire libre %lu Ko",(unsigned long)linearSpaceFree()/1024);
	u64 av=svcGetSystemTick();
	while(aptMainLoop()){
		u64 n=svcGetSystemTick();float dt=borne((n-av)/(float)SYSCLOCK_ARM11,.001f,.05f);av=n;
		entrees();if((hidKeysHeld()&(KEY_START|KEY_SELECT))==(KEY_START|KEY_SELECT))break;
#ifdef AUTOTEST
		dt=1/30.f;robot();
#endif
		menus();tSauve-=dt;if(!pause_&&!journal_){static float sec;if(etat==CINE||etat==JEU||etat==CAB||etat==RUE||etat==BOUL||etat==SOIR||etat==SEUIL){sec+=dt;if(sec>=1){sec-=1;varMet("secondes",var("secondes")+1);}}temps+=dt;tEtat+=dt;if(etat==CINE||etat==JEU||etat==SORTIE)joue(dt);if(etat==CAB)cabJoue(dt);if(etat==RUE)rueJoue(dt);if(etat==BOUL)boulJoue(dt);if(etat==SOIR)soirJoue_(dt);if(etat==SEUIL)seuilJoue(dt);dialogueMaj(dt);ambiance(dt);camera(dt);}
		noir+=borne(noirBut-noir,-dt*1.3f,dt*1.3f);musiqueMaj(dt);prepare();interfaceImage();
		float sl=osGet3DSliderState(),iod=sl*.11f;C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		if(*lieuV&&noir>=1){char n[24];strcpy(n,lieuV);*lieuV=0;if(!lieuLit(n))J("LIEU absent %s",n);lieuIndices();lieuF();}      // ici, l'image précédente est finie : on peut changer de décor
		for(int o=0;o<(sl>0?2:1);o++){C3D_RenderTarget*c=o?tD:tG;C3D_RenderTargetClear(c,C3D_CLEAR_ALL,0x180D1CFF,0);C3D_FrameDrawOn(c);scene3D(o?iod:-iod);C2D_Prepare();C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);C2D_SceneTarget(c);C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_SRC_ALPHA,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);haut2D();C2D_Flush();}
		C2D_Prepare();ecranBas();C3D_FrameEnd(0);
	}
	sonFin();C2D_Fini();C3D_Fini();donneesFin();gfxExit();return 0;}
