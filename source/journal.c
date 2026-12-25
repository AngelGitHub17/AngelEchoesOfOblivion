// Le journal : textes/journal.txt, une note par ligne, visible quand sa variable vaut 1.
#include "jeu.h"
static char*texte;static int page;
typedef struct{char t[64],x[256];}Note;
static int notes(Note*n,int de,int max){if(!texte)texte=lire("textes/journal.txt",NULL,false);int k=0;for(const char*l=texte;l&&*l;){const char*e=strchr(l,'\n');int L=e?e-l:(int)strlen(l);const char*a=memchr(l,'|',L),*b=a?memchr(a+1,'|',l+L-a-1):NULL;
		if(*l!='#'&&b){char v[24];snprintf(v,24,"%.*s",(int)(a-l),l);if(var(v)){if(n&&k>=de&&k<de+max){snprintf(n[k-de].t,64,"%.*s",(int)(b-a-1),a+1);snprintf(n[k-de].x,256,"%.*s",(int)(l+L-b-1),b+1);}k++;}}l=e?e+1:NULL;}return k;}
int journalNb(void){return notes(NULL,0,0);}
void journalMaj(void){int p=(journalNb()+2)/3;if(In.droite||In.r||dans(214,210,94,28)){page++;son(S_PAGE,.4f);}if(In.gauche||In.l||dans(12,210,94,28)){page--;son(S_PAGE,.4f);}page=p?(page%p+p)%p:0;if(In.b||In.x_||In.a||dans(110,210,100,28)){journal_=false;son(S_PAGE,.4f);}}
void journalBas(void){static Note n[3];int nb=notes(n,page*3,3),p=(nb+2)/3;txt(160,4,2,OR_,CENTRE,0,"Journal");rect(16,28,288,1,OR_);if(!nb)txt(160,90,1,GRIS,CENTRE,0,"Rien à noter pour l’instant.");
	for(int i=0;i<3&&page*3+i<nb;i++){float y=34+i*58;txt(16,y,1,OR_,GAUCHE,0,"%s",n[i].t);txt(16,y+16,1,CLAIR,GAUCHE,290,"%s",n[i].x);}
	if(p>1){bouton(12,210,94,28,false,NULL,"<");bouton(214,210,94,28,false,NULL,">");txt(300,8,1,GRIS,DROITE,0,"%d / %d",page+1,p);}bouton(110,210,100,28,true,NULL,"Fermer");}
