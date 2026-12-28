// Écrans 2D : textes, cadres, portraits, bulle de dialogue.
#include "moteur.h"
int tenueAngel;static C2D_SpriteSheet shLogo,shPort,shCab,shRue,shNox;static C2D_Font police,grande;static C2D_TextBuf tb;
void interfaceInit(void){shLogo=C2D_SpriteSheetLoad(chemin("logo.t3x"));shPort=C2D_SpriteSheetLoad(chemin("portraits.t3x"));police=C2D_FontLoad(chemin("pixel.bcfnt"));grande=C2D_FontLoad(chemin("dialogue.bcfnt"));tb=C2D_TextBufNew(4096);if(!shLogo||!shPort||!police||!grande)J("INTERFACE incomplete");}
void portraitsCabinet(void){if(!shCab)shCab=C2D_SpriteSheetLoad(chemin("portraits_cabinet.t3x"));if(!shCab)J("PORTRAITS absents");}
void portraitsRue(void){portraitsCabinet();if(!shRue)shRue=C2D_SpriteSheetLoad(chemin("portraits_rue.t3x"));if(!shRue)J("PORTRAITS rue absents");}
void portraitsNox(void){if(!shNox)shNox=C2D_SpriteSheetLoad(chemin("portraits_nox.t3x"));if(!shNox)J("PORTRAIT de Nox absent");}
void interfaceImage(void){C2D_TextBufClear(tb);}
// Chaque police est dessinée à sa taille exacte : une lettre floue se lit mal sur une 3DS.
// Taille 1 : interface. Taille 2 : dialogues, boutons.
static float exacte(C2D_Font f){FINF_s*i=C2D_FontGetInfo(f);return i->tglp->cellHeight/30.f;}
void txt(float x,float y,float e,u32 c,int al,float lw,const char*f,...){char b[480];va_list a;va_start(a,f);vsnprintf(b,480,f,a);va_end(a);C2D_Text t;C2D_Font po=e<1.2f?police:grande;C2D_TextFontParse(&t,po,tb,b);C2D_TextOptimize(&t);e=exacte(po);
	if(al!=GAUCHE){float w,h;C2D_TextGetDimensions(&t,e,e,&w,&h);x-=al==CENTRE?w/2:w;}x=floorf(x+.5f);y=floorf(y+.5f);
	if(lw>0)C2D_DrawText(&t,C2D_WithColor|C2D_WordWrap,x,y,.5f,e,e,c,lw);else C2D_DrawText(&t,C2D_WithColor,x,y,.5f,e,e,c);}
void rect(float x,float y,float w,float h,u32 c){C2D_DrawRectSolid(x,y,.5f,w,h,c);}
void cadre(float x,float y,float w,float h,u32 f,u32 b){rect(x+2,y,w-4,h,b);rect(x,y+2,w,h-4,b);rect(x+2,y+2,w-4,h-4,f);}
// rangée du visage ; +16 : deux humeurs seulement, +32 : moitié droite de la planche
static int visage(const char*q,int forme,C2D_SpriteSheet*f){if(!strcmp(q,"Nox")){*f=shNox;return 0;}if(shRue){*f=shRue;if(!strcmp(q,"Le fleuriste"))return 1+16;if(!strcmp(q,"Le facteur"))return 1+48;if(!strcmp(q,"La petite fille"))return 2+16;if(!strcmp(q,"La vieille dame"))return 2+48;if(!strcmp(q,"Angel")&&tenueAngel&&forme)return 0;}*f=shPort;if(!strcmp(q,"Elior"))return 2;if(!strcmp(q,"Angel")){if(!tenueAngel||forme)return forme;*f=shCab;return 0;}*f=shCab;return !strcmp(q,"Hélène")?1:!strcmp(q,"Paul")?2:-1;}
void portrait(float x,float y,float t,const char*qui,int forme,int hum,bool parle){
	C2D_SpriteSheet f;int r=visage(qui,forme,&f);if(r<0||!f)return;C2D_Image i=C2D_SpriteSheetGetImage(f,0);Tex3DS_SubTexture s=*i.subtex;float w=(s.right-s.left)/8,h=(s.bottom-s.top)/4;int c=(int)borne(hum,0,r&16?1:3)*2+parle+(r&32?4:0);r&=15;
	s.left+=w*c;s.right=s.left+w;s.top+=h*r;s.bottom=s.top+h;s.width=s.height=128;C2D_Image k={i.tex,&s};C2D_DrawImageAt(k,x,y,.5f,NULL,t/128,t/128);}
void logo(float x,float y,float e,float o){C2D_ImageTint t;C2D_AlphaImageTint(&t,o);C2D_DrawImageAt(C2D_SpriteSheetGetImage(shLogo,0),x,y,.5f,&t,e,e);}
// la bulle ne montre que les lettres déjà dites, sans que les mots changent de ligne en cours de route
void bulle(int forme){
	if(!D.on)return;C2D_SpriteSheet fv;bool nom=*D.qui,perso=nom&&visage(D.qui,forme,&fv)>=0;const u32 OR=COUL(226,178,96,255),F=COUL(28,13,26,236);float x0=perso?104:22;
	cadre(6,170,388,66,F,OR);
	if(perso){cadre(8,136,90,90,COUL(28,13,26,255),OR);bool p=D.a<D.n&&((int)(temps*9)&1);portrait(11,139,84,D.qui,forme,D.hum,p);
	}
	if(nom){float l=22+strlen(D.qui)*7,x=perso?100:14;cadre(x,152,l,21,COUL(120,24,44,255),OR);txt(x+l/2,154,1,COUL(255,240,226,255),CENTRE,0,"%s",D.qui);}
	char b[340];int n=D.a;while(n<D.n&&((u8)D.t[n]&0xC0)==0x80)n++;
	// les mots pas encore dits passent à la ligne au bon endroit : on dessine le mot en cours seulement s'il tient en entier
	static char mis[340];static int fait=-1;static char src[320];
	if(fait!=D.n||strcmp(src,D.t)){strcpy(src,D.t);strcpy(mis,D.t);fait=D.n;float large=perso?282:356;int deb=0,esp=-1;
		for(int i=0;;i++){char c=mis[i];if((c==' '&&!strchr("?!:;",mis[i+1])&&strncmp(mis+i+1,"»",2)&&!(i>1&&!strncmp(mis+i-2,"«",2)))||!c){mis[i]=0;C2D_Text t;float w,h;C2D_TextFontParse(&t,grande,tb,mis+deb);C2D_TextGetDimensions(&t,exacte(grande),exacte(grande),&w,&h);mis[i]=c;if(w>large&&esp>=0){mis[esp]='\n';deb=esp+1;}esp=i;if(!c)break;}}}
	memcpy(b,mis,n);b[n]=0;txt(x0,174,2,nom?COUL(255,246,236,255):COUL(226,206,190,255),GAUCHE,0,"%s",b);
	if(D.a>=D.n&&!D.nc&&fmodf(temps,.8f)<.5f)C2D_DrawTriangle(378,224,OR,388,224,OR,383,230,OR,.5f);}
