// Prologue, scène 5 : « Ailleurs, Nox », puis scène 6 : « Le soir ». var("scene") dit laquelle ; tout se passe dans l'état SOIR.
#include "jeu.h"
static Paquet pN;static Corps corpsNox;static Perso N;static bool pret;static C2D_SpriteSheet shSoir;
static int mPorte,mFrag,mTel,mComb,mVerre,mBord,mDome,mNeons,mDeco,mAbat,mNuit,neutre,souriant;
static char plan[16];static int et;static float t_,porte_,tBar,photo,glisse,coupPhoto;static int nBar;static bool assis,assisE,sonne,tel,serieux,fini_,glisse_;static float tSonne;
static bool ailleurs(void){return var("scene")==5;}
static void cadrer(const char*p){snprintf(plan,16,"%s",p);camVite=true;}
static void commun(void){
	if(!pret){pret=true;paquetLit(&pN,"persos/nox.bin");corpsNox=corps(&pN,"n_",.99f,.236f);souriant=corpsNox.tete;neutre=modele(&pN,"n_neutre");mPorte=modele(&pN,"porte");mFrag=modele(&pN,"fragment");mTel=modele(&pN,"tel");mComb=modele(&pN,"combine");mVerre=modele(&pN,"verre");mBord=modele(&pN,"bord");mDome=modele(&pN,"dome");portraitsCabinet();portraitsNox();}
	textesLit("textes/soir.txt");nAnciens=0;tenueAngel=0;D.on=false;D.nc=0;pause_=journal_=false;et=0;t_=0;fini_=false;memset(&A,0,sizeof A);memset(&E_,0,sizeof E_);memset(&N,0,sizeof N);E_.corps=&corpsElior;N.corps=&corpsNox;
	mDeco=modele(&lieu.decor,"decor");va(SOIR);noir=1;noirBut=0;}
// ------------------------------------------------ scène 5
static void suite(void){et++;t_=0;J("nox %d",et);}
static void chargeNox(void){
	commun();mNeons=modele(&lieu.decor,"neons");lieuPoint("nox",&N.x,&N.z,&N.a);A.corps=corpsTenue(FEMININE);A.z=E_.z=99;corpsNox.tete=souriant;porte_=1;serieux=false;cadrer("loin");musique("couloir");sauve();}
void couloirEntre(void){varMet("scene",5);lieuDemande("couloir",chargeNox);}
static void noxJoue(float dt){
	Pose p;const Pose*q=NULL;t_+=dt;poseRepos(&p,temps);p.hx=.02f;p.ap[0]=.10f;N.vit=0;
	if(et==0){q=&p;if(!D.on&&t_>2.4f&&noir<.1f){t_=-99;dialogue("nox_porte",suite);}}                                // il regarde la porte
	else if(et==1){ // deux doigts posés dessus : elle s'efface, sans un bruit
		if(t_<dt*1.5f){cadrer("touche");musique("");}bool la=persoVers(&N,1.42f,13.62f,1.1f,dt);
		static float tt;if(!la)tt=0;else{tt+=dt;N.a+=ecart(N.a,PI-.35f)*(1-expf(-dt*6));poseRepos(&p,temps);float k=doux(tt/.7f)*(1-doux((tt-3.3f)/.7f));p.ap[1]=1.42f*k;p.ae[1]=mix(.22f,.10f,k);p.ar[1]=-.10f*k;p.hx=.02f;q=&p;porte_=1-doux((tt-1.3f)/1.5f);
			if(porte_>.02f&&porte_<.98f)for(int i=0;i<3;i++){float x=hasard(1.25f,2.35f),y=hasard(.1f,2.25f);particule(x,y,13.f+hasard(-.05f,.05f),(1.62f-x)*.8f,(1.42f-y)*.8f,.25f,hasard(.7f,1.2f),hasard(.02f,.07f),i?0x1A0E24E0:0x8040D0FF,T_HALO,!i);}
			if(tt>4.4f)suite();}}
	else if(et==2){ // il se détourne ; derrière lui, un déclic
		if(t_<dt*1.5f)cadrer("marche");if(t_>.5f&&t_<9){if(persoVers(&N,1.12f,16.9f,1.15f,dt)&&t_<8.5f)t_=9;}
		if(t_>=9.f&&porte_<1&&t_>9.25f){porte_=1;son(S_DECLIC,1);J("declic");}if(t_>11.4f&&!D.on){t_=-99;dialogue("nox_impoli",suite);}
		if(t_<0||t_>9){poseRepos(&p,temps);p.hy=t_<0?.42f:0;p.hx=t_>9.3f?-.02f:.03f;q=&p;}}
	else if(et==3){ // il revient, s'accroupit
		if(persoVers(&N,1.36f,13.66f,1.5f,dt)){N.a+=ecart(N.a,PI-.55f)*(1-expf(-dt*6));static float bas;if(t_<90){t_=100;bas=0;cadrer("bas");}bas+=dt;float b=doux(bas/1.1f);p.bas=-.40f*b;p.lp[0]=1.40f*b;p.lp[1]=.50f*b;p.lk[0]=1.80f*b;p.lk[1]=1.75f*b;p.tx=.30f*b;p.hx=.30f*b;p.ap[0]=.95f*b;p.ae[0]=.9f*b;p.ap[1]=.55f*b;p.ae[1]=.35f*b;q=&p;if(bas>2&&!D.on&&!fini_){fini_=true;dialogue("nox_encore",suite);}}}
	else if(et==4){q=&N.p;if(t_>.8f){noir=noirBut=1;}if(t_>2.2f&&!sonne){sonne=true;soirEntre();}}
	persoMaj(&N,dt,q);}
// ------------------------------------------------ scène 6
static void libre_(void){plan[0]=0;camVite=true;varMet("soir_vu",1);sauve();}
static void retour(void){plan[0]=0;sauve();}
static void finPhoto(void){fini_=true;noirBut=1;musique("");}
static void photo_(void){photo=.01f;coupPhoto=0;son(S_PAGE,.6f);sonne=tel=false;dialogue("soir_photo",finPhoto);}
static void appelFin(void){dialogue("appel_fin",photo_);}
static void appel(void){dialogue("soir_appel",appelFin);}
static void chargeSoir(void){
	commun();mAbat=modele(&lieu.decor,"abat");mNuit=modele(&lieu.decor,"dehors");A.corps=corpsTenue(var("forme"));formeMet(var("forme"));lieuPoint("angel",&A.x,&A.z,&A.a);lieuPoint("elior",&E_.x,&E_.z,&E_.a);
	nBar=2;tBar=photo=glisse=coupPhoto=0;assis=assisE=sonne=tel=glisse_=false;plan[0]=0;if(!var("soir_vu"))strcpy(plan,"table");camVite=true;musique("soir");sauve();if(!shSoir)shSoir=C2D_SpriteSheetLoad(chemin("photo_soir.t3x"));J("memoire lineaire libre %lu Ko",(unsigned long)linearSpaceFree()/1024);}
void soirEntre(void){varMet("scene",6);lieuDemande("soir",chargeSoir);}
bool soirAction(const char*a){
	if(!strncmp(a,"plan ",5)){if(!strcmp(a+5,"libre"))plan[0]=0;else cadrer(a+5);return true;}
	if(!strcmp(a,"serieux")){corpsNox.tete=neutre;cadrer("fin");return true;}
	if(!strcmp(a,"barriere")){nBar=3;tBar=.01f;cadrer("verre");son(S_BARRIERE,.6f);return true;}
	if(!strcmp(a,"assis")){assisE=true;noir=1;lieuPoint("elior_assis",&E_.x,&E_.z,&E_.a);cadrer("epaules");return true;}
	if(!strcmp(a,"sonne")){sonne=true;tSonne=0;cadrer("tel");return true;}
	if(!strcmp(a,"decroche")){sonne=false;tel=true;son(S_TEL,.4f);return true;}
	if(!strcmp(a,"silence")){musique("");return true;}
	if(!strcmp(a,"glisse")){glisse_=true;return true;}
	return false;}
static int objet(void){return D.on||*plan||assis?-1:lieuObjet(A.x,A.z,A.a);}
static void assieds(void){assis=true;noir=1;noirBut=0;if(formeA()!=FEMININE)formeMet(FEMININE);lieuPoint("angel_assis",&A.x,&A.z,&A.a);lieuPoint("elior",&E_.x,&E_.z,&E_.a);dialogue("soir_table",appel);}
static void pose(Pose*p,bool elior){float s=sinf(temps*1.5f+(elior?2:0));*p=(Pose){0};p->bas=elior?-.38f:-.30f;p->lp[0]=p->lp[1]=1.45f;p->lk[0]=p->lk[1]=1.45f;p->tx=.08f+.012f*s;p->hx=-.02f;p->ap[0]=p->ap[1]=.62f;p->ae[0]=p->ae[1]=1.0f;p->ar[0]=p->ar[1]=.05f;
	if(elior){p->hy=-.40f;p->tz=.05f;}else{p->hy=assisE?.32f:.55f;p->hx=.03f;if(assisE)p->tz=-.05f;if(tel){p->ap[1]=.75f;p->ae[1]=2.45f;p->ar[1]=.50f;p->hy=-.05f;p->hx=.04f;p->tz=0;}else if(sonne){p->hy=-.35f;p->hx=.18f;}}}
static void soirJoue(float dt){
	Pose p,r;const Pose*q=NULL,*e=NULL;t_+=dt;if(tBar>0)tBar+=dt;if(photo>0)photo+=dt;if(glisse_)glisse+=dt;
	if(!var("soir_vu")&&!D.on&&t_>1.6f&&noir<.1f&&!assis)dialogue("soir_entree",libre_);
	if(sonne&&(tSonne-=dt)<=0){tSonne=2.8f;son(S_SONNE,.5f);}
	if(fini_&&noir>=1){fini_=false;varMet("scene",7);sauve();va(FIN);noirBut=0;noir=1;musique("titre");return;}
	if(assis){pose(&p,false);q=&p;if(assisE){pose(&r,true);e=&r;}else{poseRepos(&r,temps);r.hx=.12f;if(tBar>0&&tBar<1.4f){float k=doux(tBar/.25f)*(1-doux((tBar-.9f)/.4f));r.ap[1]=1.25f*k;r.ae[1]=.35f;}e=&r;}persoMaj(&A,dt,q);persoMaj(&E_,dt,e);return;}
	bool libre=!D.on&&!*plan&&!mueEnCours()&&noir<.4f;
	if(libre){float v=hypotf(In.x,In.z);if(v>.05f){A.a+=ecart(A.a,atan2f(In.x,In.z))*(1-expf(-dt*11));float x=A.x,z=A.z,s=v*(In.bt?3.4f:2.3f);lieuGlisse(&A.x,&A.z,In.x/v*s*dt,In.z/v*s*dt,.22f);A.vit=hypotf(A.x-x,A.z-z)/dt;}else A.vit=0;
		int o=objet();if(o>=0&&(In.a||dans(8,194,98,40))){A.vit=0;const char*id=lieu.obj[o].id;if(!strcmp(id,"table"))assieds();else dialogue(!strcmp(id,"fenetre")?"soir_fenetre":"soir_manuscrit",retour);}else if(In.y||dans(214,194,98,40)){A.vit=0;mueVers(!formeA());}else if(In.x_||dans(111,194,98,40)){journal_=true;son(S_PAGE,.5f);}else if(In.start||dans(236,2,80,26))pause_=true;}
	else A.vit=0;
	E_.vit=0;E_.a+=ecart(E_.a,hypotf(A.x-E_.x,A.z-E_.z)<2.6f?atan2f(A.x-E_.x,A.z-E_.z):-1.6f)*(1-expf(-dt*3));      // Elior reste près de la table
	if(mueJoue(dt,&r))q=&r;persoMaj(&A,dt,q);persoMaj(&E_,dt,NULL);}
void soirJoue_(float dt){if(ailleurs())noxJoue(dt);else soirJoue(dt);}
// ------------------------------------------------ image
void soirCamera(Camera*c){
	*c=lieu.plan[0].c;if(*plan)for(int i=0;i<lieu.np;i++)if(!strcmp(lieu.plan[i].id,plan))*c=lieu.plan[i].c;
	if(ailleurs()){if(!strcmp(plan,"loin")){float k=doux((tEtat-.5f)/9);c->z=mix(24.5f,21.2f,k);}if(!strcmp(plan,"fin")){float k=doux(t_>0&&t_<90?1:.5f);c->x-=.05f*k;}return;}
	if(*plan)return;
	static int k;float x=A.x;if(k>2||x<lieu.plan[k].x0-.25f||x>lieu.plan[k].x1+.25f)for(int i=0;i<3;i++)if(x>=lieu.plan[i].x0&&x<lieu.plan[i].x1)k=i;*c=lieu.plan[k].c;c->cx+=(x-c->cx)*.22f;}
void soirOmbres(void(*o)(float,float,float)){if(ailleurs()){o(N.x,N.z,.46f);if(porte_>.6f)o(1.8f,13.f,.62f);return;}if(!assis)o(A.x,A.z,.42f*A.corps->taille);if(!assisE)o(E_.x,E_.z,.42f);}
static void halo(float x,float y,float z,float s,u8 r,u8 g,u8 b,float a){float d[3];droiteCamera(d);float dd[3]={d[0]*s,0,d[2]*s},h[3]={0,s,0};u8 c[4]={r,g,b,(u8)(255*borne(a,0,1))};dynQuad(x,y,z,dd,h,T_HALO,c);}
void soirLueurs(void){
	if(ailleurs()){for(int z=3;z<30;z+=4)halo(1.8f,2.9f,z,.75f,150,150,215,.30f);
		if(et==1&&porte_<1&&porte_>0){float s=sinf(porte_*PI);halo(N.main.r[0].w,N.main.r[1].w,N.main.r[2].w-.06f,.26f*s,150,70,230,.9f*s);for(int i=-1;i<2;i+=2){float l=.080f*i*1.2f,sa=sinf(N.a),ca=cosf(N.a);halo(N.x+ca*l+sa*.25f,1.70f,N.z-sa*l+ca*.25f,.07f,150,70,230,.8f*s);}}return;}
	halo(5.24f,1.98f,3.45f,.62f,255,190,100,.30f);halo(2.88f,1.16f,2.15f,.34f,255,180,90,.30f);halo(5.22f,.84f,3.62f,.13f+.012f*sinf(temps*2.4f),130,170,255,.34f);
	if(tBar>0&&tBar<1)halo(5.22f,.86f,3.62f,.55f*doux(tBar*3),90,255,160,.8f*(1-tBar));
	if(sonne&&!tel)halo(4.92f,.86f,3.86f,.16f,255,120,90,.4f+.3f*sinf(temps*20));
	if(!D.on&&!*plan&&!assis&&!mueEnCours()){int o=objet();for(int k=0;k<lieu.no;k++){char v[32];snprintf(v,32,"vu_soir_%s",lieu.obj[k].id);if(var(v))continue;static const float Y[3]={1.25f,1.85f,1.42f};float s=(k==o?.15f:.105f)+.014f*sinf(temps*4+k);halo(lieu.obj[k].rx,Y[k%3]+.03f*sinf(temps*2.2f+k),lieu.obj[k].rz+.14f,s,255,214,120,k==o?1:.8f);}}}
static void noxDessine(void){
	C3D_Mtx m;Mtx_Identity(&m);brouillard(9,24,.97f,0xFF140C10);tampon(&lieu.decor);lumiere(1,1,1,0,0,0);dessine(&lieu.decor,mDeco,&m);dessine(&lieu.decor,mNeons,&m);
	float zl=3+4*floorf((N.z-1)/4);lumiere(.46f,.44f,.56f,.34f,.33f,.42f);lampe(1.8f,2.6f,zl,3.6f,.30f,.30f,.42f);persoDessine(&N,1);
	tampon(&pN);lumiere(.52f,.50f,.60f,.30f,.30f,.36f);m=place(1.8f,0,13,0,1);if(porte_>=1)dessine(&pN,mPorte,&m);else if(porte_>.01f){melangeAlpha(porte_);dessine(&pN,mPorte,&m);}
	coupe(0,0);}
void soirDessine(void){
	if(ailleurs()){noxDessine();return;}
	C3D_Mtx m;Mtx_Identity(&m);tampon(&lieu.decor);lumiere(1,1,1,0,0,0);dessine(&lieu.decor,mNuit,&m);dessine(&lieu.decor,mDeco,&m);dessine(&lieu.decor,mAbat,&m);
	porteFermee();tampon(&pN);lumiere(.62f,.52f,.52f,.40f,.32f,.24f);m=place(4.92f,.755f,3.86f,-.35f,1);dessine(&pN,mTel,&m);if(!tel){m=place(4.92f,.865f,3.86f,-.35f,1);Mtx_RotateZ(&m,PI/2,true);Mtx_RotateY(&m,PI/2,true);dessine(&pN,mComb,&m);}
	lumiere(1,1,1.1f,.3f,.3f,.3f);m=place(5.22f,.835f+.006f*sinf(temps*2),3.62f,temps*.4f,1.15f);dessine(&pN,mFrag,&m);
	lumiere(.42f,.36f,.44f,.34f,.27f,.24f);lampe(5.24f,1.9f,3.6f,3.6f,.62f,.42f,.22f);persoDessine(&E_,1);float g=mueForce();if(g>0)teinte(1,1,1,.75f*g,.50f*g,.55f*g);persoDessine(&A,1+.03f*g);teinte(1,1,1,0,0,0);
	tampon(&pN);if(tel){m=place(A.main.r[0].w+.03f,A.main.r[1].w+.03f,A.main.r[2].w+.05f,0,1.15f);Mtx_RotateZ(&m,.30f,true);dessine(&pN,mComb,&m);}
	lumiere(1,1,1,0,0,0);melangeAlpha(1);m=place(5.22f,.752f,3.62f,0,1);dessine(&pN,mVerre,&m);dessine(&pN,mBord,&m);
	melangeAdditif(.34f);for(int i=0;i<nBar;i++){float k=i==2?doux(tBar/.5f):1,r=(.21f+.055f*i)*k*(1+.012f*sinf(temps*2+i*2));m=place(5.22f,.755f,3.62f,temps*(i&1?-.3f:.25f),r);Mtx_Scale(&m,1,1.12f,1);dessine(&pN,mDome,&m);}}
void soirAmbiance(float dt){
	if(ailleurs()){if(hasard(0,1)<dt*5)particule(hasard(.4f,3.2f),hasard(.4f,2.7f),hasard(11,20),hasard(-.03f,.03f),hasard(-.05f,.01f),hasard(-.03f,.03f),hasard(4,6),.010f,0xB8B8E890,T_ROND,true);return;}
	if(hasard(0,1)<dt*4)particule(hasard(4.2f,6.3f),hasard(.9f,1.9f),hasard(2.8f,4.4f),hasard(-.04f,.04f),hasard(-.02f,.05f),0,hasard(3,5),.010f,0xFFD8A0B0,T_ROND,true);}
// ------------------------------------------------ écrans
void soirHaut(void){
	if(photo>0){float k=doux(glisse/2.6f),z=mix(.56f,.80f,k),cx=mix(384,520,k),cy=mix(250,330,k),o=doux(photo/.8f);rect(0,0,400,240,COUL(14,6,12,(int)(255*o)));if(shSoir){C2D_ImageTint t;C2D_AlphaImageTint(&t,o);C2D_DrawImageAt(C2D_SpriteSheetGetImage(shSoir,0),200-cx*z,mix(98,92,k)-cy*z,.5f,&t,z,z);}return;}
	int o=objet();if(!ailleurs()&&o>=0&&noir<.4f){cadre(110,206,180,26,COUL(28,13,26,220),OR_);txt(200,209,2,CLAIR,CENTRE,0,"%s",lieu.obj[o].nom);}}
void soirBas(void){
	if(ailleurs()||D.on||*plan||assis||photo>0){if(!ailleurs()||D.on)conversation();return;}
	txt(16,6,2,CLAIR,GAUCHE,0,"Le soir");txt(304,10,1,GRIS,DROITE,0,"START : pause");rect(16,29,288,1,OR_);static const char*L[2]={"Le manuscrit","La fenêtre"},*K[2]={"vu_soir_manuscrit","vu_soir_fenetre"};
	for(int i=0;i<2;i++){bool v=var(K[i]);float y=46+i*26;cadre(18,y,16,16,v?ROUGE_:FOND,v?OR_:ETEINT);if(v){C2D_DrawLine(21,y+8,CLAIR,25,y+12,CLAIR,2,.5f);C2D_DrawLine(25,y+12,CLAIR,31,y+4,CLAIR,2,.5f);}txt(42,y-2,2,v?GRIS:CLAIR,GAUCHE,0,"%s",L[i]);}
	txt(16,112,1,OR_,GAUCHE,288,"Quand tu veux, va t’asseoir à la table.");txt(16,166,1,GRIS,GAUCHE,0,"B : courir");int o=objet();bouton(8,194,98,40,o>=0,"A",o>=0&&!strcmp(lieu.obj[o].id,"table")?"Table":"Voir");bouton(111,194,98,40,true,"X","Notes");bouton(214,194,98,40,true,"Y","Forme");}
#ifdef AUTOTEST
void soirRobot(void){
	static int k,bl;if(ailleurs()||*plan||assis||noir>.2f||mueEnCours()||!var("soir_vu"))return;static const struct{float x,z;const char*id;}R[]={{3.6f,1.6f,NULL},{2.95f,.85f,"fenetre"},{3.7f,2.0f,NULL},{3.6f,5.2f,NULL},{1.05f,4.95f,"manuscrit"},{3.6f,5.2f,NULL},{5.2f,4.5f,"table"}};if(k>6)return;
	float dx=R[k].x-A.x,dz=R[k].z-A.z,d=hypotf(dx,dz);if(d>.12f&&++bl<400){In.x=dx/d*fminf(1,d*3);In.z=dz/d*fminf(1,d*3);return;}if(bl>=400)J("ROBOT bloque soir %d en %.2f %.2f",k,A.x,A.z);bl=0;
	if(R[k].id){for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,R[k].id))A.a=atan2f(lieu.obj[i].rx-A.x,lieu.obj[i].rz-A.z);int o=objet();if(o<0||strcmp(lieu.obj[o].id,R[k].id))J("ROBOT soir : %s hors de portee",R[k].id);else In.a=true;}k++;}
#endif
