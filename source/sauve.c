// Trois parties sur la carte SD. Une sauvegarde = toutes les variables de l'histoire, avec une somme de contrôle.
// On écrit à côté, puis on remplace : une panne pendant l'écriture ne perd jamais l'ancienne partie.
#include "jeu.h"
#include <sys/stat.h>
#include <unistd.h>
#define DOS "sdmc:/3ds/AngelEchoesOfOblivion"
typedef struct{char n[24];s32 v;}Ligne;typedef struct{char magie[4];u32 nb,somme;}Tete;
int partie;
static u32 somme(const void*p,u32 n){const u8*b=p;u32 h=2166136261u;while(n--)h=(h^*b++)*16777619u;return h;}
static void nom(char*o,int n,bool tmp){snprintf(o,80,DOS "/partie%d.%s",n+1,tmp?"tmp":"sav");}
static int lit(const char*p,Ligne*l){FILE*f=fopen(p,"rb");if(!f)return -1;Tete t;int n=-1;if(fread(&t,sizeof t,1,f)==1&&!memcmp(t.magie,"AEO1",4)&&t.nb<=128&&fread(l,sizeof(Ligne),t.nb,f)==t.nb&&somme(l,t.nb*sizeof(Ligne))==t.somme)n=t.nb;fclose(f);return n;}
static int litPartie(int n,Ligne*l){char p[80];nom(p,n,false);int k=lit(p,l);if(k<0){nom(p,n,true);k=lit(p,l);}return k;}
bool sauve(void){
	if(partie<0)return false;      // on rejoue une scène : la vraie partie reste intacte
	varMet("vol_mus",volMus+1);varMet("vol_bruit",volBruit+1);varMet("vitesse",vitesseTexte);
	static Ligne l[128];int n=varsNb();memset(l,0,sizeof l);for(int i=0;i<n;i++){strcpy(l[i].n,varNom(i));l[i].v=var(l[i].n);}
	Tete t={{'A','E','O','1'},n,somme(l,n*sizeof(Ligne))};char a[80],b[80];nom(a,partie,true);nom(b,partie,false);mkdir("sdmc:/3ds",0777);mkdir(DOS,0777);
	FILE*f=fopen(a,"wb");bool ok=f&&fwrite(&t,sizeof t,1,f)==1&&fwrite(l,sizeof(Ligne),n,f)==(size_t)n;if(f&&fclose(f))ok=false;
	static Ligne v[128];if(ok)ok=lit(a,v)==n;if(ok){remove(b);ok=!rename(a,b);}J("sauve partie %d : %d variables, %s",partie+1,n,ok?"ok":"ECHEC");return ok;}
bool charge(int n){static Ligne l[128];int k=litPartie(n,l);if(k<0)return false;varsVide();for(int i=0;i<k;i++){l[i].n[23]=0;varMet(l[i].n,l[i].v);}partie=n;if(var("vol_mus"))volMus=var("vol_mus")-1;if(var("vol_bruit"))volBruit=var("vol_bruit")-1;J("charge partie %d : %d variables, scene %d",n+1,k,var("scene"));return true;}
Resume resume_(int n){static Ligne l[128];Resume r={0};int k=litPartie(n,l);if(k<0)return r;r.pleine=true;for(int i=0;i<k;i++){if(!strcmp(l[i].n,"scene"))r.scene=l[i].v;if(!strcmp(l[i].n,"secondes"))r.minutes=l[i].v/60;if(!strcmp(l[i].n,"pronom"))r.pronom=l[i].v;}return r;}
