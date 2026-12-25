// Joue la scène tout seul et note ce qui se passe (make TEST=1 : tout regarder ; TEST=2 : « elle », pause, sans le microscope). Utilisé dans l'émulateur.
static void robot(void){
	static int im,et,att;im++;if(im%60==0&&etat!=FIN)J("im %d etat %d A %.2f %.2f E %.2f %.2f noir %.1f",im,etat,A.x,A.z,E_.x,E_.z,noir);
	if(etat==TITRE&&tEtat>4)In.a=true;
	if(etat==PRONOM&&tEtat>2.5f){static bool d;if(AUTOTEST==2&&!d){d=true;In.droite=true;}else In.a=true;}
	if(AUTOTEST==2){static int ps;if(etat==JEU&&!D.on&&!pause_&&!ps&&tEtat>3){ps=1;In.start=true;J("robot pause");return;}if(pause_){ps++;if(ps==60||ps==80)In.bas=true;if(ps==100||ps==160)In.a=true;if(ps==200){In.start=true;J("robot vitesse %.0f",vitesseTexte);}return;}}
	if(D.on&&noir<.2f&&mue<=0){static float t;t+=1/30.f;if(D.nc&&t>2){static bool reste;if(!reste){reste=true;In.bas=true;t=1.5f;J("robot choix 2");}else{J("robot choix %s",D.vers[D.sel]);In.a=true;t=0;}return;}if(D.nc?false:(D.a>=D.n&&t>1.6f)){In.a=true;t=0;}if(D.a<D.n)t=0;return;}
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
