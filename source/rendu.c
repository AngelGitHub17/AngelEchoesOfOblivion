// Rendu 3D : repris du moteur d'Angel and the Freezing Memory, séparé du jeu.
#include "moteur.h"
#include "maj.h"
void donneesInit(void){Result r=majInit();(void)r;J("donnees %08lx, mise a jour installee : %d",(unsigned long)r,majPresente);}
void donneesFin(void){if(majPresente)romfsUnmount("maj");romfsExit();}
FILE*ouvre(const char*nom){J("ouvre %s",chemin(nom));return majOuvrir(nom);}
const char*chemin(const char*nom){static char p[256];return majChemin(nom,p,sizeof p);}
Paquet objets;Camera cam;float temps;
static DVLB_s*dvlb;static shaderProgram_s prog;static int uVp,uMdl,uLdir,uAmb,uDif,uLpos,uLcol,uTei,uPlus,uFog,uSuie;
static C3D_Tex atlas,tSuie;static C3D_Mtx VP;
#define DYNMAX 3000
static Som*dyn[2];static int dynN,dynB;
void*lire(const char*nom,u32*t,bool lin){FILE*f=ouvre(nom);if(!f){J("ABSENT %s",nom);if(t)*t=0;return NULL;}
	fseek(f,0,SEEK_END);u32 n=ftell(f);rewind(f);char*b=lin?linearAlloc(n):malloc(n+1);
	if(b){if(fread(b,1,n,f)!=n)J("LECTURE %s",nom);if(!lin)b[n]=0;}else J("MEMOIRE %s",nom);
	fclose(f);if(t)*t=n;return b;}
bool paquetLit(Paquet*p,const char*nom){FILE*f=ouvre(nom);if(!f){J("ABSENT %s",nom);return false;}
	u32 h[2]={0};fread(h,4,2,f);p->nb=h[0];p->m=malloc(h[0]*sizeof(Modele));p->s=linearAlloc(h[1]*sizeof(Som));
	bool ok=p->m&&p->s&&fread(p->m,sizeof(Modele),h[0],f)==h[0]&&fread(p->s,sizeof(Som),h[1],f)==h[1];fclose(f);
	if(ok)GSPGPU_FlushDataCache(p->s,h[1]*sizeof(Som));else J("PAQUET %s",nom);return ok;}
void paquetLibere(Paquet*p){free(p->m);if(p->s)linearFree(p->s);memset(p,0,sizeof*p);}
int modele(const Paquet*p,const char*nom){for(u32 i=0;i<p->nb;i++)if(!strncmp(p->m[i].nom,nom,16))return i;J("MODELE %s",nom);return 0;}
void renduInit(void){
	u32 t;void*sh=lire("scene.shbin",&t,true);dvlb=DVLB_ParseFile(sh,t);shaderProgramInit(&prog);shaderProgramSetVsh(&prog,&dvlb->DVLE[0]);
#define U(v,n) v=shaderInstanceGetUniformLocation(prog.vertexShader,n)
	U(uVp,"vp");U(uMdl,"mdl");U(uLdir,"ldir");U(uAmb,"amb");U(uDif,"dif");U(uLpos,"lpos");U(uLcol,"lcol");U(uTei,"teinte");U(uPlus,"plus");U(uFog,"fogp");U(uSuie,"suie");
	FILE*f=ouvre("atlas.t3x");if(f){Tex3DS_Texture x=Tex3DS_TextureImportStdio(f,&atlas,NULL,false);fclose(f);Tex3DS_TextureFree(x);}C3D_TexSetFilter(&atlas,GPU_LINEAR,GPU_LINEAR);
	f=ouvre("suie.t3x");if(f){Tex3DS_Texture x=Tex3DS_TextureImportStdio(f,&tSuie,NULL,false);fclose(f);Tex3DS_TextureFree(x);C3D_TexSetWrap(&tSuie,GPU_CLAMP_TO_EDGE,GPU_REPEAT);C3D_TexSetFilter(&tSuie,GPU_LINEAR,GPU_LINEAR);}
	for(int i=0;i<2;i++)dyn[i]=linearAlloc(DYNMAX*sizeof(Som));
	paquetLit(&objets,"modeles.bin");}
#define V(u,a,b,c,d) C3D_FVUnifSet(GPU_VERTEX_SHADER,u,a,b,c,d)
void lumiere(float ar,float ag,float ab,float dr,float dg,float db){V(uAmb,ar,ag,ab,0);V(uDif,dr,dg,db,0);}
void lampe(float x,float y,float z,float r,float cr,float cg,float cb){V(uLpos,x,y,z,1/(r*r));V(uLcol,cr,cg,cb,0);}
void teinte(float r,float g,float b,float pr,float pg,float pb){V(uTei,r,g,b,1);V(uPlus,pr,pg,pb,0);}
static void tamponS(const Som*s){C3D_BufInfo*b=C3D_GetBufInfo();BufInfo_Init(b);BufInfo_Add(b,s,sizeof(Som),4,0x3210);}
void tampon(const Paquet*p){tamponS(p->s);}
void tamponDyn(void){C3D_Mtx m;Mtx_Identity(&m);C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uMdl,&m);tamponS(dyn[dynB]);}
void dessine(const Paquet*p,int m,const C3D_Mtx*x){C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uMdl,x);C3D_DrawArrays(GPU_TRIANGLES,p->m[m].d,p->m[m].n);}
C3D_Mtx place(float x,float y,float z,float a,float e){C3D_Mtx m;Mtx_Identity(&m);Mtx_Translate(&m,x,y,z,true);Mtx_RotateY(&m,a,true);Mtx_Scale(&m,e,e,e);return m;}
C3D_Mtx fils(const C3D_Mtx*p,float x,float y,float z,float rx,float ry,float rz){C3D_Mtx m=*p;Mtx_Translate(&m,x,y,z,true);if(ry)Mtx_RotateY(&m,ry,true);if(rx)Mtx_RotateX(&m,rx,true);if(rz)Mtx_RotateZ(&m,rz,true);return m;}
static void combine(bool alphaSommet){
	for(int i=0;i<6;i++)C3D_TexEnvInit(C3D_GetTexEnv(i));
	C3D_TexEnv*e=C3D_GetTexEnv(0);C3D_TexEnvSrc(e,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);C3D_TexEnvFunc(e,C3D_RGB,GPU_MODULATE);C3D_TexEnvFunc(e,C3D_Alpha,alphaSommet?GPU_MODULATE:GPU_REPLACE);}
// deux décors superposés : chacun ne garde que son côté d'une ligne irrégulière (gfx/suie.png), par le test alpha
void coupe(int c,float x){combine(false);if(!c||!tSuie.data){C3D_TexBind(1,NULL);return;}C3D_TexBind(1,&tSuie);V(uSuie,.5f,.5f-x*.5f,.5f,0);
	C3D_TexEnv*e=C3D_GetTexEnv(0);C3D_TexEnvSrc(e,C3D_Alpha,GPU_TEXTURE0,GPU_TEXTURE1,0);C3D_TexEnvOpAlpha(e,GPU_TEVOP_A_SRC_ALPHA,c==1?GPU_TEVOP_A_SRC_ALPHA:GPU_TEVOP_A_ONE_MINUS_SRC_ALPHA,GPU_TEVOP_A_SRC_ALPHA);C3D_TexEnvFunc(e,C3D_Alpha,GPU_MODULATE);
	if(c==1){e=C3D_GetTexEnv(1);C3D_TexEnvInit(e);C3D_TexEnvSrc(e,C3D_RGB,GPU_PREVIOUS,GPU_TEXTURE1,0);C3D_TexEnvFunc(e,C3D_RGB,GPU_MODULATE);}}
// la couleur va vers celle du ciel avec la distance ; à appeler après renduDebut
void brouillard(float d0,float d1,float mx,u32 c){V(uFog,d0,1/(d1-d0),mx,0);C3D_TexEnv*e=C3D_GetTexEnv(1);C3D_TexEnvInit(e);C3D_TexEnvSrc(e,C3D_RGB,GPU_CONSTANT,GPU_PREVIOUS,GPU_PRIMARY_COLOR);C3D_TexEnvOpRgb(e,GPU_TEVOP_RGB_SRC_COLOR,GPU_TEVOP_RGB_SRC_COLOR,GPU_TEVOP_RGB_SRC_ALPHA);C3D_TexEnvFunc(e,C3D_RGB,GPU_INTERPOLATE);C3D_TexEnvColor(e,c);}
void renduDebut(float iod){
	C3D_Mtx pr,vw;float d=sqrtf(powf(cam.x-cam.cx,2)+powf(cam.y-cam.cy,2)+powf(cam.z-cam.cz,2));
	Mtx_PerspStereoTilt(&pr,C3D_AngleFromDegrees(cam.angle),400.f/240,.3f,40,iod,d,false);Mtx_LookAt(&vw,FVec3_New(cam.x,cam.y,cam.z),FVec3_New(cam.cx,cam.cy,cam.cz),FVec3_New(0,1,0),false);Mtx_Multiply(&VP,&pr,&vw);
	C3D_BindProgram(&prog);C3D_AttrInfo*a=C3D_GetAttrInfo();AttrInfo_Init(a);AttrInfo_AddLoader(a,0,GPU_FLOAT,3);AttrInfo_AddLoader(a,1,GPU_FLOAT,2);AttrInfo_AddLoader(a,2,GPU_FLOAT,3);AttrInfo_AddLoader(a,3,GPU_UNSIGNED_BYTE,4);
	C3D_TexBind(0,&atlas);combine(false);
	C3D_DepthTest(true,GPU_GREATER,GPU_WRITE_ALL);C3D_CullFace(GPU_CULL_BACK_CCW);C3D_AlphaTest(true,GPU_GREATER,100);C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ZERO,GPU_ONE,GPU_ZERO);
	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uVp,&VP);V(uLdir,-.32f,.66f,.68f,0);V(uFog,0,0,0,0);V(uSuie,0,0,0,0);teinte(1,1,1,0,0,0);lampe(0,0,0,1,0,0,0);}
static void melange(float o,bool add){combine(true);V(uFog,0,0,0,o);lumiere(1,1,1,0,0,0);lampe(0,0,0,1,0,0,0);C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_COLOR);C3D_AlphaTest(true,GPU_GREATER,2);C3D_CullFace(GPU_CULL_NONE);
	C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_SRC_ALPHA,add?GPU_ONE:GPU_ONE_MINUS_SRC_ALPHA,GPU_ZERO,GPU_ONE);}
void melangeAlpha(float o){melange(o,false);}
void melangeAdditif(float o){melange(o,true);}
// ---- quads recalculés à chaque image
void dynDebut(void){dynB^=1;dynN=0;}
int dynPos(void){return dynN;}
void dynDessine(int de,int a){if(a>de)C3D_DrawArrays(GPU_TRIANGLES,de,a-de);}
void droiteCamera(float d[3]){float x=cam.cx-cam.x,z=cam.cz-cam.z,l=hypotf(x,z)+1e-5f;d[0]=-z/l;d[1]=0;d[2]=x/l;}
void dynQuad(float x,float y,float z,const float d[3],const float e[3],int tx,const u8 c[4]){
	if(dynN+6>DYNMAX)return;Som*s=&dyn[dynB][dynN];dynN+=6;static const s8 Q[6][2]={{-1,-1},{1,-1},{1,1},{-1,-1},{1,1},{-1,1}};const float P[3]={x,y,z};
	for(int i=0;i<6;i++){float a=Q[i][0],b=Q[i][1];for(int k=0;k<3;k++)s[i].p[k]=P[k]+d[k]*a+e[k]*b;s[i].t[0]=TUV[tx][0]+TUVL*(a*.5f+.5f);s[i].t[1]=TUV[tx][1]+TUVL*(b*.5f+.5f);s[i].n[0]=s[i].n[2]=0;s[i].n[1]=1;memcpy(s[i].c,c,4);}}
// ---- particules
#define NP 160
static struct{float x,y,z,vx,vy,vz,t,d,s;u8 c[4];int tx;bool add;}P[NP];
void particule(float x,float y,float z,float vx,float vy,float vz,float d,float s,u32 c,int tx,bool add){static int k;k=(k+1)%NP;P[k].x=x;P[k].y=y;P[k].z=z;P[k].vx=vx;P[k].vy=vy;P[k].vz=vz;P[k].t=0;P[k].d=d;P[k].s=s;P[k].c[0]=c>>24;P[k].c[1]=c>>16;P[k].c[2]=c>>8;P[k].c[3]=c;P[k].tx=tx;P[k].add=add;}
void particulesMaj(float dt){for(int i=0;i<NP;i++)if(P[i].t<P[i].d){P[i].t+=dt;P[i].x+=P[i].vx*dt;P[i].y+=P[i].vy*dt;P[i].z+=P[i].vz*dt;}}
void particulesPrepare(bool add){float d[3];droiteCamera(d);for(int i=0;i<NP;i++)if(P[i].t<P[i].d&&P[i].add==add){float k=P[i].t/P[i].d,s=P[i].s,o=fminf(1,k*5)*(1-k);u8 c[4];memcpy(c,P[i].c,4);c[3]=c[3]*o;float dd[3]={d[0]*s,0,d[2]*s},e[3]={0,s,0};dynQuad(P[i].x,P[i].y,P[i].z,dd,e,P[i].tx,c);}}
