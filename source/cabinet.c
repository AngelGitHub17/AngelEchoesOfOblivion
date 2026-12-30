// Prologue, scène 2 : « Le cabinet ». Hélène et Paul, les questions, la photo, l'appel aux archives.
#include "jeu.h"
Corps corpsTailleur,corpsHelene,corpsPaul;
enum{OUVERTURE,QUESTIONS,PHOTO,SUITE};               // var("cab")
static Paquet pT,pM;static bool pret;static C2D_SpriteSheet shPhoto;static int mTel,mComb,mPhoto;
static Perso H,P_;static bool mains,manche,tel,seuls,photoVue,force,finie;static char plan[16],planF[16];static int qui,quoi;static char dernier[64];
static float zx,zy,zz;static int prisX,prisY;static bool pris;static char*legendes;
static const char*QUI[2]={"helene","paul"},*NOMQ[2]={"Hélène","Paul"},*QUOI[3]={"adresse","mere","preuve"},*TXQ[3]={"L’adresse ?","Votre mère ?","Une preuve ?"};
static bool posee(int p,int q){char v[24];snprintf(v,24,"q_%s_%s",QUI[p],QUOI[q]);return var(v);}
// la preuve vient en dernier, et celle de Paul répond à celle d'Hélène
static bool ouverte(int p,int q){if(q<2)return true;for(int i=0;i<4;i++)if(!posee(i&1,i>>1))return false;return p==0||posee(0,2);}
static void etape(int e){varMet("cab",e);varMet("scene",2);sauve();J("cabinet etape %d",e);}
static void finOuverture(void){etape(QUESTIONS);}
static void finQuestion(void){if(posee(1,2)){zz=.415f;zx=384;zy=256;etape(PHOTO);tEtat=0;}else sauve();}
static void finScene(void){finie=true;noirBut=1;}
void tailleurCharge(void){static bool la;if(la)return;la=true;paquetLit(&pT,"persos/tailleur.bin");corpsTailleur=corps(&pT,"t_",.84f,.205f);}
void marchalCharge(void){static bool la;if(la)return;la=true;paquetLit(&pM,"persos/marchal.bin");corpsHelene=corps(&pM,"h_",.86f,.21f);corpsPaul=corps(&pM,"p_",.93f,.25f);corpsPaul.nu=modele(&pM,"p_nu");}
static void charge_(void){
	tailleurCharge();marchalCharge();if(!pret){pret=true;mTel=modele(&pM,"telephone");mComb=modele(&pM,"combine");mPhoto=modele(&pM,"photo");shPhoto=C2D_SpriteSheetLoad(chemin("photo.t3x"));portraitsCabinet();legendes=lire("textes/photo.txt",NULL,false);}
	textesLit("textes/cabinet.txt");nAnciens=0;tenueAngel=1;
	memset(&A,0,sizeof A);memset(&E_,0,sizeof E_);memset(&H,0,sizeof H);memset(&P_,0,sizeof P_);A.corps=&corpsTailleur;E_.corps=&corpsElior;H.corps=&corpsHelene;P_.corps=&corpsPaul;
	lieuPoint("angel",&A.x,&A.z,&A.a);lieuPoint("elior",&E_.x,&E_.z,&E_.a);lieuPoint("helene",&H.x,&H.z,&H.a);lieuPoint("paul",&P_.x,&P_.z,&P_.a);
	int e=var("cab");mains=e<PHOTO;manche=e>=PHOTO;tel=seuls=force=finie=false;photoVue=e>=PHOTO;qui=quoi=0;strcpy(plan,"general");dernier[0]=0;zz=.415f;zx=384;zy=256;
	va(CAB);noir=1;noirBut=0;camVite=true;musique("affaire");
	if(e==OUVERTURE)sauve();if(e==SUITE)dialogue("cabinet_photo",finScene);J("memoire lineaire libre %lu Ko",(unsigned long)linearSpaceFree()/1024);}
void cabEntre(void){varMet("scene",2);lieuDemande("cabinet",charge_);}
bool cabLibre(void){return etat==CAB&&var("cab")==QUESTIONS&&!D.on;}
bool cabAction(const char*a){
	if(!strncmp(a,"plan ",5)){snprintf(planF,16,"%s",a+5);force=true;return true;}
	if(!strcmp(a,"manche")){manche=true;son(S_PAGE,.5f);return true;}
	if(!strcmp(a,"lache")){mains=false;return true;}
	if(!strcmp(a,"sort_photo")){photoVue=true;return true;}
	if(!strcmp(a,"telephone")){tel=true;son(S_TEL,.5f);return true;}
	if(!strcmp(a,"clients_sortis")){tel=false;seuls=true;noir=1;noirBut=0;E_.x=3.75f;E_.z=1.30f;E_.a=-.85f;return true;}
	return false;}
static bool parle(const char*n){return D.on&&!D.nc&&D.a<D.n&&!strcmp(D.qui,n);}
static void assis(Pose*p,float bas,float ph,bool dit){*p=(Pose){0};float s=sinf(temps*1.5f+ph);p->bas=bas;p->lp[0]=p->lp[1]=1.45f;p->lk[0]=p->lk[1]=1.45f;p->tx=.03f+.012f*s;p->hx=-.04f;p->ap[0]=p->ap[1]=.42f;p->ae[0]=p->ae[1]=.85f;p->ar[0]=p->ar[1]=.08f;if(dit){p->hx+=.05f*sinf(temps*8.5f);p->ty=.05f*sinf(temps*2.3f);}}
void cabJoue(float dt){
	int e=var("cab");Pose p;
	if(e==OUVERTURE&&!D.on&&tEtat>1.6f&&noir<.2f)dialogue("cabinet_ouverture",finOuverture);
	if(finie&&noir>=1){finie=false;varMet("scene",3);varMet("cab",0);varMet("rue",0);sauve();rueEntre();return;}
	bool regH=!strcmp(D.qui,"Hélène"),regP=!strcmp(D.qui,"Paul");if(!D.on){regH=qui==0;regP=qui==1;}
	assis(&p,-.30f,0,parle("Angel"));p.hy=regH?.20f:regP?-.18f:0;p.ap[0]=.62f;p.ae[0]=1.0f;p.ap[1]=.70f;p.ae[1]=1.0f+(cabLibre()?0:.05f*sinf(temps*5));if(tel){p.ap[1]=.75f;p.ae[1]=2.45f;p.ar[1]=.50f;p.hy=-.05f;p.hx=.02f;}if(seuls){p.hy=.55f;p.tx=-.02f;}
	persoMaj(&A,dt,&p);
	assis(&p,-.31f,2,parle("Hélène"));p.hy=regP&&D.on?.75f:.14f;if(mains){p.ar[0]=.52f;p.ap[0]=.20f;p.ae[0]=.45f;}else{p.hy=-.25f;p.hx=.10f;if(regH)p.hy=.14f;}persoMaj(&H,dt,&p);
	assis(&p,-.355f,4,parle("Paul"));p.hy=regH&&D.on?-.75f:-.12f;if(mains){p.ar[1]=.50f;p.ap[1]=.22f;p.ae[1]=.45f;}if(manche&&!photoVue){p.ap[0]=1.05f;p.ae[0]=.95f;p.hx=.16f;p.hy=.15f;}if(photoVue&&e<SUITE){p.ap[1]=1.0f;p.ae[1]=.55f;p.tx=.12f;}P_.nu=manche;persoMaj(&P_,dt,&p);
	E_.vit=0;persoMaj(&E_,dt,NULL);
	// le cadre suit celui qui parle
	const char*v=plan;if(D.on&&strncmp(dernier,D.t,63)){snprintf(dernier,64,"%.63s",D.t);v=force?planF:!strcmp(D.qui,"Angel")?"angel":regH?"helene":regP?"paul":!strcmp(D.qui,"Elior")?"elior":"general";force=false;}
	else if(cabLibre())v=qui?"paul":"helene";
	if(strcmp(v,plan)){camVite=!cabLibre();snprintf(plan,16,"%s",v);}}
void cabCamera(Camera*c){*c=lieu.plan[0].c;if(!strcmp(plan,"fin")){*c=(Camera){5.35f,1.65f,4.45f,2.85f,.84f,1.95f,38};return;}for(int i=0;i<lieu.np;i++)if(!strcmp(lieu.plan[i].id,plan))*c=lieu.plan[i].c;}
void cabOmbres(void(*o)(float,float,float)){o(A.x,A.z,.40f);o(E_.x,E_.z,.42f);if(!seuls){o(H.x,H.z,.40f);o(P_.x,P_.z,.44f);}}
void cabDessine(void){
	C3D_Mtx m;tampon(&pM);lumiere(.80f,.76f,.80f,.22f,.18f,.14f);m=place(3.12f,.79f,3.78f,PI/2,1);dessine(&pM,mTel,&m);if(!tel){m=place(3.12f,.90f,3.78f,0,1);Mtx_RotateX(&m,-PI/2,true);dessine(&pM,mComb,&m);}
	if(photoVue&&var("cab")>=SUITE){m=place(3.12f,.812f,3.18f,PI/2,1);Mtx_RotateX(&m,-PI/2,true);dessine(&pM,mPhoto,&m);}
	lumiere(.70f,.66f,.72f,.36f,.32f,.28f);lampe(3.1f,1.6f,1.6f,5.f,.34f,.27f,.17f);persoDessine(&A,1);persoDessine(&E_,1);if(!seuls){persoDessine(&H,1);persoDessine(&P_,1);}
	tampon(&pM);if(tel){m=place(A.main.r[0].w+.03f,A.main.r[1].w+.03f,A.main.r[2].w+.07f,0,1.15f);Mtx_RotateZ(&m,.30f,true);dessine(&pM,mComb,&m);}
	if(photoVue&&var("cab")<SUITE&&!seuls){m=P_.main;Mtx_Translate(&m,0,-.03f,.07f,true);Mtx_RotateX(&m,-.9f,true);Mtx_RotateY(&m,PI,true);dessine(&pM,mPhoto,&m);}}
// ------------------------------------------------ écrans
static const char*legende(char*o){float bd=1e9;*o=0;if(zz<.62f)return o;for(const char*l=legendes;l&&*l;){const char*e=strchr(l,'\n');float x,y,r;int n=0;if(*l!='#'&&sscanf(l,"%f %f %f|%n",&x,&y,&r,&n)==3&&n){float d=hypotf(zx-x,zy-y);if(d<r&&d/r<bd){bd=d/r;snprintf(o,160,"%.*s",(int)((e?e:l+strlen(l))-l-n),l+n);}}l=e?e+1:NULL;}return o;}
void cabHaut(void){
	if(var("cab")==PHOTO&&!D.on){char b[160];legende(b);cadre(20,186,360,42,COUL(28,13,26,236),OR_);txt(200,196,2,CLAIR,CENTRE,0,"%s",*b?b:zz<.62f?"La photographie de Paul":"...");return;}
	bulle(FEMININE);
	if(cabLibre()){float o=fminf(1,tEtat);cadre(118,206,164,26,COUL(28,13,26,(int)(220*o)),OR_);txt(200,209,2,CLAIR,CENTRE,0,"%s",NOMQ[qui]);}}
void cabBas(void){
	int e=var("cab");
	if(e==PHOTO&&!D.on){C2D_Image i=C2D_SpriteSheetGetImage(shPhoto,0);rect(0,0,320,240,FOND);C2D_DrawImageAt(i,floorf(160-zx*zz),floorf(106-zy*zz),.5f,NULL,zz,zz);rect(0,206,320,34,FOND);rect(0,206,320,1,OR_);bouton(6,210,44,27,zz<1.5f,NULL,"+");bouton(54,210,44,27,zz>.42f,NULL,"-");bouton(160,210,154,27,true,NULL,"Rendre la photo");return;}
	if(!cabLibre()){conversation();return;}
	for(int p=0;p<2;p++){bool s=p==qui;cadre(12+p*152,6,144,68,s?ROUGE_:0xFF2A1826,s?OR_:TRAIT);portrait(16+p*152,10,60,NOMQ[p],0,0,false);txt(82+p*152,18,2,s?CLAIR:GRIS,GAUCHE,0,"%s",NOMQ[p]);int n=0;for(int q=0;q<3;q++)n+=posee(p,q);txt(82+p*152,42,1,s?OR_:ETEINT,GAUCHE,0,"%d sur 3",n);}
	for(int q=0;q<3;q++){bool o=ouverte(qui,q),f=posee(qui,q);int y=82+q*38;cadre(12,y,296,33,q==quoi&&o?ROUGE_:0xFF2A1826,q==quoi?OR_:TRAIT);txt(28,y+6,2,!o?ETEINT:f?GRIS:CLAIR,GAUCHE,0,"%s",TXQ[q]);if(!o)txt(296,y+9,1,ETEINT,DROITE,0,qui&&ouverte(0,2)?"Demande d’abord à Hélène":"D’abord le reste");else if(f)txt(296,y+9,1,OR_,DROITE,0,"noté");}
	bouton(12,202,144,34,true,"X","Journal");bouton(164,202,144,34,false,NULL,"Pause");}
bool cabMenus(void){ // true : la touche a servi
	int e=var("cab");
	if(e==PHOTO&&!D.on){if(noir>.3f)return true;
		bool plus=In.r||dans(6,210,44,27),moins=In.l||dans(54,210,44,27);if(plus){zz=fminf(1.5f,zz*1.35f);son(S_BIP,.3f);}if(moins){zz=fmaxf(.415f,zz/1.35f);son(S_BIP,.3f);}
		zx+=In.x*9/zz*.5f;zy+=In.z*9/zz*.5f;if(In.tient&&In.ty<206){if(pris){zx-=(In.tx-prisX)/zz;zy-=(In.ty-prisY)/zz;}pris=true;prisX=In.tx;prisY=In.ty;}else pris=false;
		float mx=160/zz,my=104/zz;zx=mx>=384?384:borne(zx,mx,768-mx);zy=my>=256?256:borne(zy,my,512-my);
		if(tEtat>1&&(In.a||In.b||dans(160,210,154,27))){son(S_PAGE,.6f);etape(SUITE);dialogue("cabinet_photo",finScene);}return true;}
	if(!cabLibre()||noir>.4f)return false;
	if(In.gauche||In.droite){qui^=1;son(S_BIP,.4f);}if(In.haut){quoi=(quoi+2)%3;son(S_BIP,.4f);}if(In.bas){quoi=(quoi+1)%3;son(S_BIP,.4f);}
	for(int p=0;p<2;p++)if(dans(12+p*152,6,144,68)&&p!=qui){qui=p;son(S_BIP,.4f);}
	bool ok=In.a;for(int q=0;q<3;q++)if(dans(12,82+q*38,296,33)){quoi=q;ok=true;}
	if(ok){if(ouverte(qui,quoi)){char s[32];snprintf(s,32,"q_%s_%s",QUI[qui],QUOI[quoi]);son(S_VALIDE,.5f);dialogue(s,finQuestion);}else son(S_BIP,.5f);return true;}
	if(In.x_||dans(12,202,144,34)){journal_=true;son(S_PAGE,.5f);return true;}
	if(In.start||dans(164,202,144,34)){pause_=true;return true;}
	return true;}
int qui_(void){return qui;}
int quoi_(void){return quoi;}
