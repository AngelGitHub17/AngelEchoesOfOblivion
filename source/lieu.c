// Un lieu = un fichier de modèles (.bin) et une description (.txt) : murs, objets, plans de caméra, points.
#include "moteur.h"
Lieu lieu;
bool lieuLit(const char*nom){
	paquetLibere(&lieu.decor);memset(&lieu,0,sizeof lieu);lieu.porte=7.35f;char n[64];snprintf(n,64,"lieux/%s.bin",nom);if(!paquetLit(&lieu.decor,n))return false;
	snprintf(n,64,"lieux/%s.txt",nom);char*t=lire(n,NULL,false);if(!t)return false;
	for(char*l=strtok(t,"\n");l;l=strtok(NULL,"\n")){
		float*m=lieu.mur[lieu.nm];Objet*o=&lieu.obj[lieu.no];Plan*p=&lieu.plan[lieu.np];
		if(*l=='#')continue;
		if(!strncmp(l,"nom ",4))snprintf(lieu.nom,48,"%s",l+4);
		else if(sscanf(l,"taille %f %f",&lieu.lx,&lieu.lz)==2);
		else if(sscanf(l,"porte %f",&lieu.porte)==1);
		else if(lieu.nm<96&&sscanf(l,"mur %f %f %f %f",m,m+1,m+2,m+3)==4)lieu.nm++;
		else if(lieu.no<12&&sscanf(l,"objet %15s %f %f %f %f %f %39[^\n]",o->id,&o->x,&o->z,&o->r,&o->rx,&o->rz,o->nom)==7)lieu.no++;
		else if(lieu.np<10&&sscanf(l,"plan %15s %f %f %f %f %f %f %f %f %f",p->id,&p->x0,&p->x1,&p->c.x,&p->c.y,&p->c.z,&p->c.cx,&p->c.cy,&p->c.cz,&p->c.angle)==10)lieu.np++;
		else if(lieu.npt<12&&sscanf(l,"point %15s %f %f %f",lieu.pt[lieu.npt].id,&lieu.pt[lieu.npt].x,&lieu.pt[lieu.npt].z,&lieu.pt[lieu.npt].a)==4)lieu.npt++;
		else J("LIEU ligne inconnue %s",l);}
	free(t);J("lieu %s : %d murs, %d objets, %d plans",nom,lieu.nm,lieu.no,lieu.np);return true;}
bool lieuLibre(float x,float z,float r){
	if(x<r+.08f||z<r+.05f||x>lieu.lx-r-.08f||z>lieu.lz-r)return false;
	for(int i=0;i<lieu.nm;i++){const float*m=lieu.mur[i];float dx=x-borne(x,m[0],m[2]),dz=z-borne(z,m[1],m[3]);if(dx*dx+dz*dz<r*r)return false;}return true;}
void lieuGlisse(float*x,float*z,float dx,float dz,float r){if(lieuLibre(*x+dx,*z+dz,r)){*x+=dx;*z+=dz;return;}if(lieuLibre(*x+dx,*z,r))*x+=dx;else if(lieuLibre(*x,*z+dz,r))*z+=dz;
	else{float l=hypotf(dx,dz);for(int s=-1;s<2;s+=2){float a=atan2f(dx,dz)+s*.9f;if(lieuLibre(*x+sinf(a)*l*.6f,*z+cosf(a)*l*.6f,r)){*x+=sinf(a)*l*.6f;*z+=cosf(a)*l*.6f;return;}}}}
void lieuPoint(const char*id,float*x,float*z,float*a){for(int i=0;i<lieu.npt;i++)if(!strcmp(lieu.pt[i].id,id)){*x=lieu.pt[i].x;*z=lieu.pt[i].z;*a=lieu.pt[i].a;return;}J("POINT %s",id);}
int lieuObjet(float x,float z,float a){int b=-1;float bd=9;for(int i=0;i<lieu.no;i++){Objet*o=&lieu.obj[i];float d=hypotf(x-o->x,z-o->z);if(d>o->r)continue;float dir=fabsf(ecart(a,atan2f(o->rx-x,o->rz-z)));if(dir<1.5f&&d+dir*.3f<bd){bd=d+dir*.3f;b=i;}}return b;}
