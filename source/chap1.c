// Chapitre 1 : la carte de titre, puis la scène 1, « Une place vide ». Si Angel a dit la vérité au téléphone, elle se joue devant le cabinet (ici) ; sinon, rue des Tilleuls (rue.c).
#include "jeu.h"
static Paquet pS;static Perso H;static bool pret,part,finie,poche_;static int mDeco,mCiel,mSac,sac;static char plan[16];static float tObj;      // sac : 0 dans les mains d'Hélène, 1 avec Angel
void chapPoche(Pose*p){poseRepos(p,temps);p->ap[1]=.10f;p->ae[1]=1.05f;p->ar[1]=.30f;p->hx=.16f;p->hy=-.10f;}
void chapFin(void){varMet("scene",9);sauve();va(FIN);noir=1;noirBut=0;musique("titre");}
// ------------------------------------------------ la carte de titre
void chapEntre(void){varMet("scene",8);varMet("seuil",0);varMet("matin2",0);sauve();va(CHAPITRE);noir=1;noirBut=0;musique("");}
void chapMaj(void){if((tEtat>4.6f||(tEtat>1.2f&&(In.a||In.start||In.touche)))&&noirBut<1){noirBut=1;}if(noirBut>=1&&noir>=1&&tEtat>1.2f)chapReprend();}
void chapHaut(void){
	rect(0,0,400,240,FOND);float o=doux((tEtat-.3f)*.8f);
	for(int i=3;i>0;i--)txt(200,104+i*13*doux((tEtat-.8f)*.6f),2,COUL(200,110,100,(int)(o*(i==1?90:i==2?50:26))),CENTRE,0,"Les traces du passé");
	txt(200,76,1,COUL(226,178,96,(int)(255*o)),CENTRE,0,"Chapitre 1");rect(200-70*o,96,140*o,1,COUL(226,178,96,(int)(200*o)));txt(200,104,2,COUL(255,244,236,(int)(255*o)),CENTRE,0,"Les traces du passé");}
// ------------------------------------------------ devant le cabinet
static void cadrer(const char*p){snprintf(plan,16,"%s",strcmp(p,"libre")?p:"");camVite=true;}
static void charge_(void){
	tailleurCharge();marchalCharge();portraitsCabinet();if(!pret){pret=true;paquetLit(&pS,"persos/pain.bin");mSac=modele(&pS,"sac");}
	mDeco=modele(&lieu.decor,"decor");mCiel=modele(&lieu.decor,"ciel");textesLit("textes/chapitre1.txt");nAnciens=0;tenueAngel=1;D.on=false;D.nc=0;pause_=journal_=false;
	memset(&A,0,sizeof A);memset(&E_,0,sizeof E_);memset(&H,0,sizeof H);E_.corps=&corpsElior;H.corps=&corpsHelene;lieuPoint("helene",&H.x,&H.z,&H.a);
	part=finie=poche_=false;tObj=0;bool vu=var("seuil");sac=vu;if(vu){A.x=var("px")/100.f;A.z=var("pz")/100.f;A.a=var("pa")/100.f;if(!lieuLibre(A.x,A.z,.24f))lieuPoint("devant",&A.x,&A.z,&A.a);E_.x=A.x-.95f;E_.z=A.z+.3f;E_.a=A.a;if(!lieuLibre(E_.x,E_.z,.24f)){E_.x=A.x;E_.z=A.z;}}
	else{varMet("forme",0);lieuPoint("angel",&A.x,&A.z,&A.a);lieuPoint("elior",&E_.x,&E_.z,&E_.a);}
	if(var("helene_partie"))H.x=-9;costumeCharge();formeMet(var("forme"));cadrer(vu?"libre":"large");va(SEUIL);noir=1;noirBut=0;musique("absence");noter();sauve();J("memoire lineaire libre %lu Ko",(unsigned long)linearSpaceFree()/1024);}
void chapReprend(void){noir=noirBut=1;if(var("choix_helene")==2)rueLendemain();else{sauve();lieuDemande("seuil",charge_);}}
static void libre_(void){plan[0]=0;camVite=true;varMet("seuil",1);noter();sauve();}
static void retour(void){plan[0]=0;camVite=true;noter();sauve();}
static void finDepart(void){finie=true;noirBut=1;musique("");}
bool seuilAction(const char*a){
	if(!strncmp(a,"plan ",5)){cadrer(a+5);return true;}
	if(!strcmp(a,"pain")){sac=1;tObj=3.4f;son(S_VALIDE,.6f);return true;}
	if(!strcmp(a,"rentre")){part=true;return true;}
	if(!strcmp(a,"poche")){poche_=true;return true;}
	return false;}
static int objet(void){return D.on||*plan||finie?-1:lieuObjet(A.x,A.z,A.a);}
static void regarde(Perso*p,float x,float z,float dt,float v){p->a+=ecart(p->a,atan2f(x-p->x,z-p->z))*(1-expf(-dt*v));}
static const char*const OBJ[4]={"boite","plaque","banc","helene"},*const DIT[4]={"seuil_boite","seuil_plaque","seuil_banc","helene_seuil"},*const VU[3]={"vu_boite","vu_plaque","vu_banc"};
static void examine(const char*id){
	A.vit=0;if(!strcmp(id,"partir")){lieuPoint("fin_angel",&A.x,&A.z,&A.a);lieuPoint("fin_elior",&E_.x,&E_.z,&E_.a);E_.vit=0;if(formeA()!=FEMININE)formeMet(FEMININE);if(H.x>9||part)H.x=-9;noir=1;noirBut=0;dialogue("depart",finDepart);return;}
	for(int i=0;i<4;i++)if(!strcmp(id,OBJ[i])){if(i==3)cadrer("duo");dialogue(DIT[i],retour);}}
void seuilJoue(float dt){
	Pose p,h;const Pose*q=NULL;if(tObj>0)tObj-=dt;
	if(finie&&noir>=1){finie=false;chapFin();return;}
	for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,"helene"))lieu.obj[i].r=part||H.x<0?0:1.40f;
	// Hélène : le sac contre elle, puis elle rentre par où Angel est arrivé
	H.vit=0;poseRepos(&h,temps+5);if(!sac){h.ap[0]=h.ap[1]=.50f;h.ae[0]=h.ae[1]=1.25f;h.ar[0]=h.ar[1]=-.16f;if(!strcmp(plan,"sac")){h.ap[0]=h.ap[1]=.95f;h.ae[0]=h.ae[1]=.55f;}h.hx=.06f;}else{h.ap[0]=h.ap[1]=.30f;h.ae[0]=h.ae[1]=1.05f;h.ar[0]=h.ar[1]=-.10f;}
	if(D.on&&!D.nc&&D.a<D.n&&!strcmp(D.qui,"Hélène"))h.hx+=.04f*sinf(temps*8);
	if(part&&H.x>-6){persoVers(&H,H.z<2.6f&&H.x>5.5f?5.4f:-7,3.0f,1.2f,dt);persoMaj(&H,dt,NULL);}else{if(H.x>0&&!part)regarde(&H,A.x,A.z,dt,2.5f);persoMaj(&H,dt,&h);}
	if(!var("seuil")&&!D.on){float x,z,a;lieuPoint("devant",&x,&z,&a);bool la=persoVers(&A,x,z,1.45f,dt);lieuPoint("derriere",&x,&z,&a);la&=persoVers(&E_,x,z,1.45f,dt);if(la&&noir<.2f)dialogue("seuil_arrivee",libre_);}
	else{
		if(!D.on&&!*plan&&!mueEnCours()&&noir<.4f&&!finie){float v=hypotf(In.x,In.z);
			if(v>.05f){A.a+=ecart(A.a,atan2f(In.x,In.z))*(1-expf(-dt*11));float x=A.x,z=A.z,s=v*(In.bt?4.0f:2.4f);lieuGlisse(&A.x,&A.z,In.x/v*s*dt,In.z/v*s*dt,.22f);float dx=A.x-H.x,dz=A.z-H.z,d=hypotf(dx,dz);if(d<.55f&&d>.01f)lieuGlisse(&A.x,&A.z,dx/d*(.55f-d),dz/d*(.55f-d),.22f);A.vit=hypotf(A.x-x,A.z-z)/dt;}else A.vit=0;
			int o=objet();if(o>=0&&(In.a||dans(8,194,98,40)))examine(lieu.obj[o].id);else if(In.y||dans(214,194,98,40)){A.vit=0;mueVers(!formeA());}else if(In.x_||dans(111,194,98,40)){journal_=true;son(S_PAGE,.5f);}else if(In.start||dans(236,2,80,26))pause_=true;}
		else A.vit=0;
		if(D.on||*plan){E_.vit=0;if(strcmp(plan,"loin")&&strcmp(plan,"poche")){if(H.x>0&&!part&&*plan){regarde(&A,H.x,H.z,dt,5);regarde(&E_,H.x,H.z,dt,4);}else regarde(&E_,A.x,A.z,dt,4);}}else suit(dt);}
	if(poche_){chapPoche(&p);q=&p;}else if(!strcmp(plan,"sac")&&sac){poseRepos(&p,temps);p.ap[0]=p.ap[1]=.75f;p.ae[0]=p.ae[1]=.95f;p.ar[0]=p.ar[1]=-.12f;q=&p;}
	Pose m;if(mueJoue(dt,&m))q=&m;persoMaj(&A,dt,q);persoMaj(&E_,dt,NULL);}
// ------------------------------------------------ image
void seuilCamera(Camera*c){
	if(!strcmp(plan,"duo")){float dx=H.x-A.x,dz=H.z-A.z,d=hypotf(dx,dz)+.01f;dx/=d;dz/=d;float mx=(A.x+H.x)/2,mz=(A.z+H.z)/2,m=-9;for(int s=-1;s<2;s+=2){float x=mx-dz*2.7f*s-dx*.5f,z=mz+dx*2.7f*s-dz*.5f,n=hypotf(x-E_.x,z-E_.z)-(z<1.2f?20:0);if(n>m){m=n;*c=(Camera){x,1.50f,z,mx+dx*.10f,1.14f,mz+dz*.10f,38};}}return;}
	if(*plan)for(int i=0;i<lieu.np;i++)if(!strcmp(lieu.plan[i].id,plan)){*c=lieu.plan[i].c;if(!strcmp(plan,"large"))c->z-=.9f*doux(tEtat/7);return;}
	float x=borne(A.x,2.6f,13.4f);*c=(Camera){mix(8,x,.86f),1.95f,A.z+(D.on?4.4f:5.3f),mix(8,x,.94f),1.18f,A.z-1.4f,42};}
void seuilOmbres(void(*o)(float,float,float)){o(A.x,A.z,.42f*A.corps->taille);o(E_.x,E_.z,.42f);if(H.x>-6)o(H.x,H.z,.40f);}
static void halo(float x,float y,float z,float s,float a){float d[3];droiteCamera(d);float dd[3]={d[0]*s,0,d[2]*s},h[3]={0,s,0};u8 c[4]={255,214,120,(u8)(255*a)};dynQuad(x,y,z,dd,h,T_HALO,c);dd[0]*=.45f;dd[2]*=.45f;h[1]*=.45f;dynQuad(x,y,z,dd,h,T_ROND,c);}
void seuilLueurs(void){
	if(D.on||*plan||mueEnCours()||!var("seuil"))return;int o=objet();static const float Y[3]={1.86f,2.20f,1.22f};
	for(int k=0;k<lieu.no;k++)for(int i=0;i<3;i++)if(!strcmp(lieu.obj[k].id,OBJ[i])&&!var(VU[i]))halo(lieu.obj[k].rx,Y[i]+.03f*sinf(temps*2.2f+k),lieu.obj[k].rz+.25f,(k==o?.14f:.10f)+.012f*sinf(temps*4+k),k==o?1:.8f);
	if(H.x>0&&!part&&!var("note_assiettes"))halo(H.x,2.05f+.04f*sinf(temps*2.2f),H.z,.12f,.85f);}
void seuilDessine(void){
	C3D_Mtx m=place(cam.x,0,cam.z,0,1);tampon(&lieu.decor);lumiere(1,1,1,0,0,0);dessine(&lieu.decor,mCiel,&m);Mtx_Identity(&m);brouillard(16,34,.94f,0xFFC6E2F8);dessine(&lieu.decor,mDeco,&m);
	lumiere(.66f,.62f,.68f,.42f,.36f,.28f);persoDessine(&E_,1);if(H.x>-6)persoDessine(&H,1);float g=mueForce();if(g>0)teinte(1,1,1,.75f*g,.50f*g,.55f*g);persoDessine(&A,1+.03f*g);teinte(1,1,1,0,0,0);
	if(!sac||!strcmp(plan,"sac")){Perso*p=sac?&A:&H;float d=sac?.34f:!strcmp(plan,"sac")?.40f:.24f;m=place(p->x+sinf(p->a)*d,sac?.90f:.86f,p->z+cosf(p->a)*d,p->a,1);tampon(&pS);dessine(&pS,mSac,&m);}}
void seuilAmbiance(float dt){if(hasard(0,1)<dt*4)particule(cam.cx+hasard(-5,5),hasard(2.4f,3.6f),hasard(.4f,4.5f),hasard(-.25f,.10f),hasard(-.45f,-.28f),hasard(-.12f,.12f),hasard(4,6),.026f,0xF8F0A0FF,T_ROND,false);}
// ------------------------------------------------ écrans
void seuilHaut(void){
	if(tObj>0){float o=doux(tObj*2)*doux((3.4f-tObj)*4);u8 a=255*o;cadre(108,12,184,42,COUL(28,13,26,(u8)(a*.92f)),COUL(226,178,96,a));txt(200,15,1,COUL(226,178,96,a),CENTRE,0,"Objet reçu");txt(200,29,2,COUL(255,244,236,a),CENTRE,0,"Pain tiède");}
	int o=objet();if(o>=0&&noir<.4f){cadre(110,206,180,26,COUL(28,13,26,220),OR_);txt(200,209,2,CLAIR,CENTRE,0,"%s",lieu.obj[o].nom);}}
void seuilBas(void){
	if(D.on||*plan||!var("seuil")||finie){conversation();return;}
	txt(16,6,2,CLAIR,GAUCHE,0,"Une place vide");txt(304,10,1,GRIS,DROITE,0,"START : pause");rect(16,29,288,1,OR_);static const char*const L[4]={"Parler à Hélène","La boîte aux lettres","La plaque","Le banc"};
	for(int i=0;i<4;i++){bool v=i?var(VU[i-1]):var("note_assiettes")||var("helene_partie");float y=38+i*25;cadre(18,y,16,16,v?ROUGE_:FOND,v?OR_:ETEINT);if(v){C2D_DrawLine(21,y+8,CLAIR,25,y+12,CLAIR,2,.5f);C2D_DrawLine(25,y+12,CLAIR,31,y+4,CLAIR,2,.5f);}txt(42,y-2,2,v?GRIS:CLAIR,GAUCHE,0,"%s",L[i]);}
	txt(16,144,1,OR_,GAUCHE,288,"Quand tu veux, pars vers la droite.");txt(16,170,1,GRIS,GAUCHE,0,"B : courir");int o=objet();const char*id=o>=0?lieu.obj[o].id:"";bouton(8,194,98,40,o>=0,"A",!strcmp(id,"helene")?"Parler":!strcmp(id,"partir")?"Partir":"Voir");bouton(111,194,98,40,true,"X","Notes");bouton(214,194,98,40,true,"Y","Forme");}
#ifdef AUTOTEST
void chapRobot(void){
	if(D.on||*plan||noir>.2f||mueEnCours()||!var("seuil")||part)return;static int k,bl;static const struct{float x,z;const char*id;}R[]={{5.55f,2.2f,NULL},{5.55f,.85f,"boite"},{5.6f,2.4f,NULL},{6.9f,2.3f,"helene"},{8.05f,2.3f,NULL},{8.05f,.85f,"plaque"},{10.0f,1.8f,"banc"},{12.0f,2.3f,NULL},{14.7f,1.6f,"partir"}};
	if(k>8)k=0;float dx=R[k].x-A.x,dz=R[k].z-A.z,d=hypotf(dx,dz);if(d>.14f&&++bl<400){In.x=dx/d*fminf(1,d*3);In.z=dz/d*fminf(1,d*3);return;}if(bl>=400)J("ROBOT bloque seuil %d en %.2f %.2f",k,A.x,A.z);bl=0;
	if(R[k].id){for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,R[k].id))A.a=atan2f(lieu.obj[i].rx-A.x,lieu.obj[i].rz-A.z);int o=objet();if(o<0||strcmp(lieu.obj[o].id,R[k].id))J("ROBOT seuil : %s hors de portee",R[k].id);else In.a=true;}J("robot seuil %d",k);k++;}
#endif
