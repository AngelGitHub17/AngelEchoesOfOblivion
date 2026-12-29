// Le combat au tour par tour. Règles du dossier : ordre par la Vitesse, temps de repos, Retenue d'Angel, Stabilité du lieu.
#include "jeu.h"
enum{REPOS_,TOUR,CHOIX,AGIT,SUITE,GAGNE};
enum{ATT,RESO,ECHO,ACCORD,BARR,MALE,EMPR,THE,ATTEND,CENDRE};
enum{ENNEMI,ALLIE,AUCUNE};
typedef struct{const char*nom,*dit;int puis,repos,cible;}Act;
static const Act ACT[]={
	{"Attaquer","Un coup simple, toujours disponible.",20,0,ENNEMI},
	{"Résonance","Un sort puissant, selon la Retenue.",32,2,ENNEMI},
	{"Écho","Rejoue à 60 % la compétence d’Elior.",0,3,ENNEMI},
	{"Accord","Rend 25 de Stabilité au lieu.",0,3,AUCUNE},
	{"Barrière","Absorbe le prochain coup reçu.",0,2,ALLIE},
	{"Malédiction","Blesse un client pendant 3 tours.",30,3,ENNEMI},
	{"Emprise","Un client frappe pour vous, une fois.",0,4,ENNEMI},
	{"Thé d’Elior","Rend 40 PV.",40,0,ALLIE},
	{"Attendre","Passe le tour, repos plus court.",0,0,AUCUNE},
	{"La cendre","",10,0,ALLIE}};
static const int COMP[2][3]={{RESO,ECHO,ACCORD},{BARR,MALE,EMPR}};
static const char*PAL[3]={"Retenu","Ouvert","Libéré"},*PALD[3]={"Dégâts × 0,8     Stabilité + 5","Dégâts × 1     Stabilité inchangée","Dégâts × 1,6     Stabilité − 20"};
static const float FOIS[3]={.8f,1,1.6f};
typedef struct{const char*nom;Perso*p;float x,z,a,pv,pvm,vu,secoue,garde,male,empr;int att,mag,def,res,vit,repos[3],nMale;bool hors;}Comb;      // vu : PV affichés
static Comb C[5];Perso clients[3];float limite=4,stabilite=100;
static int phase,ordre[5],nOrdre,pos,manche,qui,nv,sel,selC,action_,cible_,palier,derniere,thes;static float t_,duree,stabVue,tremble;static bool aide;static bool fait,inverse,annonce,dit3,ditL,ditB,ditT,aide1;static void(*fin_)(void);
static struct{float x,y,z,t;char s[20];u32 c;}pop[8];
bool combatOn(void){return phase!=REPOS_;}
static void montre(const Comb*c,u32 col,const char*f,...){static int k;k=(k+1)%8;pop[k].x=c->p->x;pop[k].z=c->p->z;pop[k].y=1.95f*c->p->corps->taille+.05f;pop[k].t=1.3f;pop[k].c=col;va_list a;va_start(a,f);vsnprintf(pop[k].s,20,f,a);va_end(a);}
static int restants(void){int n=0;for(int i=2;i<5;i++)n+=!C[i].hors;return n;}
static void trie(int*o,int*n,bool inv){*n=0;for(int i=0;i<5;i++)if(!C[i].hors){int k=(*n)++;while(k>0&&(inv?C[o[k-1]].vit>C[i].vit:C[o[k-1]].vit<C[i].vit)){o[k]=o[k-1];k--;}o[k]=i;}}
static int calcul(int puis,int a,int d,float f){return (int)(puis*1.2f*2*a/(a+d)*f+.5f);}      // la formule du dossier, au niveau 1
static void eclats(const Comb*c,u32 col,int n,float v){for(int i=0;i<n;i++){float a=hasard(0,2*PI);particule(c->p->x+sinf(a)*.1f,hasard(.7f,1.3f),c->p->z+cosf(a)*.1f,sinf(a)*hasard(.4f,v),hasard(-.2f,v),cosf(a)*hasard(.4f,v),hasard(.3f,.7f),hasard(.02f,.06f),col,T_HALO,true);}}
static void frappe(int i,int d){
	Comb*c=&C[i];if(c->garde>0){int a=d*c->garde;d-=a;c->garde=0;son(S_BARRIERE,.6f);eclats(c,0x70FFB0FF,18,1.6f);montre(c,0xFFB0FF90,d>0?"− %d":"Absorbé",d);if(d<=0){J("combat %d absorbe",i);return;}}
	if(i<2&&c->pv<=ceilf(c->pvm*.1f)){son(S_BARRIERE,.6f);eclats(&C[1],0x70FFB0FF,14,1.4f);montre(c,0xFFB0FF90,"Bloqué");J("combat %d bloque",i);if(i==0&&!ditB){ditB=true;dialogue("combat_bloque",NULL);}if(i==1&&!ditT){ditT=true;dialogue("combat_tient",NULL);}return;}
	c->pv-=d;if(i<2)c->pv=fmaxf(c->pv,ceilf(c->pvm*.1f));c->secoue=.4f;son(S_COUP,.7f);montre(c,i<2?0xFF6060FF:0xFFFFFFFF,"− %d",d);if(i>1)eclats(c,0xFF8030FF,12,1.5f);
	if(c->pv<=0){c->pv=0;c->hors=true;c->nMale=0;c->empr=0;J("combat client %d a fini",i-1);}}
static void suivant(void);
static void ouvreTour(void){
	Comb*c=&C[qui];phase=TOUR;t_=.45f;fait=false;for(int k=0;k<3;k++)if(c->repos[k])c->repos[k]--;
	if(qui>1&&c->nMale>0){int d=calcul(10,C[1].mag,c->res,c->male);c->nMale--;eclats(c,0x40C070FF,10,.8f);frappe(qui,d);t_=.9f;}}
static void suivant(void){
	if(!restants()){phase=GAGNE;t_=3.2f;tremble=0;return;}
	do pos++;while(pos<nOrdre&&C[ordre[pos]].hors);
	if(pos>=nOrdre){manche++;inverse=annonce&&stabilite<50;if(stabilite>=50)annonce=false;trie(ordre,&nOrdre,inverse);pos=0;J("combat manche %d stabilite %.0f inverse %d A %.0f E %.0f",manche,stabilite,inverse,C[0].pv,C[1].pv);
		qui=ordre[0];ouvreTour();if(manche==2)dialogue("combat_tour2",NULL);else if(manche==3&&!dit3){dit3=true;dialogue("combat_tour3",NULL);}return;}
	qui=ordre[pos];ouvreTour();}
void combatDebut(void(*f)(void)){
	fin_=f;memset(C,0,sizeof C);memset(pop,0,sizeof pop);static const Comb B[5]={{.nom="Angel",.x=1.9f,.z=6.4f,.a=PI-.55f,.pvm=105,.att=11,.mag=16,.def=9,.res=12,.vit=12},{.nom="Elior",.x=6.2f,.z=6.6f,.a=PI+.55f,.pvm=120,.att=10,.mag=14,.def=13,.res=14,.vit=9},
		{.nom="Client de gauche",.x=2.8f,.z=4.35f,.a=-.2f,.pvm=70,.att=10,.mag=4,.def=4,.res=6,.vit=8},{.nom="Client du milieu",.x=4.05f,.z=4.1f,.pvm=70,.att=10,.mag=4,.def=4,.res=6,.vit=7},{.nom="Client de droite",.x=5.3f,.z=4.35f,.a=.2f,.pvm=70,.att=10,.mag=4,.def=4,.res=6,.vit=6}};
	for(int i=0;i<5;i++){C[i]=B[i];C[i].pv=C[i].vu=C[i].pvm;C[i].p=i==0?&A:i==1?&E_:&clients[i-2];C[i].p->x=C[i].x;C[i].p->z=C[i].z;C[i].p->a=C[i].a;C[i].p->vit=0;}
	stabilite=stabVue=100;limite=4;manche=1;aide=false;inverse=annonce=dit3=ditL=ditB=ditT=aide1=false;palier=1;derniere=-1;thes=2;nv=sel=0;tremble=0;trie(ordre,&nOrdre,false);pos=0;qui=ordre[0];camVite=true;ouvreTour();dialogue("combat_tour1",NULL);J("combat debut");}
// ------------------------------------------------ actions
static int cibleDe(int a){return a==ECHO?(derniere<0?ENNEMI:ACT[derniere].cible):ACT[a].cible;}
static int slot(int a){for(int k=0;k<3;k++)if(qui<2&&COMP[qui][k]==a)return k;return -1;}
static bool permis(int a){if(manche==1)return qui==0?a==ATT:a==BARR;int s=slot(a);if(s>=0&&C[qui].repos[s])return false;if(a==ECHO&&derniere<0)return false;if(a==THE)return thes>0;if(a==EMPR&&restants()<2)return false;return true;}
static void lance(int a,int c){
	action_=a;cible_=c;phase=AGIT;t_=0;fait=false;nv=0;int e=a==ECHO?derniere:a;bool coup=a==ATT||a==CENDRE;duree=coup?1.25f:e==RESO?1.75f:1.5f;if(!coup)son(e==BARR||e==THE||e==ACCORD?S_FORME:S_SORT,.5f);
	int s=slot(a);if(s>=0)C[qui].repos[s]=ACT[a].repos+1;J("combat %s : %s sur %d palier %d",C[qui].nom,ACT[a].nom,c,palier);}
static void effet(void){
	Comb*q=&C[qui],*c=&C[cible_];int a=action_;float f=1;bool angel=qui==0;
	if(angel&&(a==ATT||a==RESO||a==ECHO)){f=FOIS[palier];int v=var("retenue_vue");if(palier+1>v)varMet("retenue_vue",palier+1);}
	int e=a==ECHO?derniere:a;float g=a==ECHO?.6f*f:1;
	if(e==ATT)frappe(cible_,calcul(20,q->att,c->def,f));
	else if(e==RESO){frappe(cible_,calcul(32,q->mag,c->res,f));eclats(c,0xC050FFFF,26,2.2f);}
	else if(e==CENDRE)frappe(cible_,calcul(10,q->att,c->def,1));
	else if(e==BARR){c->garde=fminf(1,g);son(S_BARRIERE,.6f);montre(c,0xFFB0FF90,"Barrière");}
	else if(e==MALE){c->nMale=3;c->male=g;montre(c,0xFF90E0A0,"Maudit");eclats(c,0x40C070FF,20,1);}
	else if(e==EMPR){c->empr=g;montre(c,0xFF90E0A0,"Sous emprise");eclats(c,0xE0E040FF,20,1);}
	else if(e==THE){thes--;c->pv=fminf(c->pvm,c->pv+40);montre(c,0xFF90FFB0,"+ 40");son(S_TASSE,.7f);}
	else if(e==ACCORD){stabilite=fminf(100,stabilite+25);montre(q,0xFFFFE0A0,"Stabilité + 25");son(S_RESOUT,.5f);}
	else if(e==ATTEND){for(int k=0;k<3;k++)if(q->repos[k])q->repos[k]--;}
	if(qui==1&&slot(a)>=0)derniere=a;
	if(angel&&(a==ATT||a==RESO||a==ECHO)){if(palier==0)stabilite=fminf(100,stabilite+5);if(palier==2){stabilite=fmaxf(5,stabilite-20);son(S_SUIE,.8f);tremble=.9f;}}}
static void apres(void){ // ce qui se dit entre deux actions
	if(palier==2&&qui==0&&!ditL&&stabilite<100){ditL=true;dialogue("combat_libere",NULL);}
	if(stabilite<50&&!annonce&&restants()){annonce=true;if(!D.on)dialogue("combat_sous50",NULL);J("combat sous 50");}}
static void client(void){
	Comb*c=&C[qui];if(c->empr>0){int v=-1;for(int i=2;i<5;i++)if(i!=qui&&!C[i].hors&&(v<0||C[i].pv<C[v].pv))v=i;float g=c->empr;c->empr=0;if(v<0){suivant();return;}lance(CENDRE,v);C[qui].male=c->male;(void)g;J("combat emprise : %d frappe %d",qui,v);return;}
	int v=C[0].garde>0&&manche==1?0:C[1].garde>0&&manche==1?1:hasard(0,1)<.5f?0:1;lance(CENDRE,v);}
void combatJoue(float dt){
	Comb*q=&C[qui];
	for(int i=0;i<5;i++){C[i].vu+=(C[i].pv-C[i].vu)*(1-expf(-dt*6));C[i].secoue=fmaxf(0,C[i].secoue-dt);}for(int i=0;i<8;i++)if(pop[i].t>0){pop[i].t-=dt;pop[i].y+=dt*.35f;}
	stabVue+=(stabilite-stabVue)*(1-expf(-dt*5));tremble=fmaxf(0,tremble-dt);float but=borne(4-(100-stabilite)/20,.3f,4);limite+=borne(but-limite,-dt*1.1f,dt*1.1f);
	if(!D.on&&noir<.3f&&!mueEnCours()){
		if(phase==TOUR&&(t_-=dt)<=0){if(q->hors||!restants())suivant();else if(qui>1)client();else{phase=CHOIX;nv=0;sel=manche==1&&qui==1?1:0;t_=0;}}
		else if(phase==AGIT){t_+=dt;float h=action_==ATT||action_==CENDRE?.52f:action_==RESO?1.05f:.75f;if(!fait&&t_>=h){fait=true;effet();}if(t_>=duree){phase=SUITE;t_=.15f;apres();}}
		else if(phase==SUITE&&(t_-=dt)<=0)suivant();
		else if(phase==GAGNE&&(t_-=dt)<=0){phase=REPOS_;varMet("xp",var("xp")+10);J("combat gagne en %d manches, stabilite %.0f, A %.0f E %.0f",manche,stabilite,C[0].pv,C[1].pv);if(fin_)fin_();return;}}
	// les corps
	for(int i=0;i<5;i++){
		Comb*c=&C[i];Perso*p=c->p;Pose o;float s=sinf(temps*2.1f+i*1.7f);poseRepos(&o,temps+i);const Pose*w=&o;p->vit=0;float x=c->x,z=c->z,a=c->a;
		if(i<2){o.bas=-.05f;o.lp[0]=.28f;o.lp[1]=-.10f;o.lk[0]=.30f;o.lk[1]=.22f;o.tx=.10f+.015f*s;o.ap[0]=.70f;o.ae[0]=1.15f;o.ar[0]=.18f;o.ap[1]=.35f;o.ae[1]=1.35f;o.ar[1]=.22f;}
		else if(c->hors){o.tx=.28f;o.hx=.55f;o.ap[0]=o.ap[1]=.35f;o.ae[0]=o.ae[1]=.9f;o.ar[0]=o.ar[1]=-.12f;z-=.35f;}
		else{o.tx=.07f;o.tz=.05f*s;o.hx=.16f+.04f*s;o.ap[0]=o.ap[1]=.10f;o.ae[0]=o.ae[1]=.35f;}
		if(phase==AGIT&&i==qui){Comb*b=&C[cible_];bool coup=action_==ATT||action_==CENDRE;float dx=b->x-c->x,dz=b->z-c->z,d=hypotf(dx,dz)+.01f;if(cible_!=i)a=atan2f(dx,dz);
			if(coup){float k=t_<.38f?doux(t_/.38f):t_<.78f?1:1-doux((t_-.78f)/.42f),m=(d-.78f)/d;x+=dx*m*k;z+=dz*m*k;if(k<.97f&&t_<.4f){poseMarche(&o,t_*22,1);}else if(t_<.78f){float g=doux((t_-.38f)/.13f);o.ap[1]=mix(-.6f,1.55f,g);o.ae[1]=mix(1.6f,.08f,g);o.ty=mix(-.5f,.45f,g);o.tx=.18f;o.bas=-.06f;}else poseMarche(&o,t_*18,.6f);}
			else if(action_==THE||action_==ATTEND){o.ap[1]=1.05f;o.ae[1]=.9f;}
			else{float g=doux(t_/.45f)*(1-doux((t_-duree+.35f)/.3f));o.ap[0]=mix(o.ap[0],1.5f,g);o.ap[1]=mix(o.ap[1],1.6f,g);o.ae[0]=o.ae[1]=mix(1.2f,.15f,g);o.ar[0]=o.ar[1]=mix(.2f,.34f,g);o.hx=-.12f*g;o.tx=.02f;}}
		if(c->secoue>0){o.tx=-.22f;o.hx=-.2f;x+=.04f*sinf(c->secoue*60);}
		float v=1-expf(-dt*(phase==AGIT&&i==qui?26:9));p->x+=(x-p->x)*v;p->z+=(z-p->z)*v;p->a+=ecart(p->a,a)*(1-expf(-dt*10));
		if(i==0){Pose m;if(mueJoue(dt,&m))o=m;}persoMaj(p,dt,w);}}
// ------------------------------------------------ choisir
static int cibles(int*o){int t=cibleDe(action_),n=0;if(t==ENNEMI){for(int i=2;i<5;i++)if(!C[i].hors)o[n++]=i;}else for(int i=0;i<2;i++)o[n++]=i;return n;}
static void valide(int a){
	if(!permis(a)){son(S_BIP,.6f);return;}son(S_VALIDE,.5f);action_=a;if(cibleDe(a)==AUCUNE){lance(a,qui);return;}nv=3;selC=0;if(cibleDe(a)==ENNEMI){int o[3],n=cibles(o);for(int i=1;i<n;i++)if(C[o[i]].pv<C[o[selC]].pv)selC=i;}}
void combatMenus(void){
	if(phase!=CHOIX||noir>.3f||mueEnCours())return;
	if(In.start){pause_=true;return;}
	if(aide){if(In.a||In.b||In.x_||In.touche){aide=false;son(S_PAGE,.4f);}return;}
	if(nv==0&&(In.x_||dans(226,32,88,24))){aide=true;son(S_PAGE,.5f);return;}
	if(In.y&&manche>1&&qui==0&&nv==0){mueVers(!formeA());return;}
	if(qui==0&&manche>1){int p=palier;if(In.l)palier=palier>0?palier-1:0;if(In.r)palier=palier<2?palier+1:2;for(int i=0;i<3;i++)if(dans(6+i*104,186,100,28))palier=i;if(p!=palier){son(S_BIP,.5f);J("combat palier %d",palier);return;}}
	if(nv&&(In.b||dans(226,32,88,24))){nv=nv==3&&slot(action_)>=0?1:0;son(S_PAGE,.4f);return;}
	if(nv==0){int o=sel;if(In.gauche||In.droite)sel^=1;if(In.haut||In.bas)sel^=2;if(o!=sel)son(S_BIP,.4f);bool ok=In.a;for(int i=0;i<4;i++)if(dans(6+(i%2)*158,60+(i/2)*46,150,42)){sel=i;ok=true;}
		if(!ok)return;if(manche==1&&sel!=qui){son(S_BIP,.6f);return;}
		if(sel==0)valide(ATT);else if(sel==1){nv=1;selC=0;son(S_VALIDE,.5f);}else if(sel==2){if(permis(THE)){nv=2;son(S_VALIDE,.5f);}else son(S_BIP,.6f);}else valide(ATTEND);return;}
	int o[3],n=nv==1?3:nv==2?1:cibles(o);if(In.haut){selC=(selC+n-1)%n;son(S_BIP,.4f);}if(In.bas){selC=(selC+1)%n;son(S_BIP,.4f);}if(nv==3&&(In.gauche||In.droite)){selC=(selC+(In.droite?1:n-1))%n;son(S_BIP,.4f);}
	if(selC>=n)selC=0;bool ok=In.a;for(int i=0;i<n;i++)if(dans(6,60+i*40,308,36)){selC=i;ok=true;}if(!ok)return;
	if(nv==1)valide(COMP[qui][selC]);else if(nv==2)valide(THE);else{son(S_VALIDE,.5f);lance(action_,o[selC]);}}
// ------------------------------------------------ caméra : derrière celui qui choisit, à côté de ce qui se passe
static Camera face(const Comb*b){return (Camera){b->x+(b->x<4?.45f:-.45f),1.55f,b->z-2.9f,b->x,1.36f,b->z,44};}      // un des deux, vu de face
void combatCamera(Camera*c){
	Comb*q=&C[qui];*c=(Camera){4+(qui==0?-.5f:qui==1?.5f:0),2.35f,9.9f,4,1.18f,4.4f,44};
	if(phase==CHOIX&&nv==3&&cibleDe(action_)==ALLIE)*c=face(&C[selC&1]);
	else if(phase==AGIT){Comb*b=&C[cible_];int e=action_==ECHO?derniere:action_;
		if(qui>1&&cible_<2)*c=(Camera){b->x+(b->x<4?2.2f:-2.2f),1.55f,b->z-1.25f,b->x,1.28f,b->z-.35f,44};
		else if(cible_>1)*c=t_<.45f&&action_!=ATT&&qui<2?(Camera){q->x+(q->x<4?.9f:-.9f),1.5f,q->z-2.1f,q->x,1.38f,q->z,42}:(Camera){b->x+2.3f*(b->x<3.5f?1:b->x>4.5f?-1:q->x<4?1:-1),1.5f,b->z+1.95f,b->x,1.28f,b->z+.38f,46};
		else if(e==BARR||e==THE||e==ACCORD||e==ATTEND)*c=face(b);}
	if(tremble>0){c->x+=.05f*sinf(temps*71)*tremble;c->y+=.04f*sinf(temps*83)*tremble;}}
int combatCadrage(void){return phase==AGIT?100+qui*50+cible_*10+(t_<.45f):phase==CHOIX&&nv==3&&cibleDe(action_)==ALLIE?7+selC:0;}      // change de valeur quand il faut couper
// ------------------------------------------------ lumières des sorts
static void halo(float x,float y,float z,float s,u32 c,float o){float d[3];droiteCamera(d);float dd[3]={d[0]*s,0,d[2]*s},h[3]={0,s,0};u8 k[4]={c>>24,c>>16,c>>8,(u8)(borne(o,0,1)*255)};dynQuad(x,y,z,dd,h,T_HALO,k);}
static void yeux(const Perso*p,float recul,u32 c,float o){float t=p->corps->taille,sa=sinf(p->a),ca=cosf(p->a);for(int s=-1;s<2;s+=2){float l=.080f*s*t*1.2f,f=recul*t;halo(p->x+ca*l+sa*f,1.725f*t+p->p.bas,p->z-sa*l+ca*f,.075f*t,c,o);}}
void combatLueurs(void){
	for(int i=0;i<5;i++){Comb*c=&C[i];float y=1.0f*c->p->corps->taille;if(c->garde>0){halo(c->p->x,y,c->p->z,.95f+.03f*sinf(temps*3),0x50FFA000,.30f);halo(c->p->x,y,c->p->z,.62f,0x80FFC000,.16f);}if(c->nMale>0)halo(c->p->x,1.45f,c->p->z,.34f,0x30D07000,.35f+.1f*sinf(temps*5));if(c->empr>0)halo(c->p->x,1.75f,c->p->z,.26f,0xF0E05000,.6f);}
	if(phase==AGIT&&qui<2&&action_!=ATT&&action_!=ATTEND&&action_!=THE){ // l'œil prend la couleur du sort
		Comb*q=&C[qui],*b=&C[cible_];u32 col=qui?(action_==EMPR?0xF0E05000:0x50FFA000):0xC060FF00;float g=doux(t_/.4f)*(1-doux((t_-duree+.4f)/.3f));yeux(q->p,.26f,col,.95f*g);
		if(!fait){float s=.12f+.22f*doux(t_/.8f),m=action_==RESO?doux((t_-.72f)/.33f):0,x=q->p->x+sinf(q->p->a)*.5f,z=q->p->z+cosf(q->p->a)*.5f;halo(mix(x,b->p->x,m),1.18f,mix(z,b->p->z,m),s*(action_==RESO?FOIS[palier]:1),col,.9f);halo(mix(x,b->p->x,m),1.18f,mix(z,b->p->z,m),s*.4f,0xFFFFFF00,.9f);if(hasard(0,1)<.6f)particule(mix(x,b->p->x,m),1.18f,mix(z,b->p->z,m),hasard(-.4f,.4f),hasard(-.3f,.5f),hasard(-.4f,.4f),.5f,.04f,col|0xE0,T_HALO,true);}}
	if(phase==CHOIX&&nv==3){int o[3],n=cibles(o);if(selC<n){Perso*p=C[o[selC]].p;float y=1.95f*p->corps->taille+.36f+.05f*sinf(temps*4);halo(p->x,y,p->z,.17f,0xFFD67800,1);halo(p->x,y,p->z,.08f,0xFFF0C000,1);}}}
// ------------------------------------------------ écrans
static bool projette(float x,float y,float z,float*a,float*b){float fx=cam.cx-cam.x,fy=cam.cy-cam.y,fz=cam.cz-cam.z,l=sqrtf(fx*fx+fy*fy+fz*fz);fx/=l;fy/=l;fz/=l;float h=hypotf(fx,fz)+1e-4f,rx=-fz/h,rz=fx/h,ux=-rz*fy,uy=rz*fx-rx*fz,uz=rx*fy;x-=cam.x;y-=cam.y;z-=cam.z;float Z=x*fx+y*fy+z*fz,k=120/tanf(cam.angle*PI/360);if(Z<.5f)return false;*a=200+(x*rx+z*rz)/Z*k;*b=120-(x*ux+y*uy+z*uz)/Z*k;return *a>-30&&*a<430;}
static void jauge(float x,float y,float w,float h,float k,u32 c){rect(x,y,w,h,0xFF140A12);rect(x+1,y+1,(w-2)*borne(k,0,1),h-2,c);}
void combatHaut(void){
	if(!D.on&&phase!=GAGNE)for(int i=2;i<5;i++){Comb*c=&C[i];float x,y;if(c->hors||!projette(c->p->x,1.95f*c->p->corps->taille+.12f,c->p->z,&x,&y)||(phase==AGIT&&qui>1))continue;y=fmaxf(y,46);jauge(x-24,y,48,7,c->vu/c->pvm,0xFF3C78E8);if(c->nMale)txt(x+28,y-4,1,0xFF90E0A0,GAUCHE,0,"%d",c->nMale);}
	for(int i=0;i<8;i++)if(pop[i].t>0){float x,y;if(!projette(pop[i].x,pop[i].y,pop[i].z,&x,&y))continue;int o=255*fminf(1,pop[i].t*3);u32 c=(pop[i].c&0xFFFFFF)|(u32)o<<24;x=borne(x,40,360);y=borne(y-14,x<172?78:48,200);txt(x+1,y+1,2,(u32)o<<24|0x120810,CENTRE,0,"%s",pop[i].s);txt(x,y,2,c,CENTRE,0,"%s",pop[i].s);}
	if(D.on)return;
	for(int i=0;i<2;i++){Comb*c=&C[i];float y=5+i*36;bool t=qui==i&&phase!=GAGNE;cadre(5,y,132,33,COUL(28,13,26,220),t?OR_:TRAIT);txt(13,y+2,1,t?CLAIR:GRIS,GAUCHE,0,"%s",c->nom);txt(129,y+2,1,c->pv<c->pvm*.3f?0xFF7070FF:CLAIR,DROITE,0,"%d / %d",(int)ceilf(c->pv),(int)c->pvm);jauge(12,y+20,118,8,c->vu/c->pvm,c->pv<c->pvm*.3f?0xFF4040E0:0xFF70C878);}
	cadre(263,5,132,33,COUL(28,13,26,220),stabilite<50?0xFF4060F0:TRAIT);txt(271,7,1,GRIS,GAUCHE,0,"Stabilité");txt(387,7,1,stabilite<50?0xFF6080FF:CLAIR,DROITE,0,"%d",(int)(stabilite+.5f));jauge(270,25,118,8,stabVue/100,stabilite<50?0xFF4068F0:0xFFE0B070);rect(270+59,24,1,10,CLAIR);
	const char*d=NULL;if(phase==AGIT)d=action_==CENDRE?C[qui].nom:ACT[action_].nom;if(d){cadre(142,44,116,25,COUL(28,13,26,230),OR_);txt(200,46,2,CLAIR,CENTRE,0,"%s",d);}
	if(phase==CHOIX){int a=nv==0?(sel==0?ATT:sel==3?ATTEND:-1):nv==1?COMP[qui][selC%3]:nv==2?THE:action_;cadre(30,209,340,26,COUL(28,13,26,230),TRAIT);txt(200,212,2,COUL(236,220,206,255),CENTRE,0,"%s",a>=0?ACT[a].dit:sel==1?"Les compétences demandent du repos.":"Elior a pensé à prendre du thé.");}}
static void puce(float x,int i,bool act,bool loin){cadre(x,3,28,26,loin?0xFF201420:0xFF38243C,act?OR_:TRAIT);if(i<2)portrait(x+3,4,22,C[i].nom,formeA()*(i==0),0,false);else txt(x+14,8,1,loin?ETEINT:0xFF70A0FF,CENTRE,0,"%s",i==2?"G":i==3?"M":"D");if(loin)rect(x+2,5,24,22,0x90180D1C);}
void combatBas(void){
	if(D.on){conversation();return;}
	int k=0;for(int i=pos;i<nOrdre&&k<8;i++)if(!C[ordre[i]].hors)puce(60+32*k++,ordre[i],i==pos,false);int o2[5],n2;trie(o2,&n2,annonce&&stabilite<50);for(int i=0;i<n2&&k<8;i++)puce(60+32*k++,o2[i],false,true);txt(8,8,1,inverse?0xFF80A0FF:GRIS,GAUCHE,0,inverse?"Inversé":"Ordre");
	if(aide){rect(0,0,320,240,FOND);txt(160,4,2,OR_,CENTRE,0,"Le combat");rect(16,28,288,1,OR_);static const char*T[4][2]={{"Repos","Une compétence utilisée doit se reposer."},{"Retenue","Plus Angel frappe fort, plus le lieu s’abîme."},{"Stabilité","Sous 50, une règle change au tour suivant. Accord en rend 25, et frapper en Retenu en rend 5."},{"Ordre","En haut : qui agit, puis le tour suivant, grisé."}};
		static const int Y[4]={34,76,118,176};for(int i=0;i<4;i++){txt(16,Y[i],1,OR_,GAUCHE,0,"%s",T[i][0]);txt(16,Y[i]+16,1,CLAIR,GAUCHE,290,"%s",T[i][1]);}txt(160,220,1,GRIS,CENTRE,0,"A ou écran : revenir au combat");return;}
	if(phase==GAGNE){int x=var("xp")+10;txt(160,66,2,CLAIR,CENTRE,0,"Le calme revient.");txt(160,104,1,OR_,CENTRE,0,"Expérience + 10");jauge(70,126,180,10,x/80.f*doux((3.2f-t_)/1.6f),OR_);txt(160,142,1,GRIS,CENTRE,0,"Niveau 1 : %d / 80",x);txt(160,170,1,GRIS,CENTRE,0,"Combat fini en %d tours",manche);return;}
	if(phase!=CHOIX){txt(160,90,2,CLAIR,CENTRE,0,"%s",C[qui].nom);if(phase==AGIT)txt(160,116,1,GRIS,CENTRE,0,"%s",ACT[action_].nom);return;}
	txt(8,36,2,OR_,GAUCHE,0,"%s",nv==3?"Sur qui ?":C[qui].nom);
	if(!nv){cadre(226,32,88,24,0xFF2A1826,TRAIT);txt(270,36,1,GRIS,CENTRE,0,"X : aide");}
	if(nv){cadre(226,32,88,24,0xFF2A1826,TRAIT);txt(270,36,1,GRIS,CENTRE,0,"B : retour");}
	if(nv==0){static const char*N[4]={"Attaquer","Compétence","Objet","Attendre"};for(int i=0;i<4;i++){bool ok=manche==1?i==qui:i!=2||thes>0;float x=6+(i%2)*158,y=60+(i/2)*46;cadre(x,y,150,42,i==sel&&ok?ROUGE_:0xFF2A1826,i==sel?OR_:TRAIT);txt(x+75,y+10,2,ok?CLAIR:ETEINT,CENTRE,0,"%s",N[i]);}}
	else{int o[3],n=nv==1?3:nv==2?1:cibles(o);for(int i=0;i<n;i++){float y=60+i*40;bool s=i==selC,ok=true;const char*nm;char d[24]="";
			if(nv==1){int a=COMP[qui][i];ok=permis(a);nm=ACT[a].nom;int r=C[qui].repos[i];if(r)snprintf(d,24,"Repos : %d",r);else snprintf(d,24,ok?"Prêt":"Pas encore");}else if(nv==2){nm=ACT[THE].nom;snprintf(d,24,"× %d",thes);}else{nm=C[o[i]].nom;snprintf(d,24,"%d / %d",(int)ceilf(C[o[i]].pv),(int)C[o[i]].pvm);}
			cadre(6,y,308,36,s&&ok?ROUGE_:0xFF2A1826,s?OR_:TRAIT);txt(18,y+7,2,ok?CLAIR:ETEINT,GAUCHE,0,"%s",nm);txt(302,y+11,1,ok?0xFFA0D0F0:ETEINT,DROITE,0,"%s",d);}}
	if(qui==0&&manche>1){static const u32 F[3]={0xFF5C4030,0xFF4A2C60,0xFF2020A8};if(nv==0)txt(8,164,1,GRIS,GAUCHE,0,"Retenue : L et R");if(nv==0)txt(312,164,1,GRIS,DROITE,0,"Y : forme");for(int i=0;i<3;i++){float x=6+i*104;cadre(x,186,100,28,i==palier?F[i]:0xFF201420,i==palier?OR_:TRAIT);txt(x+50,189,2,i==palier?CLAIR:ETEINT,CENTRE,0,"%s",PAL[i]);}txt(160,219,1,palier==2?0xFF80A0FF:GRIS,CENTRE,0,"%s",PALD[palier]);}}
#ifdef AUTOTEST
void combatRobot(void){
	if(AUTOTEST==7){ // trois coups en Libéré sur trois clients : la Stabilité passe sous 50, l'ordre doit s'inverser
		static int t7;if(phase!=CHOIX||D.on||++t7%14)return;if(aide){In.a=true;return;}static bool vu;if(!vu&&manche==2){vu=true;In.x_=true;return;}if(manche>1&&qui==0&&palier<2&&stabilite>=50){In.r=true;return;}
		if(nv==3&&action_==ATT){int o[3],n=cibles(o);for(int i=0;i<n;i++)if(C[o[i]].pv>C[o[selC]].pv)selC=i;In.a=true;return;}int b=manche==1?(qui?1:0):qui||manche==5?3:0;if(nv==0){if((sel&1)!=(b&1)){In.droite=true;return;}if((sel&2)!=(b&2)){In.bas=true;return;}}In.a=true;return;} // TEST=4 : Libéré autant que possible ; sinon : Retenu, Écho, Accord, Emprise, thé
	static int t;if(phase!=CHOIX||D.on||mueEnCours()||++t%14)return;bool fort=AUTOTEST==4;
	if(qui==0&&manche>1){int v=fort?2:manche==2?0:1;if(palier!=v){if(palier<v)In.r=true;else In.l=true;return;}if(!fort&&manche==2&&formeA()==0&&nv==0){In.y=true;return;}}
	int a=ATT;if(manche==1)a=qui?BARR:ATT;else if(qui==0){if(fort)a=permis(RESO)?RESO:ATT;else a=manche==2?ECHO:manche==3?ACCORD:permis(RESO)?RESO:ATT;}else a=fort?(permis(MALE)?MALE:ATT):manche==2?EMPR:manche==3?THE:permis(BARR)?BARR:ATT;
	if(!permis(a))a=ATT;int s=slot(a);
	if(nv==0){int b=s>=0?1:a==THE?2:0;if((sel&1)!=(b&1)){In.droite=true;return;}if((sel&2)!=(b&2)){In.bas=true;return;}In.a=true;return;}
	if(nv==1&&selC!=s){In.bas=true;return;}In.a=true;}
#endif
