// Bruitages en mémoire ; musique lue petit à petit dans la romfs (moins de 200 Ko de mémoire, quelle que soit sa durée).
#include "moteur.h"
static const char*NOM[S_NB]={"s_bip","s_valide","s_page","s_pas","s_forme","s_tasse","s_porte","s_tel","s_velo","s_resout","s_corde","s_coup","s_sort","s_barriere","s_suie","s_eteint","s_fragment","s_declic","s_sonne"};
static bool ok;static s16*sd[S_NB];static u32 sn[S_NB];static ndspWaveBuf wb[12];
#define TB 32768                       // un tampon : 0,37 s
#define NB 5
static FILE*fm;static u8*bm;static ndspWaveBuf wm[NB];static char joue[24],voulu[24];static float vol;int volMus=4,volBruit=4;      // réglages du joueur, de 0 à 4
// musiques .ima : quatre fois plus petites (IMA ADPCM, un octet = gauche + droite)
static bool ima;static int pr[2],ix[2];static u8 cr[TB/4];
static const s8 II[8]={-1,-1,-1,-1,2,4,6,8};static const s16 PAS_[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
static s16 decode(int c,int n){int s=PAS_[ix[c]],d=s>>3;if(n&1)d+=s>>2;if(n&2)d+=s>>1;if(n&4)d+=s;pr[c]+=n&8?-d:d;if(pr[c]>32767)pr[c]=32767;if(pr[c]<-32768)pr[c]=-32768;ix[c]+=II[n&7];if(ix[c]<0)ix[c]=0;if(ix[c]>88)ix[c]=88;return pr[c];}
static void remplitIma(int i){s16*o=(s16*)(bm+i*TB);int k=0;while(k<TB/4){int n=fread(cr,1,TB/4-k,fm);if(n<=0){rewind(fm);pr[0]=pr[1]=ix[0]=ix[1]=0;if(!(n=fread(cr,1,TB/4-k,fm)))break;}for(int j=0;j<n;j++){*o++=decode(0,cr[j]&15);*o++=decode(1,cr[j]>>4);}k+=n;}}
static void volume(int c,float v){float m[12]={0};m[0]=m[1]=v;ndspChnSetMix(c,m);}
void sonInit(void){if(R_FAILED(ndspInit())){J("SON indisponible");return;}ok=true;ndspSetOutputMode(NDSP_OUTPUT_STEREO);bm=linearAlloc(TB*NB);
	for(int i=0;i<S_NB;i++){char n[32];snprintf(n,32,"%s.raw",NOM[i]);sd[i]=lire(n,&sn[i],true);if(sd[i])DSP_FlushDataCache(sd[i],sn[i]);}}
void sonFin(void){if(!ok)return;ndspChnReset(0);if(fm)fclose(fm);ndspExit();}
void son(int s,float v){static int c;if(!ok||!sd[s]||!volBruit)return;int k=1+c;c=(c+1)%10;ndspChnWaveBufClear(k);ndspChnReset(k);ndspChnSetInterp(k,NDSP_INTERP_LINEAR);ndspChnSetRate(k,22050*(s==S_PAS?hasard(.9f,1.1f):1));ndspChnSetFormat(k,NDSP_FORMAT_MONO_PCM16);volume(k,v*volBruit*.25f);
	memset(&wb[k],0,sizeof wb[k]);wb[k].data_vaddr=sd[s];wb[k].nsamples=sn[s]/2;ndspChnWaveBufAdd(k,&wb[k]);}
void musique(const char*n){snprintf(voulu,24,"%s",n?n:"");}
static void remplit(int i){u8*b=bm+i*TB;if(ima)remplitIma(i);else{u32 n=fread(b,1,TB,fm);if(n<TB){rewind(fm);n+=fread(b+n,1,TB-n,fm);}}DSP_FlushDataCache(b,TB);memset(&wm[i],0,sizeof wm[i]);wm[i].data_vaddr=b;wm[i].nsamples=TB/4;ndspChnWaveBufAdd(0,&wm[i]);}
void musiqueMaj(float dt){if(!ok||!bm)return;bool change=strcmp(joue,voulu);vol=borne(vol+(change?-dt*1.2f:dt*.6f),0,.7f);
	if(change&&vol<=0){ndspChnWaveBufClear(0);ndspChnReset(0);if(fm)fclose(fm);fm=NULL;strcpy(joue,voulu);
		if(*joue){char p[48];snprintf(p,48,"%s.ima",joue);fm=ouvre(p);ima=fm;pr[0]=pr[1]=ix[0]=ix[1]=0;if(!fm){snprintf(p,48,"%s.raw",joue);fm=ouvre(p);}if(!fm){J("ABSENT %s",p);return;}ndspChnSetInterp(0,NDSP_INTERP_LINEAR);ndspChnSetRate(0,22050);ndspChnSetFormat(0,NDSP_FORMAT_STEREO_PCM16);for(int i=0;i<NB;i++)remplit(i);}}
	if(fm){volume(0,vol*volMus*.25f);for(int i=0;i<NB;i++)if(wm[i].status==NDSP_WBUF_DONE){remplit(i);break;}}}
