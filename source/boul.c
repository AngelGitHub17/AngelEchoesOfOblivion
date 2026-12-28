// Prologue, scène 4 : « Le fragment ». La boulangerie en deux versions superposées, les Clients de cendre, l'éclat derrière le comptoir.
#include "jeu.h"
enum{POUSSE,VISITE,COMBAT,FRAGMENT,DEHORS};          // var("boul")
static Paquet pK;static Corps corpsK[2];static bool pret;static int mP,mB,mPd,mBd,mE[2],mPain,mFrag;
static char plan[16];static float tLeve,tSalut,tPains,tEteint,tRamasse,tLettres,tCourse;static bool fini_;
static const char*L1="« Tu as déjà oublié une fois. »",*L2="« Tu oublieras encore. »";
static void etape(int e){varMet("boul",e);varMet("scene",4);noter();sauve();J("boulangerie etape %d",e);}
static void coupeNoire(const char*p){noir=1;noirBut=0;camVite=true;snprintf(plan,16,"%s",p);}
static void finVisite(void){plan[0]=0;camVite=true;sauve();}
static void combat_(void){plan[0]=0;musique("cendre");}
static void finCombat(void);
static void versCombat(void){combat_();combatDebut(finCombat);}
static void leve(void){ // les silhouettes sortent du sol
	etape(COMBAT);coupeNoire("leve");A.x=1.9f;A.z=6.4f;A.a=PI-.55f;E_.x=6.2f;E_.z=6.6f;E_.a=PI+.55f;A.vit=E_.vit=0;tLeve=0;
	static const float X[3]={2.8f,4.05f,5.3f},Z[3]={4.35f,4.1f,4.35f};for(int i=0;i<3;i++){Perso*p=&clients[i];memset(p,0,sizeof*p);p->corps=&corpsK[i==1];p->muet=true;p->x=X[i];p->z=Z[i];p->y=-2.2f;p->cligne=1e9f;}
	dialogue("clients_leve",versCombat);}
static void ardoises(void){finVisite();if(var("vu_ardoise_propre")&&var("vu_ardoise_brulee"))dialogue("ardoise_deux",leve);}
static void entree(void){finVisite();varMet("note_boul",1);noter();sauve();}
// ------------------------------------------------ après le combat
static void courir(void){coupeNoire("general");tCourse=.01f;A.x=3.3f;A.z=4.4f;E_.x=4.7f;E_.z=4.1f;A.a=E_.a=0;}
static void lettres(void){tLettres=.01f;}
static void fragment(void){etape(FRAGMENT);musique("fournil");coupeNoire("fragment");if(formeA()!=FEMININE)formeMet(FEMININE);A.x=3.62f;A.z=1.55f;A.a=-PI/2;E_.x=5.3f;E_.z=1.75f;E_.a=-PI/2;A.vit=E_.vit=0;for(int i=0;i<3;i++)clients[i].z=99;tRamasse=0;dialogue("fragment_vu",lettres);}
static void finCombat(void){coupeNoire("salut");musique("fournil");for(int i=0;i<3;i++){clients[i].a=0;clients[i].vit=0;}dialogue("combat_fin",fragment);}
static void charge_(void){
	tailleurCharge();costumeCharge();
	if(!pret){pret=true;paquetLit(&pK,"persos/cendre.bin");corpsK[0]=corps(&pK,"ce_",.97f,.262f);corpsK[1]=corps(&pK,"cf_",.86f,.228f);mPain=modele(&pK,"pain");mFrag=modele(&pK,"fragment");}
	mP=modele(&lieu.decor,"p");mB=modele(&lieu.decor,"b");mPd=modele(&lieu.decor,"pdev");mBd=modele(&lieu.decor,"bdev");mE[0]=modele(&lieu.decor,"pe0");mE[1]=modele(&lieu.decor,"pe1");
	textesLit("textes/boulangerie.txt");nAnciens=0;tenueAngel=1;D.on=false;D.nc=0;pause_=journal_=false;
	memset(&A,0,sizeof A);memset(&E_,0,sizeof E_);E_.corps=&corpsElior;lieuPoint("angel",&A.x,&A.z,&A.a);lieuPoint("elior",&E_.x,&E_.z,&E_.a);for(int i=0;i<3;i++){memset(&clients[i],0,sizeof(Perso));clients[i].corps=&corpsK[i==1];clients[i].z=99;}
	formeMet(var("forme"));plan[0]=0;tLeve=tSalut=tPains=tEteint=tRamasse=tLettres=tCourse=0;fini_=false;limite=4;stabilite=100;
	va(BOUL);noir=1;noirBut=0;camVite=true;musique("fournil");int e=var("boul");if(e<VISITE)e=VISITE;
	if(e==VISITE&&!var("note_boul"))strcpy(plan,"entree");else if(e==COMBAT)leve();else if(e>=FRAGMENT)fragment();
	J("memoire lineaire libre %lu Ko",(unsigned long)linearSpaceFree()/1024);}
void boulEntre(void){if(var("boul")<VISITE)etape(VISITE);varMet("scene",4);lieuDemande("boulangerie",charge_);}
bool boulAction(const char*a){
	if(!strncmp(a,"plan ",5)){snprintf(plan,16,"%s",strcmp(a+5,"libre")?a+5:"");camVite=true;return true;}
	if(!strcmp(a,"leve")){tLeve=.01f;son(S_SUIE,.8f);return true;}
	if(!strcmp(a,"salut")){tSalut=.01f;return true;}
	if(!strcmp(a,"pains")){tPains=.01f;strcpy(plan,"pains");camVite=true;return true;}
	if(!strcmp(a,"ramasse")){tRamasse=.01f;son(S_FRAGMENT,.6f);return true;}
	if(!strcmp(a,"eteint")){tEteint=.01f;strcpy(plan,"eteint");camVite=true;musique("");return true;}
	return false;}
static int objet(void){return D.on||*plan?-1:lieuObjet(A.x,A.z,A.a);}
static void examine(const char*id){A.vit=0;if(!strcmp(id,"pain")){strcpy(plan,"pain");camVite=true;dialogue(id,finVisite);}else if(!strcmp(id,"suie")){strcpy(plan,"suie");camVite=true;dialogue(id,finVisite);}else{strcpy(plan,"ardoise");camVite=true;dialogue(id,ardoises);}}
static void clientsJoue(float dt){
	if(tLeve>0)tLeve+=dt;if(tSalut>0)tSalut+=dt;if(tPains>0)tPains+=dt;
	for(int i=0;i<3;i++){Perso*p=&clients[i];if(p->z>20)continue;Pose o={0};float s=sinf(temps*1.9f+i*2);o.tx=.07f;o.tz=.05f*s;o.hx=.16f;o.ap[0]=o.ap[1]=.10f;o.ae[0]=o.ae[1]=.35f;const Pose*q=&o;
		if(!strcmp(plan,"leve")){float k=doux((tLeve-.25f*i)/1.9f);p->y=mix(-2.2f,0,k);o.hx=mix(.7f,.16f,k);o.tx=mix(.35f,.07f,k);if(tLeve>.25f*i&&k<1&&hasard(0,1)<.7f){float a=hasard(0,2*PI);particule(p->x+.3f*sinf(a),.05f,p->z+.3f*cosf(a),sinf(a)*.2f,hasard(.3f,1.1f),cosf(a)*.2f,hasard(.5f,1),hasard(.05f,.12f),0x281C24C0,T_HALO,false);}}
		else if(tPains>0){float t=tPains-.55f*i;if(t>.9f){float tx=p->z<7.1f?p->x:4;if(persoVers(p,p->z<7.1f?tx:4,p->z<7.1f?7.2f:9,1.15f,dt)&&p->z>8.9f)p->z=99;if(p->z>20)continue;poseMarche(&o,p->ph+=dt*5.2f,.4f);o.hx=.1f;o.ap[1]=.75f;o.ae[1]=1.1f;}else if(t>0){o.ap[1]=1.2f;o.ae[1]=.5f;}}
		else if(tSalut>0){float k=doux(tSalut/.7f)*(1-doux((tSalut-2.2f)/.8f));o.tx=mix(.05f,.75f,k);o.hx=mix(.1f,.35f,k);o.ap[0]=o.ap[1]=.2f*k;}
		persoMaj(p,dt,q);}}
static void fragmentJoue(float dt){
	Pose p;const Pose*q=NULL;if(tRamasse>0)tRamasse+=dt;
	if(tEteint>0){static int vu;float a=tEteint;tEteint+=dt;static const float T[3]={.7f,1.5f,2.4f};if(a<.05f)vu=0;if(vu<3&&tEteint>T[vu]){vu++;son(S_ETEINT,.8f);}}
	if(tLettres>0){tLettres+=dt;if(tLettres>4.2f&&(In.a||In.touche)){tLettres=0;dialogue("fragment_apres",courir);}}
	if(tRamasse>0){poseRepos(&p,temps);float b=tRamasse<.55f?doux(tRamasse/.45f):1-doux((tRamasse-.65f)/.6f);p.bas=-.38f*b;p.lp[0]=1.35f*b;p.lp[1]=.55f*b;p.lk[0]=1.75f*b;p.lk[1]=1.7f*b;p.tx=.55f*b;p.hx=mix(.38f,.1f,b);p.ap[1]=mix(.92f,.75f,b);p.ae[1]=mix(1.25f,.05f,b);p.ar[1]=.04f;if(!strcmp(plan,"regard")||!strcmp(plan,"eteint")){p.hx=.05f;p.hy=.5f;}q=&p;}
	if(tCourse>0){tCourse+=dt;A.z+=3.6f*dt;E_.z+=3.6f*dt;A.vit=E_.vit=3.6f;q=NULL;if(tCourse>.7f)noirBut=1;if(noir>=1&&!fini_){fini_=true;varMet("boul",DEHORS);rueReprend();}}
	persoMaj(&A,dt,q);persoMaj(&E_,dt,NULL);}
void boulJoue(float dt){
	int e=var("boul");if(combatOn()){combatJoue(dt);return;}
	clientsJoue(dt);if(e>=FRAGMENT){fragmentJoue(dt);return;}
	if(e==COMBAT){A.vit=E_.vit=0;Pose o;poseRepos(&o,temps);persoMaj(&A,dt,&o);persoMaj(&E_,dt,NULL);limite+=borne(4-limite,-dt,dt);return;}
	if(!strcmp(plan,"entree")&&!D.on&&tEtat>1.2f&&noir<.2f)dialogue("boul_entree",entree);
	Pose p;const Pose*q=NULL;bool libre=!D.on&&!*plan&&!mueEnCours()&&noir<.4f;
	if(libre){float v=hypotf(In.x,In.z);if(v>.05f){A.a+=ecart(A.a,atan2f(In.x,In.z))*(1-expf(-dt*11));float x=A.x,z=A.z,s=v*(In.bt?3.6f:2.3f);lieuGlisse(&A.x,&A.z,In.x/v*s*dt,In.z/v*s*dt,.24f);A.vit=hypotf(A.x-x,A.z-z)/dt;}else A.vit=0;
		int o=objet();if(o>=0&&(In.a||dans(8,194,98,40)))examine(lieu.obj[o].id);else if(In.y||dans(214,194,98,40)){A.vit=0;mueVers(!formeA());}else if(In.x_||dans(111,194,98,40)){journal_=true;son(S_PAGE,.5f);}else if(In.start||dans(236,2,80,26))pause_=true;}
	else A.vit=0;
	if(!D.on&&!*plan)suit(dt);else E_.vit=0;
	if(mueJoue(dt,&p))q=&p;persoMaj(&A,dt,q);persoMaj(&E_,dt,NULL);}
void boulMenus(void){if(combatOn())combatMenus();}
// ------------------------------------------------ caméra
void boulCamera(Camera*c){
	static int cadre_=-1;if(combatOn()){int k=combatCadrage();if(k!=cadre_)camVite=true;cadre_=k;combatCamera(c);return;}cadre_=-1;
	if(!strcmp(plan,"ardoise")){*c=(Camera){4,1.95f,2.75f,4,1.66f,0,38};return;}
	if(!strcmp(plan,"pain")){*c=(Camera){3.60f,1.75f,4.25f,2.0f,.95f,2.95f,46};return;}
	if(!strcmp(plan,"suie")){*c=(Camera){4.7f,1.75f,3.55f,3.95f,.72f,5.9f,48};return;}
	if(!strcmp(plan,"pains")){*c=(Camera){4,2.05f,1.75f,4,.62f,6.2f,50};return;}
	if(!strcmp(plan,"salut")){*c=(Camera){4,1.65f,7.35f,4,.68f,4.2f,50};return;}
	if(!strcmp(plan,"leve")){float k=doux(tLeve/4);*c=(Camera){4,mix(.9f,1.45f,k),mix(7.9f,7.35f,k),4,mix(.55f,.72f,k),4.2f,50};return;}
	if(!strcmp(plan,"fragment")){*c=(Camera){1.65f,1.55f,2.05f,mix(3.1f,3.45f,doux(tRamasse/1.2f)),mix(.12f,.92f,doux(tRamasse/1.2f)),1.5f,46};return;}
	if(!strcmp(plan,"main")){*c=(Camera){2.25f,1.62f,1.95f,3.32f,1.20f,1.45f,36};return;}
	if(!strcmp(plan,"regard")){*c=(Camera){2.0f,1.55f,2.15f,4.2f,1.18f,1.55f,42};return;}
	if(!strcmp(plan,"eteint")){*c=(Camera){6.9f,2.05f,6.1f,2.9f,1.15f,.8f,46};return;}
	if(*plan)for(int i=0;i<lieu.np;i++)if(!strcmp(lieu.plan[i].id,plan)){*c=lieu.plan[i].c;return;}
	*c=(Camera){mix(4,A.x,.35f),2.45f,mix(10.9f,A.z+5.4f,.5f),mix(4,A.x,.55f),.95f,mix(3.2f,A.z-1.2f,.5f),40};}
void boulOmbres(void(*o)(float,float,float)){o(A.x,A.z,.42f*A.corps->taille);o(E_.x,E_.z,.42f);for(int i=0;i<3;i++)if(clients[i].z<20)o(clients[i].x,clients[i].z,.50f);}
static void repere(float x,float y,float z,bool pres){float R[3];droiteCamera(R);float s=(pres?.16f:.11f)+.016f*sinf(temps*4+x);float d[3]={R[0]*s,0,R[2]*s},h[3]={0,s,0};u8 c[4]={255,214,120,pres?255:200};y+=.04f*sinf(temps*2.2f+x);dynQuad(x,y,z,d,h,T_HALO,c);d[0]*=.45f;d[2]*=.45f;h[1]*=.45f;dynQuad(x,y,z,d,h,T_ROND,c);}
void boulLueurs(void){
	// la braise le long de la limite, au sol et au mur
	float ec=tEteint>2.4f||tCourse>0?.35f:1;for(int i=0;i<9;i++){float z=3.55f+i*.55f,b=.5f+.5f*sinf(temps*2.3f+i*1.9f);float d[3]={.20f,0,0},h[3]={0,0,-.42f};u8 c[4]={255,96,30,(u8)((70+80*b)*ec)};dynQuad(limite+.06f*sinf(i*2.1f),.035f,z,d,h,T_HALO,c);}
	for(int i=0;i<6;i++){float b=.5f+.5f*sinf(temps*2.1f+i*2.3f);float d[3]={.16f,0,0},h[3]={0,.36f,0};u8 c[4]={255,96,30,(u8)((50+70*b)*ec)};dynQuad(limite+.06f*sinf(i*1.7f+1),.25f+i*.5f,i<2?3.42f:.12f,d,h,T_HALO,c);}
	if(combatOn()){combatLueurs();return;}
	if(!D.on&&!*plan&&!mueEnCours()&&var("boul")==VISITE){int o=objet();static const struct{const char*id,*v;float x,y,z;}R[3]={{"pain","vu_pain",2.3f,1.62f,3.0f},{"ardoise_propre","vu_ardoise_propre",3.72f,2.62f,.2f},{"ardoise_brulee","vu_ardoise_brulee",4.30f,2.62f,.2f}};for(int i=0;i<3;i++)if(!var(R[i].v))repere(R[i].x,R[i].y,R[i].z,o>=0&&!strcmp(lieu.obj[o].id,R[i].id));}
	if(var("boul")>=FRAGMENT&&!tCourse){float x=2.95f,y=.10f,z=1.5f;if(tRamasse>.5f){x=A.main.r[0].w;y=A.main.r[1].w;z=A.main.r[2].w;}float R[3];droiteCamera(R);float s=.20f+.03f*sinf(temps*3);if(tRamasse>.5f)s*=.75f;float d[3]={R[0]*s,0,R[2]*s},h[3]={0,s,0};u8 c[4]={150,190,255,170};dynQuad(x,y,z,d,h,T_HALO,c);}}
static void eclaire(float x,float force){float o=doux((x-limite+.35f)/.7f);if(tEteint>2.4f||tCourse>0)o=1;lumiere(mix(.68f,.46f,o)*force,mix(.62f,.38f,o)*force,mix(.60f,.42f,o)*force,mix(.42f,.24f,o),mix(.35f,.17f,o),mix(.26f,.15f,o));}
void boulDessine(void){
	C3D_Mtx m;Mtx_Identity(&m);tampon(&lieu.decor);bool dev=cam.cz>cam.z;float e0=1,e1=1,e2=1;
	if(tEteint>0||tCourse>0){float t=tCourse>0?9:tEteint;e0=1-.80f*doux((t-.7f)/.12f);e1=1-.80f*doux((t-1.5f)/.12f);e2=1-.72f*doux((t-2.4f)/.15f);}
	coupe(1,limite);lumiere(e2,e2,e2*1.05f,0,0,0);dessine(&lieu.decor,mP,&m);if(dev)dessine(&lieu.decor,mPd,&m);lumiere(e0,e0,e0*1.05f,0,0,0);dessine(&lieu.decor,mE[0],&m);lumiere(e1,e1,e1*1.05f,0,0,0);dessine(&lieu.decor,mE[1],&m);
	coupe(2,limite);float f=1+.05f*sinf(temps*7)*sinf(temps*3.1f);lumiere(f,f*.96f,f*.96f,0,0,0);dessine(&lieu.decor,mB,&m);if(dev)dessine(&lieu.decor,mBd,&m);
	coupe(0,0);lampe(limite,.4f,4.6f,2.6f,.34f,.13f,.04f);
	for(int i=0;i<3;i++)if(clients[i].z<8.3f&&hypotf(clients[i].x-cam.x,clients[i].z-cam.z)>.95f){eclaire(clients[i].x,1.25f+.45f*doux(clients[i].x-limite+.5f));persoDessine(&clients[i],1);if(tPains>.55f*i+.45f){tampon(&pK);m=clients[i].main;Mtx_Translate(&m,0,-.02f,.05f,true);Mtx_RotateY(&m,PI/2,true);eclaire(0,1);dessine(&pK,mPain,&m);}}
	if(var("boul")>=FRAGMENT&&!tCourse){tampon(&pK);lumiere(1.1f,1.1f,1.2f,.3f,.3f,.3f);if(tRamasse>.5f){m=A.main;Mtx_Translate(&m,0,-.05f,.03f,true);Mtx_Scale(&m,1.15f,1.15f,1.15f);}else m=place(2.95f,.10f+.02f*sinf(temps*2),1.5f,temps*.8f,1.3f);dessine(&pK,mFrag,&m);}
	if(E_.z<8.3f&&hypotf(E_.x-cam.x,E_.z-cam.z)>.6f){eclaire(E_.x,1);persoDessine(&E_,1);}
	if(A.z<8.3f&&hypotf(A.x-cam.x,A.z-cam.z)>.6f){eclaire(A.x,1);float g=mueForce();if(g>0)teinte(1,1,1,.75f*g,.50f*g,.55f*g);persoDessine(&A,1+.03f*g);teinte(1,1,1,0,0,0);}}
void boulAmbiance(float dt){
	if(hasard(0,1)<dt*9)particule(limite+hasard(-.12f,.12f),hasard(.02f,.2f),hasard(3.5f,7.8f),hasard(-.06f,.12f),hasard(.25f,.7f),hasard(-.05f,.05f),hasard(1.2f,2.4f),hasard(.012f,.026f),0xFF8A30FF,T_ROND,true);      // braises
	if(hasard(0,1)<dt*4)particule(hasard(limite+.2f,7.6f),hasard(1.8f,2.9f),hasard(1,7.4f),hasard(-.05f,.05f),hasard(-.22f,-.10f),0,hasard(3,5),.02f,0x4A4048FF,T_ROND,false);      // cendre
	if(tEteint<=0&&hasard(0,1)<dt*3)particule(hasard(.5f,limite-.2f),hasard(.6f,2.4f),hasard(.8f,5),hasard(-.04f,.04f),hasard(-.02f,.05f),0,hasard(3,5),.011f,0xFFE8B8C0,T_ROND,true);}
// ------------------------------------------------ écrans
static void fragmentTexte(void){ // les lettres du fragment, une à une
	float o=doux(tLettres/.8f);rect(0,0,400,240,COUL(12,10,26,(int)(200*o)));for(int l=0;l<2;l++){const char*s=l?L2:L1;int n=strlen(s),k=borne((tLettres-(l?2.4f:.7f))*24,0,n);while(k<n&&((u8)s[k]&0xC0)==0x80)k++;C2D_Flush();char b[80];memcpy(b,s,k);b[k]=0;float x=l?122:94;txt(x+1,89+l*34,2,0xFF602818,GAUCHE,0,"%s",b);txt(x,88+l*34,2,0xFFFFE8D0,GAUCHE,0,"%s",b);}
	if(tLettres>4.2f&&fmodf(temps,.8f)<.5f)C2D_DrawTriangle(378,224,OR_,388,224,OR_,383,230,OR_,.5f);}
void boulHaut(void){
	if(combatOn()){combatHaut();return;}if(tLettres>0){fragmentTexte();return;}
	int o=objet();if(o>=0&&noir<.4f){cadre(90,206,220,26,COUL(28,13,26,220),OR_);txt(200,209,2,CLAIR,CENTRE,0,"%s",lieu.obj[o].nom);}}
void boulBas(void){
	if(combatOn()){combatBas();return;}if(D.on||*plan||tLettres>0||tCourse>0){conversation();return;}
	txt(16,6,2,CLAIR,GAUCHE,0,"Le 12, rue des Tilleuls");txt(304,10,1,GRIS,DROITE,0,"START");rect(16,29,288,1,OR_);
	static const char*L[3]={"Le pain","L’ardoise, côté propre","L’ardoise, côté brûlé"},*K[3]={"vu_pain","vu_ardoise_propre","vu_ardoise_brulee"};
	for(int i=0;i<3;i++){bool v=var(K[i]);float y=44+i*26;cadre(18,y,16,16,v?ROUGE_:FOND,v?OR_:ETEINT);if(v){C2D_DrawLine(21,y+8,CLAIR,25,y+12,CLAIR,2,.5f);C2D_DrawLine(25,y+12,CLAIR,31,y+4,CLAIR,2,.5f);}txt(42,y-2,2,v?GRIS:CLAIR,GAUCHE,0,"%s",L[i]);}
	txt(16,132,1,OR_,GAUCHE,288,"Regarde des deux côtés de la limite.");txt(16,166,1,GRIS,GAUCHE,0,"B : courir");
	int o=objet();bouton(8,194,98,40,o>=0,"A","Voir");bouton(111,194,98,40,true,"X","Notes");bouton(214,194,98,40,true,"Y","Forme");}
#ifdef AUTOTEST
void boulRobot(void){
	static int t,k,bl;t++;if(combatOn()){combatRobot();return;}if(tLettres>4.4f){if(t%20==0)In.a=true;return;}if(D.on||*plan||noir>.2f||mueEnCours()||var("boul")!=VISITE)return;
	static const struct{float x,z;const char*id;}R[]={{4,5.55f,"suie"},{2.3f,3.9f,"pain"},{3.45f,3.9f,"ardoise_propre"},{4.65f,3.9f,"ardoise_brulee"}};if(k>3)return;if(AUTOTEST==4&&k==1&&formeA()==0){In.y=true;return;}
	float dx=R[k].x-A.x,dz=R[k].z-A.z,d=hypotf(dx,dz);if(d>.12f&&++bl<400){In.x=dx/d*fminf(1,d*3);In.z=dz/d*fminf(1,d*3);return;}if(bl>=400)J("ROBOT bloque boulangerie %d",k);bl=0;
	for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,R[k].id))A.a=atan2f(lieu.obj[i].rx-A.x,lieu.obj[i].rz-A.z);int o=objet();if(o<0||strcmp(lieu.obj[o].id,R[k].id))J("ROBOT boulangerie : %s hors de portee",R[k].id);else In.a=true;k++;}
#endif
