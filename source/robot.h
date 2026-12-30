// Joue la scène tout seul et note ce qui se passe (make TEST=3 : seulement la rue ; TEST=1 : tout regarder ; TEST=2 : « elle », pause, sans le microscope, puis sauvegarde, retour au titre et reprise au cabinet). Utilisé dans l'émulateur.
static void robot(void){
	static int im,et,att;im++;if(im%120==0&&etat!=FIN)J("im %d etat %d A %.2f %.2f E %.2f %.2f noir %.1f",im,etat,A.x,A.z,E_.x,E_.z,noir);
	static int fini;if(im==1)for(int i=1;i<4;i++){char p[80];snprintf(p,80,"sdmc:/3ds/AngelEchoesOfOblivion/partie%d.sav",i);remove(p);}
	if(AUTOTEST==3&&etat==TITRE&&tEtat>2&&!*lieuV&&!fini){static bool f;if(!f){f=true;varsVide();varMet("scene",3);varMet("vitesse",80);vitesseTexte=80;noir=1;J("robot : droit dans la rue");rueEntre();}return;}
	if(AUTOTEST==4&&etat==TITRE&&tEtat>2&&!*lieuV&&!fini){static bool f;if(!f){f=true;varsVide();varMet("scene",4);varMet("rue",3);varMet("vitesse",80);vitesseTexte=80;noir=1;J("robot : droit au mur");rueReprend();}return;}
	if((AUTOTEST==5||AUTOTEST==7)&&etat==TITRE&&tEtat>2&&!*lieuV&&!fini){static bool f;if(!f){f=true;varsVide();varMet("scene",4);varMet("rue",4);varMet("boul",2);varMet("note_boul",1);varMet("vitesse",80);vitesseTexte=80;noir=1;J("robot : reprise au combat");boulEntre();}return;}
	if(AUTOTEST==8){static int n,t;if(!*lieuV&&++t%600==90&&n<7){n++;rejouer(n>6?6:n);}}      // les six scènes à la suite, puis le soir jusqu'à la fin
	if(AUTOTEST==6&&etat==TITRE&&tEtat>2&&!*lieuV&&!fini){static bool f;if(!f){f=true;varsVide();varMet("scene",5);varMet("forme",1);varMet("vitesse",80);vitesseTexte=80;noir=1;J("robot : droit au couloir");couloirEntre();}return;}
	if((AUTOTEST==9||AUTOTEST==10)&&etat==TITRE&&tEtat>2&&!*lieuV&&!fini){static bool f;if(!f){f=true;varsVide();varMet("scene",7);varMet("choix_helene",AUTOTEST-8);varMet("vitesse",80);vitesseTexte=80;noir=1;J("robot : chapitre 1, choix %d",AUTOTEST-8);chapEntre();}return;}
	if(AUTOTEST>10&&etat==TITRE&&tEtat>2&&!*lieuV&&!fini){static bool f;if(!f){f=true;varsVide();varMet("scene",8);varMet("vitesse",80);varMet("choix_helene",AUTOTEST-10);varMet("px",AUTOTEST==11?1000:2600);varMet("pz",AUTOTEST==11?230:850);varMet("seuil",1);varMet("matin2",1);varMet("rue",6);sauve();varsVide();J("robot : reprise du chapitre 1");continuer(0);}return;}
	if(etat==SEUIL&&!D.on){chapRobot();return;}
	if(etat==CHAPITRE)return;
	if(etat==SOIR&&!D.on){soirRobot();return;}
	if(etat==BOUL&&!D.on){boulRobot();return;}
	if(etat==TITRE&&tEtat>3){if(fini<2)In.a=true;return;}
	if(etat==PARTIES){static int t;if(++t%40==0)In.a=true;return;}
	if(etat==PRONOM&&tEtat>2.5f){static bool d;if(AUTOTEST==2&&!d){d=true;In.droite=true;}else In.a=true;}
	if(AUTOTEST==8&&etat==FIN&&tEtat>4){J("robot fin apres relecture, partie %d, existe %d",partie,resume_(0).pleine);return;}
	if(etat==FIN&&tEtat>4){static int k,visite;if(++k%25)return;      // 1re visite : retour au titre ; 2e, après reprise : rejouer la scène 6 ; 3e : fin
		if(visite==0){if(var("scene")==7){In.a=true;J("robot : chapitre 1 depuis la fin");}else if(selR!=1)In.bas=true;else{In.a=true;visite=1;fini=1;J("robot fin, scene %d, retour au titre",var("scene"));}}
		else if(visite==1){if(!liste){J("robot reprise d'une partie finie : ok");In.a=true;}else if(selR!=7){if(selR<6)In.bas=true;else In.droite=true;}else{In.a=true;visite=2;}}
		else if(visite==2){visite=3;fini=3;Resume r=resume_(0);J("robot scene rejouee, partie %d ; la vraie partie : scene %d, %d min",partie,r.scene,r.minutes);}return;}
	if(etat==CAB&&!D.on&&noir<.2f){
		static int t,q;t++;
		if(var("cab")==2){if(t%50==0){static int k;k++;if(k<4)In.r=true;else if(k<6)In.z=0,In.x=0;else In.a=true;J("robot photo %d",k);}return;}
		if(journal_){static int j;j++;if(j==90)In.droite=true;if(j==180){j=0;In.b=true;J("robot journal lu");}return;}
		if(pause_){static int k;if(t%40==0){k++;if(k==1)In.bas=true;if(k==2)In.a=true;if(k==3||k==4)In.bas=true;if(k==6)In.a=true;J("robot pause %d",k);}return;}
		if(!cabLibre()||t%30)return;
		if(AUTOTEST==2&&q==4&&t<100000){t=100000;In.start=true;J("robot pause au cabinet (etape %d)",var("cab"));J("robot %d variables",varsNb());return;}
		J("robot question %d (qui %d quoi %d)",q,qui_(),quoi_());
		static int but=-1,bq;if(but<0){static const s8 S[][2]={{1,2},{0,0},{0,1},{0,2},{1,0},{1,1},{0,2},{9,9},{1,2}};if(q>=(int)(sizeof S/2))return;but=S[q][0];bq=S[q][1];q++;}
		if(but==9){In.x_=true;but=-1;return;}
		if(qui_()!=but){In.droite=true;return;}if(quoi_()!=bq){In.bas=true;return;}In.a=true;but=-1;return;}
	if(etat==RUE&&!D.on&&noir<.2f&&!mueEnCours()){
		static int k,t,bl,rep;t++;int e=var("rue");
		if(pause_){if(t%30==0){static int q;q++;if(q==1||q==3||q==4)In.bas=true;if(q==2||q==6)In.a=true;J("robot pause rue %d",q);}return;}
		if(e==2){static int c;if(c>10){In.lt=true;return;}if(t%25)return;c++;if(c==1)In.droite=true;else if(c==2||c==3)In.a=true;else if(c==4)In.gauche=true;else if(c==5){In.bas=true;}else if(c<9)In.a=true;return;}
		if(e==6){if(!var("matin2"))return;static int j;static const struct{float x,z;const char*id;}L[]={{19.9f,2.4f,"fille"},{21.6f,2.4f,NULL},{23.9f,.95f,"mur"},{22.5f,3.f,NULL},{22.5f,8.5f,NULL},{22.5f,11.6f,NULL},{21.7f,12.6f,"dame"},{20.3f,10.8f,NULL},{16.f,8.4f,NULL},{12.3f,7.5f,"fleuriste"},{3.4f,7.7f,"partir"}};
			if(j>10)return;float dx=L[j].x-A.x,dz=L[j].z-A.z,d=hypotf(dx,dz);if(d>.16f&&++bl<900){rueVers(dx,dz);if(d<.6f){In.x*=.5f;In.z*=.5f;}return;}if(bl>=900)J("ROBOT bloque lendemain %d en %.2f %.2f",j,A.x,A.z);bl=0;
			if(L[j].id){for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,L[j].id)&&hypotf(lieu.obj[i].x-A.x,lieu.obj[i].z-A.z)<2)A.a=atan2f(lieu.obj[i].rx-A.x,lieu.obj[i].rz-A.z);int o=lieuObjet(A.x,A.z,A.a);if(o<0||strcmp(lieu.obj[o].id,L[j].id))J("ROBOT lendemain : %s hors de portee",L[j].id);else In.a=true;}J("robot lendemain %d",j);j++;return;}
		if(e!=1&&e!=3)return;
		static const struct{float x,z;const char*id;}R[]={{9,7.6f,NULL},{12.3f,7.5f,"fleuriste"},{16.5f,8.2f,NULL},{24,8.2f,NULL},{24,.95f,"mur"},{24,8.4f,NULL},{32.4f,7.3f,"marchande"},{0,0,"facteur"},{26,8.6f,NULL},{21.7f,12.6f,"dame"},{20.3f,10.8f,NULL},{21.5f,2.5f,"fille"},{22.6f,2.6f,NULL},{23.9f,.9f,"mur"}};
		if(e==3&&k<12)k=12;if(k>=14)return;float x=R[k].x,z=R[k].z;bool fa=R[k].id&&!strcmp(R[k].id,"facteur");if(fa){rueFacteur(&x,&z);z+=.5f;}
		if(AUTOTEST==2&&k==9&&!rep){rep=1;In.start=true;J("robot pause dans la rue");return;}
		if(AUTOTEST==2&&k==3&&formeA()==0){In.y=true;J("robot mue dans la rue");return;}
		float dx=x-A.x,dz=z-A.z,d=hypotf(dx,dz);if(d>(fa?1.2f:.16f)&&++bl<900){rueVers(dx,dz);In.bt=d>3;if(d<.6f){In.x*=.5f;In.z*=.5f;}return;}
		if(bl>=900)J("ROBOT bloque rue %d en %.2f %.2f",k,A.x,A.z);bl=0;
		if(R[k].id){for(int i=0;i<lieu.no;i++)if(!strcmp(lieu.obj[i].id,R[k].id)&&hypotf(lieu.obj[i].x-A.x,lieu.obj[i].z-A.z)<2)A.a=atan2f(lieu.obj[i].rx-A.x,lieu.obj[i].rz-A.z);int o=lieuObjet(A.x,A.z,A.a);if(o<0||strcmp(lieu.obj[o].id,R[k].id))J("ROBOT rue : %s hors de portee",R[k].id);else In.a=true;}
		J("robot rue %d (%s)",k,R[k].id?R[k].id:"-");k++;return;}
	if(AUTOTEST==2){static int ps;if(etat==JEU&&!D.on&&!pause_&&!ps&&tEtat>3){ps=1;In.start=true;J("robot pause");return;}if(pause_&&etat==JEU){ps++;if(ps==40||ps==60||ps==90||ps==110||ps==130)In.bas=true;if(ps==80||ps==100)In.a=true;if(ps==120||ps==140)In.gauche=true;if(ps==400){J("robot musique %d bruitages %d",volMus,volBruit);In.b=true;}if(ps==440){In.start=true;J("robot vitesse %.0f",vitesseTexte);}return;}}
	if(D.on&&noir<.2f&&mue<=0){static float t;t+=1/30.f;if(D.nc&&t>2){static bool reste;if(!reste){reste=true;In.bas=true;t=1.5f;J("robot choix 2");}else if(!strcmp(D.vers[0],"aube_froid")){static int c;D.sel=c++%3;J("robot dit %s",D.vers[D.sel]);In.a=true;t=0;}else{J("robot choix %s",D.vers[D.sel]);In.a=true;t=0;}return;}if(D.nc?false:(D.a>=D.n&&t>1.6f)){In.a=true;t=0;}if(D.a<D.n)t=0;return;}
	if(etat!=JEU||noir>.2f||mue>0||tBras>0)return;
	if(att>0){att--;return;}
	// chemin : porte (sans dossier), manuscrit, microscope, étagère x2, mue, étagère, porte
	static const struct{float x,z;int act;}C[]={{3.6f,2.3f,0},{3.55f,5.2f,0},{1.6f,5.0f,0},{1.05f,4.75f,1},{3.55f,5.2f,0},{3.6f,2.2f,0},{4.6f,1.1f,0},{6.2f,1.4f,0},{6.25f,1.02f,1},{7.7f,1.4f,0},{7.9f,.8f,1},{6.2f,1.5f,0},{4.65f,.98f,1},{4.65f,.80f,1},{4.65f,.82f,2},{4.65f,.80f,1},{6.2f,1.6f,0},{7.2f,3.0f,0},{7.7f,1.5f,0},{7.9f,.8f,1},{7.6f,1.6f,0},{7.9f,.8f,1}};
	if(AUTOTEST==2&&et==7)et=9;
	if(et>=(int)(sizeof C/sizeof*C))return;float dx=C[et].x-A.x,dz=C[et].z-A.z,d=hypotf(dx,dz);static int bloc;
	if(d>.09f&&++bloc<150){In.x=dx/d*fminf(1,d*4);In.z=dz/d*fminf(1,d*4);return;}
	if(bloc>=150)J("ROBOT bloque etape %d en %.2f %.2f",et,A.x,A.z);bloc=0;
	if(C[et].act==1){int o=lieuObjet(A.x,A.z,A.a);if(o<0){Objet*b=lieu.obj;float bd=9;for(int i=0;i<lieu.no;i++){float q=hypotf(lieu.obj[i].x-A.x,lieu.obj[i].z-A.z);if(q<bd){bd=q;b=&lieu.obj[i];}}A.a=atan2f(b->rx-A.x,b->rz-A.z);o=lieuObjet(A.x,A.z,A.a);if(o<0)J("ROBOT rien a examiner etape %d",et);}In.a=true;}
	if(C[et].act==2)In.y=true;
	J("robot etape %d faite",et);et++;att=20;}
