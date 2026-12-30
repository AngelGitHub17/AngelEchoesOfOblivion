// Prologue, scène 3 : « Rue des Tilleuls ». Le marché, les quatre voisins, les deux colonnes, le mur.
#include "jeu.h"
enum{ARRIVEE,TEMOINS,ENIGME,MUR,CEDE,DEHORS,LENDEMAIN};                    // var("rue")
enum{FLEUR,FILLE,FACT,DAME,MARCH,NV,HELE=NV};
static const char*ID[NV+1]={"fleuriste","fille","facteur","dame","marchande","helene"};
static const char*LEND[NV]={"l_fleuriste","l_fille","l_facteur","l_dame","l_marchande"};      // ce qu'ils disent le lendemain (chapitre 1)
static const char*VAR[4]={"t_fleuriste","t_fille","t_facteur","t_dame"};
static const char*NOM[4]={"Le fleuriste","La petite fille","Le facteur","La vieille dame"};
static const char*DIT[4]={"« Une boulangerie ? Jamais. »\nIl a de la farine sur la manche.","« On saute toujours deux fois devant le mur. »","« Jamais de courrier pour le 12. Je ralentis quand même. »","« Ça sentait si bon, le matin. »"};
static Paquet pR,pC;static Corps corpsV[NV+1],corpsCostume;static bool pret;static int mCorde,mCiel,mD[8],mLe[8],mPassage;
static Perso V[NV+1];static int nv=NV;static bool lend,relance,poche_;static float yaw,tCorde,angC,tVelo;static int sens,parleA,passe;static char plan[16];static bool finie,main_,farine,saut;static float tCede;static Camera vue;
// l'énigme
static int col[4],sel,cible,tenu;static float hx,hy,rap,idle,tRes;static bool glisse;static int glisseX,glisseC;
static bool range(void){for(int i=0;i<4;i++)if(col[i]<0)return false;return true;}
const Corps*corpsTenue(int f){return tenueAngel?(f?&corpsCostume:&corpsTailleur):&corpsAngel[f];}
static int entendus(void){int n=0;for(int i=0;i<4;i++)n+=var(VAR[i])!=0;return n;}
static void etape(int e){varMet("rue",e);varMet("scene",3);noter();sauve();J("rue etape %d",e);}
static void enigme(void){etape(ENIGME);for(int i=0;i<4;i++)col[i]=-1;sel=cible=0;tenu=-1;rap=idle=tRes=0;glisse=false;strcpy(plan,"enigme");camVite=true;A.x=22.75f;A.z=2.15f;A.a=-2.5f;E_.x=23.85f;E_.z=1.75f;E_.a=-2.3f;A.vit=E_.vit=0;}
static void finArrivee(void){strcpy(plan,"");etape(TEMOINS);yaw=PI/2;camVite=true;}
static void finTemoin(void){parleA=-1;farine=false;yaw=A.a;camVite=true;noter();sauve();if(entendus()==4&&var("rue")==TEMOINS)dialogue("rue_quatre",enigme);}
static void finSimple(void){parleA=-1;yaw=A.a;camVite=true;}
static void finResolue(void){strcpy(plan,"");etape(MUR);camVite=true;}
static void finPousse(void){finie=true;noirBut=1;}
static void finLend(void){parleA=-1;yaw=A.a;camVite=true;noter();sauve();}
static void finAube(void){if(relance){relance=false;dialogue("aube_encore",finAube);return;}strcpy(plan,"");varMet("matin2",1);yaw=-PI/2;A.a=yaw;camVite=true;noter();sauve();}
static void finDepart(void){finie=true;noirBut=1;musique("");}
static void finMur(void){varMet("scene",4);varMet("rue",CEDE);varMet("boul",0);sauve();dialogue("mur_pousse",finPousse);}
void costumeCharge(void){static bool ok;if(ok)return;ok=true;paquetLit(&pC,"persos/costume.bin");corpsCostume=corps(&pC,"c_",1.f,.25f);portraitsRue();}
static void devantMur(void){lieuPoint("main",&A.x,&A.z,&A.a);E_.x=24.75f;E_.z=1.35f;E_.a=-2.3f;E_.vit=0;if(formeA()!=FEMININE)formeMet(FEMININE);main_=true;strcpy(plan,"main");}
static void charge_(void){
	tailleurCharge();costumeCharge();
	if(!pret){pret=true;paquetLit(&pR,"persos/rue.bin");
		static const char*P[NV]={"fl_","en_","fa_","da_","ma_"};static const float T[NV]={.94f,.66f,.955f,.80f,.86f},E[NV]={.255f,.205f,.25f,.205f,.21f};for(int i=0;i<NV;i++)corpsV[i]=corps(&pR,P[i],T[i],E[i]);corpsV[FLEUR].nu=modele(&pR,"fl_nu");mCorde=modele(&pR,"corde");}
	for(int i=0;i<8;i++){char n[4];snprintf(n,4,"d%d",i);mD[i]=modele(&lieu.decor,n);snprintf(n,4,"le%d",i);mLe[i]=modele(&lieu.decor,n);}mPassage=modele(&lieu.decor,"passage");mCiel=modele(&lieu.decor,"ciel");
	textesLit("textes/rue.txt");nAnciens=0;tenueAngel=1;D.on=false;D.nc=0;pause_=journal_=false;
	memset(&A,0,sizeof A);memset(&E_,0,sizeof E_);memset(V,0,sizeof V);E_.corps=&corpsElior;lieuPoint("angel",&A.x,&A.z,&A.a);lieuPoint("elior",&E_.x,&E_.z,&E_.a);
	for(int i=0;i<NV;i++){V[i].corps=&corpsV[i];V[i].muet=true;lieuPoint(ID[i],&V[i].x,&V[i].z,&V[i].a);}V[FLEUR].nu=true;
	saut=false;tCede=0;int e=var("rue");lend=e==LENDEMAIN;nv=lend?NV+1:NV;relance=poche_=false;
	for(int i=0;i<lieu.no;i++){const char*o=lieu.obj[i].id;if(lend&&!strcmp(o,"fille"))lieu.obj[i].x=lieu.obj[i].rx=19.3f;if(lend?!strcmp(o,"mur")&&lieu.obj[i].x<22:!strcmp(o,"partir"))lieu.obj[i].r=0;}
	if(lend){marchalCharge();textesLit("textes/chapitre1.txt");corpsV[HELE]=corpsHelene;V[HELE].corps=&corpsV[HELE];V[HELE].muet=true;V[HELE].x=99;V[FILLE].x=19.3f;}
	if(e==ARRIVEE)varMet("forme",0);else{float x=var("px")/100.f,z=var("pz")/100.f;if(lieuLibre(x,z,.24f)){A.x=x;A.z=z;A.a=var("pa")/100.f;E_.x=x-.9f*sinf(A.a+.6f);E_.z=z-.9f*cosf(A.a+.6f);if(!lieuLibre(E_.x,E_.z,.24f)){E_.x=x;E_.z=z;}}}
	formeMet(var("forme"));yaw=A.a;sens=-1;parleA=-1;finie=main_=false;plan[0]=0;tCorde=0;tVelo=e==ARRIVEE?1.2f:9;angC=-.45f;
	if(lend&&!var("matin2")){strcpy(plan,"aube");A.x=17.9f;A.z=2.7f;A.a=PI/2;E_.x=16.9f;E_.z=3.2f;E_.a=PI/2;V[HELE].x=23.6f;V[HELE].z=.72f;V[HELE].a=PI;V[FACT].x=40;}
	va(RUE);noir=1;noirBut=0;camVite=true;musique(lend?"absence":"tilleuls");if(e==ARRIVEE){strcpy(plan,"arrivee");noter();sauve();}if(e==ENIGME)enigme();if(e==CEDE)devantMur();if(e==DEHORS){strcpy(plan,"dehors");A.x=23.45f;A.z=1.95f;A.a=PI+.25f;E_.x=24.55f;E_.z=1.75f;E_.a=PI-.1f;V[FACT].x=36;if(formeA()!=FEMININE)formeMet(FEMININE);}
	J("memoire lineaire libre %lu Ko",(unsigned long)linearSpaceFree()/1024);}
void rueEntre(void){varMet("scene",3);lieuDemande("rue",charge_);}
void rueReprend(void){varMet("scene",4);varMet("rue",var("boul")>=4?DEHORS:CEDE);sauve();lieuDemande("rue",charge_);}
void rueLendemain(void){varMet("scene",8);varMet("rue",LENDEMAIN);sauve();lieuDemande("rue",charge_);}
bool rueMatin(void){return lend;}
bool rueAction(const char*a){
	if(!strcmp(a,"convaincre")){relance=true;return true;}
	if(!strcmp(a,"lache")){main_=false;V[HELE].muet=false;return true;}
	if(!strcmp(a,"rentre")){V[HELE].va=1;return true;}
	if(!strcmp(a,"poche")){poche_=true;return true;}
	if(!strncmp(a,"plan ",5)){snprintf(plan,16,"%s",strcmp(a+5,"libre")?a+5:"");camVite=true;return true;}
	if(!strcmp(a,"farine")){farine=true;return true;}
	if(!strcmp(a,"main")){main_=true;return true;}
	if(!strcmp(a,"cede")){tCede=.01f;strcpy(plan,"cede");camVite=true;son(S_SUIE,.7f);return true;}
	if(!strcmp(a,"saute")){saut=true;tCorde=0;passe=0;return true;}
	return false;}
static void pousse(Perso*p,float r){float dx=A.x-p->x,dz=A.z-p->z,d=hypotf(dx,dz);if(d<r&&d>.01f)lieuGlisse(&A.x,&A.z,dx/d*(r-d),dz/d*(r-d),.22f);}
static void regarde(Perso*p,float x,float z,float dt,float v){p->a+=ecart(p->a,atan2f(x-p->x,z-p->z))*(1-expf(-dt*v));}
static bool parle(const char*n){return D.on&&!D.nc&&D.a<D.n&&!strcmp(D.qui,n);}
static void voisins(float dt){
	Pose p;float s=sinf(temps*1.4f);
	// le fleuriste arrange ses bouquets
	poseRepos(&p,temps);if(parleA!=FLEUR){p.ap[0]=.62f+.10f*s;p.ae[0]=.75f;p.ap[1]=.66f-.12f*s;p.ae[1]=.70f+.1f*s;p.hx=.14f;p.hy=.25f*sinf(temps*.45f);p.tx=.08f;}else{p.ap[0]=farine?1.15f:.55f;p.ae[0]=farine?1.35f:1.2f;p.ar[0]=farine?.40f:.15f;if(farine){p.hy=-.45f;p.hx=.12f;}if(parle("Le fleuriste"))p.hy=.18f*sinf(temps*5);}persoMaj(&V[FLEUR],dt,&p);
	// la marchande
	poseRepos(&p,temps+3);p.ap[0]=.45f;p.ae[0]=1.5f;p.ar[0]=.25f;p.ap[1]=.45f;p.ae[1]=1.5f;p.ar[1]=.25f;p.hy=parleA==MARCH?0:.35f*sinf(temps*.6f);persoMaj(&V[MARCH],dt,&p);
	// la vieille dame, accoudée à sa fenêtre
	p=(Pose){0};p.tx=.22f+.01f*s;p.ap[0]=p.ap[1]=.95f;p.ae[0]=p.ae[1]=1.05f;p.ar[0]=p.ar[1]=-.10f;p.hx=-.10f;p.hy=parleA==DAME?0:.12f*s;persoMaj(&V[DAME],dt,&p);
	// la petite fille : deux tours de corde, une pause
	Perso*f=&V[FILLE];bool stop=parleA==FILLE||*plan=='l'||*plan=='m'||*plan=='c'||(*plan=='d'&&!saut);p=(Pose){0};float w=4*PI/1.3f,y=0;
	if(stop){angC=-.45f;tCorde=0;passe=0;regarde(f,A.x,A.z,dt,5);if(parleA!=FILLE)f->a=.1f;}else{if(saut&&tCorde+dt>=.65f){saut=false;tCorde=0;}f->a+=ecart(f->a,.1f)*(1-expf(-dt*3));tCorde+=dt;if(tCorde<(lend?.65f:1.3f)){angC=-.45f+w*tCorde;for(int k=0;k<2;k++){float d=angC-2*PI*k;if(fabsf(d)<1.35f)y=.17f*cosf(d*PI/2.7f);if(d>0&&passe==k&&((*plan!='d'&&!lend)||!k)){passe=k+1;float q=hypotf(A.x-f->x,A.z-f->z);if(q<8)son(S_CORDE,.4f*(1-q/8));}}}else{angC=-.45f;passe=0;if(tCorde>(lend?1.6f:2.4f))tCorde=0;}}
	f->y=y;float g=y/.17f;p.lp[0]=p.lp[1]=.10f+.35f*g;p.lk[0]=p.lk[1]=.18f+.75f*g;p.bas=-.02f;p.ap[0]=p.ap[1]=.15f;p.ae[0]=p.ae[1]=1.15f;p.ar[0]=p.ar[1]=.35f;p.hx=-.05f;if(stop&&parle("La petite fille"))p.hy=.14f*sinf(temps*6);persoMaj(f,dt,&p);
	// le facteur va et vient ; devant le mur, il ralentit
	Perso*q=&V[FACT];float d=hypotf(A.x-q->x,A.z-q->z),v=!lend&&q->x>17.6f&&q->x<25.4f?.42f:1.25f;
	if(parleA==FACT||(d<1.45f&&!D.on&&!var(lend?LEND[FACT]:VAR[FACT]))||*plan=='m'){q->vit=0;if(d<4)regarde(q,A.x,A.z,dt,5);}
	else{if(q->x<4)sens=1;if(q->x>44)sens=-1;float cz=fabsf(q->x-21.5f)<2.2f?3.45f:3.0f;if(fabsf(A.x-q->x)<1.8f&&fabsf(A.z-cz)<.85f)cz=A.z>2.7f?A.z-.95f:A.z+.95f;else if(fabsf(E_.x-q->x)<1.5f&&fabsf(E_.z-cz)<.75f)cz=E_.z>2.7f?E_.z-.85f:E_.z+.85f;q->vit+=(v-q->vit)*(1-expf(-dt*2.5f));q->x+=sens*q->vit*dt;q->z+=borne(cz-q->z,-1.1f*dt,1.1f*dt);q->a+=ecart(q->a,sens*PI/2)*(1-expf(-dt*5));}
	persoMaj(q,dt,NULL);
	if(lend){Perso*h=&V[HELE];h->vit=0; // Hélène, la main sur le mur, puis elle rentre chez elle
		if(h->va){if(h->x<90&&persoVers(h,h->z<2.0f&&h->x<25.5f?25.6f:48.5f,2.1f,1.25f,dt)&&h->x>46)h->x=99;persoMaj(h,dt,NULL);}
		else{poseRepos(&p,temps+5);if(main_){p.ap[1]=1.75f;p.ae[1]=.10f;p.ar[1]=.30f;p.hx=.10f;if(!strcmp(plan,"aubeh"))p.hy=strcmp(D.qui,"Hélène")?.55f:.75f;}else{p.hx=.05f;h->a+=ecart(h->a,atan2f(A.x-h->x,A.z-h->z))*(1-expf(-dt*2.5f));}persoMaj(h,dt,&p);}}
	for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,"facteur")){lieu.obj[i].x=lieu.obj[i].rx=q->x;lieu.obj[i].z=lieu.obj[i].rz=q->z;}}
static void accompagne(float dt){
	static bool va_;float fx=sinf(yaw),fz=cosf(yaw),rx=-fz,rz=fx;static float cote=1;float dx=E_.x-A.x,dz=E_.z-A.z,l=dx*rx+dz*rz;if(fabsf(l)>.5f)cote=l>0?1:-1;
	float tx=A.x+rx*1.05f*cote+fx*.35f,tz=A.z+rz*1.05f*cote+fz*.35f;if(!lieuLibre(tx,tz,.24f)){float ux=A.x-rx*1.05f*cote+fx*.35f,uz=A.z-rz*1.05f*cote+fz*.35f;if(lieuLibre(ux,uz,.24f)){tx=ux;tz=uz;}else{tx=A.x+fx*1.2f;tz=A.z+fz*1.2f;}}
	float ex=tx-E_.x,ez=tz-E_.z,d=hypotf(ex,ez);if(d>.75f)va_=true;if(d<.12f)va_=false;float v=0;
	if(va_){v=fminf(d/dt,borne(A.vit+d*1.6f,.7f,5.2f));float a=atan2f(ex,ez),da=hypotf(dx,dz);if(da<.62f){float b=atan2f(dx,dz);a+=ecart(a,b)*.6f;}float x=E_.x,z=E_.z;lieuGlisse(&E_.x,&E_.z,sinf(a)*v*dt,cosf(a)*v*dt,.24f);v=hypotf(E_.x-x,E_.z-z)/dt;if(v>.3f)E_.a+=ecart(E_.a,atan2f(E_.x-x,E_.z-z))*(1-expf(-dt*9));}
	else if(A.vit<.2f)E_.a+=ecart(E_.a,atan2f(A.x-E_.x,A.z-E_.z))*(1-expf(-dt*3));E_.vit=v;}
static int objet(void){return parleA>=0||D.on?-1:lieuObjet(A.x,A.z,A.a);}
static void examine(const char*id){
	A.vit=0;if(!strcmp(id,"partir")){A.x=5.0f;A.z=7.7f;A.a=1.35f;E_.x=6.0f;E_.z=7.5f;E_.a=-1.5f;E_.vit=0;if(formeA()!=FEMININE)formeMet(FEMININE);strcpy(plan,"loin");V[FACT].x=30;V[FACT].z=3;camVite=true;noir=1;noirBut=0;dialogue("depart",finDepart);return;}
	if(!strcmp(id,"mur")){if(lend){dialogue("l_mur",finSimple);return;}if(var("rue")<MUR){dialogue("mur_avant",finSimple);return;}
		lieuPoint("main",&A.x,&A.z,&A.a);main_=false;E_.x=24.75f;E_.z=1.35f;E_.a=-2.3f;E_.vit=0;if(formeA()!=FEMININE)mueVers(FEMININE);strcpy(plan,"main");camVite=true;noir=1;noirBut=0;dialogue("mur_main",finMur);return;}
	for(int i=0;i<NV;i++)if(!strcmp(id,ID[i])){parleA=i;A.a=atan2f(V[i].x-A.x,V[i].z-A.z);camVite=true;if(lend)dialogue(LEND[i],finLend);else dialogue(id,i<4?finTemoin:finSimple);}}
void rueJoue(float dt){
	int e=var("rue");Pose p;const Pose*q=NULL;
	if((tVelo-=dt)<0){tVelo=hasard(11,22);if(e<CEDE||lend)son(S_VELO,.30f);}
	if(finie&&noir>=1){finie=false;if(e==CEDE){boulEntre();return;}if(lend){chapFin();return;}couloirEntre();return;}
	if(e==ARRIVEE&&!D.on&&tEtat>1.4f&&noir<.2f)dialogue("rue_arrivee",finArrivee);
	if(e==CEDE&&!D.on&&!finie&&tEtat>1.2f&&noir<.2f&&!tCede)dialogue("mur_pousse",finPousse);
	if(e==DEHORS&&!D.on&&!finie&&tEtat>1.6f&&noir<.2f)dialogue("mur_froid",finPousse);
	if(lend&&!var("matin2")&&!D.on&&!finie){main_=true;bool la=persoVers(&A,21.75f,2.05f,1.5f,dt);if(!persoVers(&E_,20.75f,2.55f,1.5f,dt)||!la){persoMaj(&A,dt,NULL);persoMaj(&E_,dt,NULL);voisins(dt);return;}if(noir<.2f)dialogue("aube_arrivee",finAube);}
	if(tCede>0)tCede+=dt;
	bool libre=!D.on&&!*plan&&!mueEnCours()&&noir<.4f&&e!=ARRIVEE&&!finie;
	if(libre){
		yaw+=((In.lt?1:0)-(In.rt?1:0))*2.1f*dt-In.x*1.0f*dt;float v=hypotf(In.x,In.z);
		if(v>.05f){float a=yaw+atan2f(-In.x,-In.z);A.a+=ecart(A.a,a)*(1-expf(-dt*11));float x=A.x,z=A.z,s=v*(In.bt?4.3f:2.5f);lieuGlisse(&A.x,&A.z,sinf(a)*s*dt,cosf(a)*s*dt,.22f);A.vit=hypotf(A.x-x,A.z-z)/dt;}else A.vit=0;
		pousse(&V[FILLE],.62f);pousse(&V[FACT],.55f);int o=objet();
		if(o>=0&&(In.a||dans(8,194,98,40)))examine(lieu.obj[o].id);
		else if(In.y||dans(214,194,98,40)){A.vit=0;mueVers(!formeA());}
		else if(In.x_||dans(111,194,98,40)){journal_=true;son(S_PAGE,.5f);}
		else if(In.start||dans(236,2,80,26))pause_=true;}
	else A.vit=0;
	if(parleA>=0){regarde(&A,V[parleA].x,V[parleA].z,dt,6);E_.vit=0;regarde(&E_,V[parleA].x,V[parleA].z,dt,4);}
	else if(!strcmp(plan,"cede")){if(tCede>.9f&&A.z>-1.4f){A.a=PI;A.z-=1.0f*dt;A.vit=1.0f;}else if(tCede<=.9f){poseRepos(&p,temps);p.ap[1]=1.7f;p.ae[1]=.06f;p.ar[1]=.2f;q=&p;}if(finie&&E_.z>-1.4f){persoVers(&E_,E_.z>.5f?23.9f:E_.x,E_.z>.5f?.45f:-1.5f,1.7f,dt);}else{E_.vit=0;regarde(&E_,23.9f,0,dt,4);}}
	else if(!strcmp(plan,"dehors"))E_.vit=0;
	else if(!strcmp(plan,"main")){E_.vit=0;if(main_){poseRepos(&p,temps);p.ap[1]=2.0f;p.ae[1]=.06f;p.ar[1]=.42f;p.hy=.25f;p.hx=-.05f;p.tx=.05f;q=&p;}}
	else if(lend&&*plan){E_.vit=0;float hx=V[HELE].x,hz=V[HELE].z;if(*plan=='a'){regarde(&A,hx,hz,dt,4);regarde(&E_,hx,hz,dt,4);}if(poche_){chapPoche(&p);q=&p;}}
	else if(D.on&&!*plan){E_.vit=0;regarde(&E_,A.x,A.z,dt,4);regarde(&A,E_.x,E_.z,dt,3);}
	else if(!*plan){accompagne(dt);float d=hypotf(A.x-E_.x,A.z-E_.z);if(d>7){E_.x=A.x-1.2f*sinf(yaw);E_.z=A.z-1.2f*cosf(yaw);if(!lieuLibre(E_.x,E_.z,.24f)){E_.x=A.x;E_.z=A.z;}J("elior rattrape");}}
	else E_.vit=0;
	if(mueJoue(dt,&p))q=&p;
	persoMaj(&A,dt,q);persoMaj(&E_,dt,NULL);voisins(dt);
	if(e==ENIGME&&!D.on){
		if(tRes>0){if((tRes-=dt)<=0){tRes=0;dialogue("enigme_resolue",finResolue);}}
		else{idle+=dt;if(idle>60){idle=0;dialogue("enigme_aide",NULL);return;}
			if(range()){bool tient=(In.lt||In.rt);if(tient)rap+=dt*.8f;else if(!glisse)rap+=(rap>.6f?1:-1)*dt*1.8f;rap=borne(rap,0,1);if(rap>=1&&!glisse){tRes=1.1f;son(S_RESOUT,.7f);J("enigme resolue");}}}}}
// ------------------------------------------------ l'énigme : quatre cartes, deux colonnes
static bool dansCarte(int i,int c,int x,int y){int X=c<0?6+(i%2)*158:c?164:6,Y=c<0?158+(i/2)*30:38+i*27;return x>=X&&x<X+150&&y>=Y&&y<Y+26;}
static void pose(int i,int c){col[i]=c;idle=0;son(S_PAGE,.5f);J("carte %d colonne %d",i,c);if(range())son(S_VALIDE,.5f);else for(int k=1;k<4;k++)if(col[(i+k)%4]<0){sel=(i+k)%4;break;}}
void rueMenus(void){ // l'énigme lit les touches ici
	if(var("rue")!=ENIGME||tRes>0||noir>.4f)return;
	if(In.start){pause_=true;return;}if(In.x_){journal_=true;son(S_PAGE,.5f);return;}
	if(In.touche||In.a||In.haut||In.bas||In.gauche||In.droite)idle=0;
	if(range()){
		if(In.touche&&In.ty<150){glisse=true;glisseX=In.tx;glisseC=In.tx>=160;}
		if(glisse){if(In.tient){rap=borne(rap+(In.tx-glisseX)/79.f*(glisseC?-1:1),0,1);glisseX=In.tx;}else glisse=false;}
		return;}
	if(In.haut||In.bas){int k=sel;do k=(k+(In.bas?1:3))%4;while(col[k]>=0&&k!=sel);sel=k;son(S_BIP,.4f);}
	if(In.gauche||In.droite){cible=In.droite;son(S_BIP,.4f);}
	if(In.a&&col[sel]<0){pose(sel,cible);return;}
	if(In.touche)for(int i=0;i<4;i++)if(dansCarte(i,col[i],In.tx,In.ty)){tenu=sel=i;son(S_BIP,.4f);}
	if(tenu>=0){if(In.tient){hx=In.tx;hy=In.ty;}else{if(hy<150)pose(tenu,hx>=160);tenu=-1;}}}
static void carte(float x,float y,int i,bool pale,bool actif){cadre(x,y,150,24,pale?0xFF2E1E30:actif?ROUGE_:0xFF3E2A44,pale?0xFF54405A:actif?OR_:0xFF9080A0);txt(x+75,y+1,2,pale?0xFF806C88:CLAIR,CENTRE,0,"%s",NOM[i]);}
static void enigmeBas(void){
	float o=79*doux(rap);bool fini=range();
	for(int c=1;c>=0;c--){float x=c?164-o:6+o;bool vise=!fini&&(tenu>=0?(hy<150&&(hx>=160)==c):cible==c);
		cadre(x,4,150,146,tRes>0?0xFF38204A:0xFF241428,tRes>0||vise?OR_:TRAIT);if(rap<.98f||!c){txt(x+75,6,1,vise||fini?CLAIR:GRIS,CENTRE,0,"%s",tRes>0?"Ils se souviennent":c?"Elle n’a pas":"La boutique");txt(x+75,20,1,vise||fini?CLAIR:GRIS,CENTRE,0,"%s",tRes>0?"des deux":c?"existé":"a existé");}
	}
	for(int k=0;k<2;k++)for(int i=0;i<4;i++)if(col[i]>=0&&i!=tenu){int c=k?col[i]:!col[i];carte(c?164-o:6+o,38+i*27,i,!k&&tRes<=0,false);}      // les copies pâles d'abord
	if(fini){if(tRes<=0){float a=4*sinf(temps*4);C2D_DrawTriangle(130+a,168,OR_,130+a,184,OR_,142+a,176,OR_,.5f);C2D_DrawTriangle(190-a,168,OR_,190-a,184,OR_,178-a,176,OR_,.5f);txt(160,190,2,CLAIR,CENTRE,0,"Les colonnes bougent.");txt(160,214,1,GRIS,CENTRE,0,"Fais-les glisser, ou tiens L ou R.");}return;}
	for(int i=0;i<4;i++)if(col[i]<0&&i!=tenu)carte(6+(i%2)*158,158+(i/2)*30,i,false,i==sel);
	if(tenu>=0)carte(borne(hx-75,0,170),borne(hy-12,0,214),tenu,false,true);
	else txt(160,220,1,ETEINT,CENTRE,0,"Pose chaque voisin dans une colonne.");}
// ------------------------------------------------ caméra et dessin
static bool gene(float x,float z){if(x<.4f||x>47.6f||z<.35f||z>13.65f)return true;for(int i=0;i<lieu.nm;i++){const float*m=lieu.mur[i];if((m[2]-m[0])*(m[3]-m[1])>2&&x>m[0]-.45f&&x<m[2]+.45f&&z>m[1]-.55f&&z<m[3]+.75f)return true;}return false;}
// distance entre la ligne de visée et le premier personnage qui la gêne
static float degage(const Camera*c){float m=9,ux=c->cx-c->x,uz=c->cz-c->z,l=hypotf(ux,uz)+.01f;ux/=l;uz/=l;for(int i=-1;i<nv;i++){if(i==parleA)continue;const Perso*p=i<0?&E_:&V[i];float x=p->x-c->x,z=p->z-c->z,a=x*ux+z*uz;if(a<-.4f||a>l+.2f)continue;float d=fabsf(x*uz-z*ux);if(d<m)m=d;}return m;}
void rueCamera(Camera*c){
	if(!strcmp(plan,"cede")){float k=doux(tCede/5);*c=(Camera){mix(22.35f,22.9f,k),1.6f,mix(4.3f,3.7f,k),23.95f,1.14f,.2f,42};return;}
	if(!strcmp(plan,"dehors")){*c=(Camera){25.7f,1.75f,5.0f,22.5f,.98f,1.2f,42};return;}
	if(!strcmp(plan,"aube")){float k=doux(tEtat/6);*c=(Camera){mix(27.3f,26.3f,k),1.75f,mix(5.6f,4.9f,k),mix(22.6f,22.4f,k),1.12f,1.3f,42};return;}
	if(!strcmp(plan,"aubeh")){*c=main_?(Camera){22.05f,1.46f,1.05f,23.75f,1.20f,.70f,36}:(Camera){22.25f,1.50f,2.95f,23.62f,1.22f,.80f,34};return;}
	if(!strcmp(plan,"aubea")){*c=(Camera){24.0f,1.50f,2.75f,21.75f,1.20f,2.12f,36};return;}
	if(!strcmp(plan,"loin")){*c=(Camera){5.75f,1.50f,11.1f,5.5f,1.08f,7.6f,40};return;}
	if(!strcmp(plan,"poche")){*c=(Camera){6.15f,1.42f,9.45f,5.12f,1.12f,7.7f,36};return;}
	if(!strcmp(plan,"main")){*c=(Camera){21.45f,1.45f,1.10f,23.62f,1.06f,.42f,42};return;}
	if(*plan){for(int i=0;i<lieu.np;i++)if(!strcmp(lieu.plan[i].id,plan)){*c=lieu.plan[i].c;if(!strcmp(plan,"arrivee"))c->x+=1.2f*doux(tEtat/9);return;}}
	if(parleA>=0){Perso*v=&V[parleA];float dx=v->x-A.x,dz=v->z-A.z,d=hypotf(dx,dz)+.01f,h=1.95f*v->corps->taille;dx/=d;dz/=d;
		bool ang=D.on&&!strcmp(D.qui,"Angel");static int choix,quiV=-1;static bool angV;      // le côté se choisit quand la parole change, puis ne bouge plus
		static const float KA[6][2]={{1.55f,.95f},{1.55f,-.95f},{.9f,1.6f},{.9f,-1.6f},{.4f,1.9f},{.4f,-1.9f}};float lat=parleA==MARCH?.62f:1.05f;const float KV[4][2]={{-.9f,lat},{-.9f,-lat},{-.5f,lat*1.35f},{-.5f,-lat*1.35f}};
		bool neuf=quiV!=parleA||angV!=ang||camVite;quiV=parleA;angV=ang;float mieux=-9;
		for(int k=0;k<(ang?6:parleA==MARCH?2:4);k++){if(!neuf&&k!=choix)continue;const float*K=ang?KA[k]:KV[k];Camera t={A.x+dx*K[0]-dz*K[1],ang?1.50f:1.72f,A.z+dz*K[0]+dx*K[1],ang?A.x:v->x,ang?1.30f*A.corps->taille/.84f:h-.42f,ang?A.z:v->z,ang?44:38};
			if(!neuf){*c=t;return;}float n=fminf(.8f,degage(&t))-k*.05f-(gene(t.x,t.z)?5:0);if(n>mieux){mieux=n;choix=k;*c=t;}}return;}
	if(D.on){float mx=(A.x+E_.x)/2,mz=(A.z+E_.z)/2,dx=E_.x-A.x,dz=E_.z-A.z,d=hypotf(dx,dz)+.01f;float s=1;for(int k=0;k<2;k++,s=-s){*c=(Camera){mx-dz/d*2.5f*s,1.55f,mz+dx/d*2.5f*s,mx,1.02f,mz,42};if(!gene(c->x,c->z))return;}return;}
	float fx=sinf(yaw),fz=cosf(yaw),d=.9f;while(d<3.7f&&!gene(A.x-fx*(d+.1f),A.z-fz*(d+.1f)))d+=.1f;
	*c=(Camera){A.x-fx*d,mix(1.85f,2.05f,(d-.9f)/2.8f),A.z-fz*d,A.x+fx*1.3f,1.16f,A.z+fz*1.3f,44};}
static bool visible(float x,float z,float r){float fx=vue.cx-vue.x,fz=vue.cz-vue.z,l=hypotf(fx,fz)+.001f;fx/=l;fz/=l;float dx=x-vue.x,dz=z-vue.z,a=dx*fx+dz*fz,b=fabsf(dx*fz-dz*fx);return a>-r&&b<a*.74f+r*1.4f+.6f;}
static bool tranche(int i){float x0=i?i*6:-8,x1=i<7?i*6+6:56;for(float x=x0;x<=x1;x+=2)for(float z=-2;z<=16;z+=3)if(visible(x,z,1.6f))return true;return false;}
void rueOmbres(void(*o)(float,float,float)){if(A.z>.3f)o(A.x,A.z,.42f*A.corps->taille);if(E_.z>.3f)o(E_.x,E_.z,.42f);for(int i=0;i<nv;i++)if(i!=DAME&&visible(V[i].x,V[i].z,1))o(V[i].x,V[i].z,(i==FILLE?.30f:.42f)*(1-V[i].y*1.5f));}
void rueReperes(void){ // une lumière au-dessus de ceux à qui on n'a pas encore parlé
	if(D.on||*plan)return;int o=objet(),e=var("rue");float R[3];droiteCamera(R);
	for(int i=0;i<4+2;i++){float x,y,z;bool pres;
		if(i<4){if((e!=TEMOINS&&!lend)||var(lend?LEND[i]:VAR[i]))continue;x=V[i].x;z=V[i].z;y=1.95f*V[i].corps->taille+.42f;if(i==DAME){z=13.6f;y=2.05f;}pres=o>=0&&!strcmp(lieu.obj[o].id,ID[i]);}
		else{if(e!=MUR)continue;x=i==4?19.3f:24.f;z=.15f;y=1.25f;pres=o>=0&&!strcmp(lieu.obj[o].id,"mur");}
		if(!visible(x,z,1))continue;float s=(pres?.17f:.12f)+.018f*sinf(temps*4+i);float d[3]={R[0]*s,0,R[2]*s},h[3]={0,s,0};u8 c[4]={255,214,120,pres?255:200};y+=.05f*sinf(temps*2.2f+i);dynQuad(x,y,z,d,h,T_HALO,c);d[0]*=.45f;d[2]*=.45f;h[1]*=.45f;dynQuad(x,y,z,d,h,T_ROND,c);}}
static void eclaire(float z){float o=doux((z-8.2f)/2);lumiere(mix(.66f,.60f,o),mix(.63f,.62f,o),mix(.68f,.74f,o),mix(.42f,.10f,o),mix(.36f,.09f,o),mix(.28f,.08f,o));}
void rueDessine(void){
	vue=cam;C3D_Mtx m=place(cam.x,0,cam.z,0,1);tampon(&lieu.decor);lumiere(1,1,1,0,0,0);dessine(&lieu.decor,mCiel,&m);
	brouillard(16,39,.96f,0xFFC6E2F8);Mtx_Identity(&m);int n=0;for(int i=0;i<8;i++)if(tranche(i)){dessine(&lieu.decor,mD[i],&m);n+=lieu.decor.m[mD[i]].n/3;}(void)n;
#ifdef AUTOTEST
	static int im;if(++im%300==0)J("decor visible : %d triangles",n);
#endif
	if(tCede>0){ // les briques s'écartent comme un rideau, devant la lumière du four
		m=place(23.95f,0,.02f,0,1);lumiere(1.1f,1.05f,1,0,0,0);dessine(&lieu.decor,mPassage,&m);lumiere(1,1,1,0,0,0);float k=doux((tCede-.15f)/1.5f)*(1-doux((tCede-20)/1.5f));
		for(int i=0;i<8;i++){int cote=i<4?-1:1;float rang=i<4?3-i:i-4,q=doux((k*1.9f-rang*.22f)/1.2f),x0=-.875f+i*.25f,x1=cote*(1.04f+rang*.045f),x=mix(x0,x1,q),a=cote*q*1.25f+.10f*sinf(temps*3+i)*q*(1-q)*4;m=place(23.95f+x,0,.05f+.10f*q+.012f*rang*q,a,1);dessine(&lieu.decor,mLe[i],&m);}}
	for(int i=0;i<nv;i++){float dc=hypotf(V[i].x-cam.x,V[i].z-cam.z);if(!visible(V[i].x,V[i].z,1.2f)||dc>26||dc<(D.on?1.f:.65f))continue;eclaire(i==DAME?9.2f:V[i].z);persoDessine(&V[i],1);
		if(i==FILLE){tampon(&pR);m=place(V[i].x,V[i].y+.70f,V[i].z,V[i].a,1.12f);Mtx_Translate(&m,0,0,.17f,true);Mtx_RotateX(&m,-angC,true);dessine(&pR,mCorde,&m);}}
	if(hypotf(E_.x-cam.x,E_.z-cam.z)>.65f&&E_.z>-1.3f){eclaire(E_.z);persoDessine(&E_,1);}eclaire(A.z);float g=mueForce();if(g>0)teinte(1,1,1,.75f*g,.50f*g,.55f*g);if(A.z>-1.3f)persoDessine(&A,1+.03f*g);teinte(1,1,1,0,0,0);}
void rueAmbiance(float dt){ // fleurs de tilleul
	if(hasard(0,1)<dt*7){float x=cam.cx+hasard(-6,6),z=borne(cam.cz+hasard(-6,6),.5f,13.5f);particule(x,hasard(2.4f,3.6f),z,hasard(-.25f,.10f),hasard(-.45f,-.28f),hasard(-.12f,.12f),hasard(4,6),.028f,0xF8F0A0FF,T_ROND,false);}
	if(main_&&!lend&&!tCede&&var("rue")!=DEHORS&&hasard(0,1)<dt*14)particule(23.76f+hasard(-.5f,.5f),1.1f+hasard(-.35f,.5f),.06f,hasard(-.05f,.05f),hasard(.1f,.3f),.05f,1.4f,hasard(.06f,.14f),0xFF9040A0,T_HALO,true);}
// ------------------------------------------------ écrans
void rueHaut(void){
	if(var("rue")==ENIGME&&!D.on){cadre(6,166,388,70,COUL(28,13,26,236),OR_);cadre(8,146,90,90,COUL(28,13,26,255),OR_);if(range()&&tRes<=0){portrait(11,149,84,"Angel",formeA(),0,false);txt(108,176,2,COUL(226,206,190,255),GAUCHE,280,"Chaque voisin est maintenant dans les deux colonnes.");}else{portrait(11,149,84,tRes>0?"Angel":NOM[sel],tRes>0?formeA():0,tRes>0?3:0,false);if(tRes<=0)txt(108,172,2,CLAIR,GAUCHE,280,"%s",DIT[sel]);}return;}
	int o=!*plan?objet():-1;if(o>=0){cadre(110,206,180,26,COUL(28,13,26,220),OR_);txt(200,209,2,CLAIR,CENTRE,0,"%s",lieu.obj[o].nom);}}
void rueBas(void){
	int e=var("rue");if(e==ENIGME&&!D.on){enigmeBas();return;}
	if(D.on||e==ARRIVEE||*plan){conversation();return;}
	txt(16,6,2,CLAIR,GAUCHE,0,"Rue des Tilleuls");txt(304,10,1,GRIS,DROITE,0,"START : pause");rect(16,29,288,1,OR_);
	// le plan de la rue
#define X_(x) (16+(x)*6)
#define Z_(z) (47+(z)*6)
	static const float M[][3]={{0,8,0},{8,18,0},{25,34,0},{34,42,0},{42,48,0},{0,6,1},{6,17,1},{17,26,1},{26,37,1},{37,48,1}};rect(16,47,288,84,0xFF6A5A60);rect(16,47,288,24,0xFF86767C);rect(16,113,288,18,0xFF86767C);
	for(int i=0;i<10;i++)rect(X_(M[i][0])+1,M[i][2]?131:36,(M[i][1]-M[i][0])*6-2,11,0xFF4C3850);rect(X_(18),36,42,11,0xFF4060B0);txt(X_(21.5f),35,1,CLAIR,CENTRE,0,"?");
	for(int i=0;i<lieu.nm;i++){float*m=lieu.mur[i],w=m[2]-m[0],h=m[3]-m[1];if(w*h>2)rect(X_(m[0]),Z_(m[1]),w*6,h*6,0xFFA890D8);else if(fabsf(w-.44f)<.01f)C2D_DrawCircleSolid(X_(m[0]+.22f),Z_(m[1]+.22f),.5f,5,0xFF5C8868);}
	for(int i=0;i<4;i++){float x=X_(V[i].x),z=Z_(borne(V[i].z,.6f,13.4f));bool v=var(lend?LEND[i]:VAR[i]);float r=v?3:4+sinf(temps*4+i);C2D_DrawCircleSolid(x,z,.5f,r+1.5f,FOND);C2D_DrawCircleSolid(x,z,.5f,r,v?GRIS:0xFF60C8FF);}
	C2D_DrawCircleSolid(X_(E_.x),Z_(E_.z),.5f,3,0xFF88A898);{float x=X_(A.x),z=Z_(A.z),s=sinf(A.a),c=cosf(A.a);C2D_DrawTriangle(x+s*8,z+c*8,CLAIR,x-s*4+c*5,z-c*4-s*5,CLAIR,x-s*4-c*5,z-c*4+s*5,CLAIR,.5f);C2D_DrawTriangle(x+s*6,z+c*6,0xFF3828D8,x-s*2.6f+c*3.4f,z-c*2.6f-s*3.4f,0xFF3828D8,x-s*2.6f-c*3.4f,z-c*2.6f+s*3.4f,0xFF3828D8,.5f);}
	int o=objet(),n=entendus();if(lend){txt(16,148,2,OR_,GAUCHE,0,"Rejoins le bout de la rue.");float x=X_(3.2f)+2*sinf(temps*4);C2D_DrawTriangle(x-5,92,OR_,x+4,86,OR_,x+4,98,OR_,.5f);}else if(e==MUR)txt(16,148,2,OR_,GAUCHE,0,"Pose ta main sur le mur.");else txt(16,148,2,OR_,GAUCHE,0,"Voisins entendus : %d sur 4",n);
	txt(16,170,1,GRIS,GAUCHE,0,"B : courir     L et R : tourner la vue");
	bool mur=o>=0&&!strcmp(lieu.obj[o].id,"mur");bouton(8,194,98,40,o>=0,"A",mur?"Mur":o>=0&&!strcmp(lieu.obj[o].id,"partir")?"Partir":"Parler");bouton(111,194,98,40,true,"X","Notes");bouton(214,194,98,40,true,"Y","Forme");}
#ifdef AUTOTEST
void rueVers(float dx,float dz){float a=atan2f(dx,dz)-yaw;In.x=-sinf(a);In.z=-cosf(a);}
void rueFacteur(float*x,float*z){*x=V[FACT].x;*z=V[FACT].z;}
float rueRap(void){return rap;}
#endif
