// Variables de l'histoire et lecture du fichier de textes.
#include "moteur.h"
static struct{char n[24];int v;}vars[128];static int nv;
int var(const char*n){for(int i=0;i<nv;i++)if(!strcmp(vars[i].n,n))return vars[i].v;return 0;}
void varMet(const char*n,int v){for(int i=0;i<nv;i++)if(!strcmp(vars[i].n,n)){vars[i].v=v;return;}if(nv<128){snprintf(vars[nv].n,24,"%s",n);vars[nv++].v=v;}else J("VARIABLES pleines");}
void varsVide(void){nv=0;}
int varsNb(void){return nv;}
const char*varNom(int i){return vars[i].n;}
Dialogue D;float vitesseTexte=42;Ancien anciens[4];int nAnciens;void(*actionTexte)(const char*);
static char*textes;static const char*lit;static void(*finD)(void);
void textesLit(const char*n){free(textes);textes=lire(n,NULL,false);}
// {il|elle} : premier mot si pronom=0, second si pronom=1
static int accorde(char*o,int max,const char*s,int n){int k=0;bool dans=false;int part=0,p=var("pronom");for(int i=0;i<n&&k<max-1;i++){char c=s[i];if(c=='{'){dans=true;part=0;}else if(dans&&c=='|')part++;else if(dans&&c=='}')dans=false;else if(!dans||part==p)o[k++]=c;}o[k]=0;return k;}
static bool ligne(void){
	D.nc=0;while(lit&&*lit){const char*e=strchr(lit,'\n'),*l=lit;int n=e?e-l:(int)strlen(l);
		if(n&&l[n-1]=='\r')n--;if(n&&*l=='[')break;
		if(*l!='?'&&D.nc)break;                                    // fin de la liste des réponses
		lit=e?e+1:l+strlen(l);if(!n||*l=='#')continue;
		if(!strncmp(l,"si ",3)){char v[24];int val;const char*d=memchr(l,':',n);if(!d||sscanf(l+3,"%23[^=]=%d",v,&val)!=2){J("TEXTE condition");continue;}if(var(v)!=val)continue;n-=d+1-l;l=d+1;while(n&&*l==' '){l++;n--;}if(!n)continue;}
		char b[340];
		if(*l=='@'){snprintf(b,340,"%.*s",n-1,l+1);if(actionTexte)actionTexte(b);continue;}
		if(*l=='+'){char v[24];int x;snprintf(b,340,"%.*s",n-1,l+1);if(sscanf(b,"%23[^=+]=%d",v,&x)==2)varMet(v,x);else if(sscanf(b,"%23[^=+]+%d",v,&x)==2)varMet(v,var(v)+x);continue;}
		const char*s=memchr(l,'|',n);if(!s){J("TEXTE ligne %.30s",l);continue;}
		if(*l=='?'){if(D.nc<4){snprintf(D.vers[D.nc],32,"%.*s",(int)(s-l-1),l+1);accorde(D.choix[D.nc],64,s+1,l+n-s-1);D.nc++;D.sel=0;}continue;}
		if(l+n-s<3)continue;
		snprintf(D.qui,24,"%.*s",(int)(s-l),l);D.hum=s[1]-'0';D.n=accorde(D.t,320,s+3,l+n-s-3);D.a=0;
		if(nAnciens==4){memmove(anciens,anciens+1,3*sizeof(Ancien));nAnciens=3;}strcpy(anciens[nAnciens].qui,D.qui);strcpy(anciens[nAnciens++].t,D.t);
		return true;}
	return D.nc>0;}
void dialogue(const char*s,void(*fin)(void)){char k[40];snprintf(k,40,"\n[%s]",s);const char*p=textes?strstr(textes,k):NULL;if(!p)J("SCENE absente %s",s);J("dialogue %s",s);
	lit=p?strchr(p+1,'\n'):NULL;if(lit)lit++;finD=fin;D.on=true;if(!ligne()){D.on=false;if(fin)fin();}}
void dialogueMaj(float dt){if(!D.on||D.nc)return;int a=D.a/3;D.a=fminf(D.n,D.a+dt*vitesseTexte);if((int)(D.a/3)!=a&&D.a<D.n)son(S_BIP,.10f);}
void dialogueSuite(void){
	if(D.nc){char s[32];strcpy(s,D.vers[D.sel]);son(S_VALIDE,.5f);D.nc=0;dialogue(s,finD);return;}
	if(D.a<D.n){D.a=D.n;return;}
	son(S_PAGE,.35f);if(!ligne()){D.on=false;if(finD)finD();}}
