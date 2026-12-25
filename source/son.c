// Bruitages en mémoire ; musique lue petit à petit dans la romfs (moins de 200 Ko de mémoire, quelle que soit sa durée).
#include "moteur.h"
static const char*NOM[S_NB]={"s_bip","s_valide","s_page","s_pas","s_forme","s_tasse","s_porte"};
static bool ok;static s16*sd[S_NB];static u32 sn[S_NB];static ndspWaveBuf wb[12];
#define TB 32768                       // un tampon : 0,37 s
#define NB 5
static FILE*fm;static u8*bm;static ndspWaveBuf wm[NB];static char joue[24],voulu[24];static float vol;
static void volume(int c,float v){float m[12]={0};m[0]=m[1]=v;ndspChnSetMix(c,m);}
void sonInit(void){if(R_FAILED(ndspInit())){J("SON indisponible");return;}ok=true;ndspSetOutputMode(NDSP_OUTPUT_STEREO);bm=linearAlloc(TB*NB);
	for(int i=0;i<S_NB;i++){char n[32];snprintf(n,32,"%s.raw",NOM[i]);sd[i]=lire(n,&sn[i],true);if(sd[i])DSP_FlushDataCache(sd[i],sn[i]);}}
void sonFin(void){if(!ok)return;ndspChnReset(0);if(fm)fclose(fm);ndspExit();}
void son(int s,float v){static int c;if(!ok||!sd[s])return;int k=1+c;c=(c+1)%10;ndspChnWaveBufClear(k);ndspChnReset(k);ndspChnSetInterp(k,NDSP_INTERP_LINEAR);ndspChnSetRate(k,22050*(s==S_PAS?hasard(.9f,1.1f):1));ndspChnSetFormat(k,NDSP_FORMAT_MONO_PCM16);volume(k,v);
	memset(&wb[k],0,sizeof wb[k]);wb[k].data_vaddr=sd[s];wb[k].nsamples=sn[s]/2;ndspChnWaveBufAdd(k,&wb[k]);}
void musique(const char*n){snprintf(voulu,24,"%s",n?n:"");}
static void remplit(int i){u8*b=bm+i*TB;u32 n=fread(b,1,TB,fm);if(n<TB){rewind(fm);n+=fread(b+n,1,TB-n,fm);}DSP_FlushDataCache(b,TB);memset(&wm[i],0,sizeof wm[i]);wm[i].data_vaddr=b;wm[i].nsamples=TB/4;ndspChnWaveBufAdd(0,&wm[i]);}
void musiqueMaj(float dt){if(!ok||!bm)return;bool change=strcmp(joue,voulu);vol=borne(vol+(change?-dt*1.2f:dt*.6f),0,.7f);
	if(change&&vol<=0){ndspChnWaveBufClear(0);ndspChnReset(0);if(fm)fclose(fm);fm=NULL;strcpy(joue,voulu);
		if(*joue){char p[48];snprintf(p,48,"romfs:/%s.raw",joue);fm=fopen(p,"rb");if(!fm){J("ABSENT %s",p);return;}ndspChnSetInterp(0,NDSP_INTERP_LINEAR);ndspChnSetRate(0,22050);ndspChnSetFormat(0,NDSP_FORMAT_STEREO_PCM16);for(int i=0;i<NB;i++)remplit(i);}}
	if(fm){volume(0,vol);for(int i=0;i<NB;i++)if(wm[i].status==NDSP_WBUF_DONE){remplit(i);break;}}}
