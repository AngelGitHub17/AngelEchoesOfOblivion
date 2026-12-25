// Personnages articulés : corps en morceaux, poses mélangées, marche calculée.
#include "moteur.h"
Corps corpsAngel[2],corpsElior;
Corps corps(const Paquet*pq,const char*p,float taille,float ep){Corps c;char b[20];c.pq=pq;c.nu=-1;c.ep=ep;
#define X(f,n) snprintf(b,20,"%s" n,p);c.f=modele(pq,b)
	X(torse,"torse");X(tete,"tete");X(ferme,"tete_f");X(bras,"bras");X(avant,"avant");X(cuisse,"cuisse");X(tibia,"tibia");X(pan,"pan");
#undef X
	c.taille=taille;return c;}
void persoInit(void){corpsAngel[FEMININE]=corps(&objets,"f_",.84f,.205f);corpsAngel[MASCULINE]=corps(&objets,"m_",1.f,.25f);corpsElior=corps(&objets,"e_",.965f,.25f);}     // 1,64 m, 1,95 m, 1,88 m
void poseMele(Pose*a,const Pose*b,float k){float*x=(float*)a;const float*y=(const float*)b;for(u32 i=0;i<sizeof(Pose)/4;i++)x[i]+=(y[i]-x[i])*k;}
void poseRepos(Pose*p,float t){*p=(Pose){0};float s=sinf(t*1.7f);p->tx=.02f+.012f*s;p->hx=-.03f-.012f*s;p->ar[0]=p->ar[1]=.13f+.01f*s;p->ap[0]=p->ap[1]=-.02f;p->ae[0]=p->ae[1]=.22f;p->lp[0]=.04f;p->lp[1]=-.04f;p->lk[0]=p->lk[1]=.04f;}
void poseMarche(Pose*p,float ph,float v){float s=sinf(ph),c=cosf(ph);*p=(Pose){0};p->bas=-.015f-.03f*v*fabsf(c);p->tx=.04f+.10f*v;p->ty=.09f*v*s;p->hx=-.06f*v;
	p->lp[0]=s*(.25f+.4f*v);p->lp[1]=-s*(.25f+.4f*v);p->lk[0]=.1f+(.25f+.6f*v)*fmaxf(0,c);p->lk[1]=.1f+(.25f+.6f*v)*fmaxf(0,-c);p->ap[0]=-s*(.2f+.35f*v);p->ap[1]=s*(.2f+.35f*v);p->ae[0]=p->ae[1]=.3f+.3f*v;p->ar[0]=p->ar[1]=.12f;}
void persoMaj(Perso*p,float dt,const Pose*q){
	Pose r;float a0=p->ph;if(!q){if(p->vit>.15f){p->ph+=dt*(3.6f+p->vit*2.2f)/p->corps->taille;poseMarche(&r,p->ph,borne(p->vit/3,0,1));if((int)(a0/PI+.5f)!=(int)(p->ph/PI+.5f)&&!p->muet)son(S_PAS,.25f);}else{p->ph=0;poseRepos(&r,temps+p->corps->taille*9);}q=&r;}
	poseMele(&p->p,q,1-expf(-dt*9));p->cligne-=dt;if(p->cligne<-.13f)p->cligne=hasard(1.8f,5);p->voile=mix(p->voile,p->vit*.05f,1-expf(-dt*5));}
void persoDessine(Perso*q,float e){
	const Corps*c=q->corps;const Pose*p=&q->p;const Paquet*pq=c->pq;tampon(pq);C3D_Mtx b=place(q->x,q->y,q->z,q->a,c->taille*e),h=fils(&b,0,.92f+p->bas,0,0,0,0),t=fils(&h,0,0,0,p->tx,p->ty,p->tz),m;
	dessine(pq,c->torse,&t);m=fils(&t,0,.58f,0,p->hx,p->hy,0);dessine(pq,q->dort||q->cligne<0?c->ferme:c->tete,&m);
	float lm=fmaxf(p->lp[0],p->lp[1]),ln=fminf(p->lp[0],p->lp[1]);m=fils(&h,0,0,0,-(lm+ln)*.25f+q->voile,0,0);Mtx_Scale(&m,1,1,1+.4f*fmaxf(fminf(lm,.8f),-ln));dessine(pq,c->pan,&m);
	for(int i=0;i<2;i++){float s=i?-1:1;
		m=fils(&h,s*.095f,0,0,-p->lp[i],0,0);dessine(pq,c->cuisse,&m);m=fils(&m,0,-.44f,0,p->lk[i],0,0);dessine(pq,c->tibia,&m);
		m=fils(&t,s*c->ep,.49f,0,-p->ap[i],0,s*p->ar[i]);dessine(pq,c->bras,&m);m=fils(&m,0,-.28f,0,-p->ae[i],0,0);dessine(pq,!i&&q->nu&&c->nu>=0?c->nu:c->avant,&m);if(i)q->main=fils(&m,0,-.32f,.04f,0,0,0);}}
bool persoVers(Perso*p,float x,float z,float v,float dt){float dx=x-p->x,dz=z-p->z,d=hypotf(dx,dz);if(d<v*dt+.03f){p->x=x;p->z=z;p->vit=0;return true;}p->x+=dx/d*v*dt;p->z+=dz/d*v*dt;p->a+=ecart(p->a,atan2f(dx,dz))*(1-expf(-dt*10));p->vit=v;return false;}
