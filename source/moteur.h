// Angel, Echoes of Oblivion — déclarations communes. Jeu et univers : DidiKaria.
#pragma once
#include <3ds.h>
#include <citro3d.h>
#include <citro2d.h>
#include <tex3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include "genere.h"
#ifndef VERSION
#error "VERSION vient du fichier VERSION, par le Makefile"
#endif
#define PI 3.14159265f
static inline float borne(float v,float a,float b){return v<a?a:v>b?b:v;}
static inline float mix(float a,float b,float t){return a+(b-a)*t;}
static inline float doux(float t){t=borne(t,0,1);return t*t*(3-2*t);}
static inline float ecart(float a,float b){float d=fmodf(b-a+PI,2*PI);if(d<0)d+=2*PI;return d-PI;}
static inline float hasard(float a,float b){return a+(b-a)*(rand()/(float)RAND_MAX);}
#ifdef AUTOTEST
void J(const char*f,...);          // journal du test automatique
#else
#define J(...) ((void)0)
#endif
// Tous les fichiers du jeu passent par ici : ceux d'une mise à jour installée passent avant ceux du jeu de base (maj.h).
// maj.h garde son état dans chaque .c qui l'inclut : seul rendu.c doit l'inclure.
void donneesInit(void);void donneesFin(void);
FILE*ouvre(const char*nom);const char*chemin(const char*nom);
void*lire(const char*nom,u32*taille,bool lineaire);

// ---------------------------------------------------------------- rendu.c
typedef struct{float p[3],t[2],n[3];u8 c[4];}Som;
typedef struct{char nom[16];u32 d,n;}Modele;
typedef struct{Modele*m;u32 nb;Som*s;}Paquet;      // un fichier de modèles en mémoire
typedef struct{float x,y,z,cx,cy,cz,angle;}Camera;
extern Paquet objets;extern Camera cam;extern float temps;
void renduInit(void);
bool paquetLit(Paquet*p,const char*nom);void paquetLibere(Paquet*p);
int modele(const Paquet*p,const char*nom);
void renduDebut(float iod);                        // caméra, état 3D
void coupe(int cote,float x);                       // 0 : rien ; 1 : garde le côté propre de la limite de suie ; 2 : le côté brûlé
void lumiere(float ar,float ag,float ab,float dr,float dg,float db);
void brouillard(float de,float a,float max,u32 couleur);
void lampe(float x,float y,float z,float rayon,float r,float g,float b);
void teinte(float r,float g,float b,float pr,float pg,float pb);
void tampon(const Paquet*p);void tamponDyn(void);
void dessine(const Paquet*p,int m,const C3D_Mtx*x);
C3D_Mtx place(float x,float y,float z,float a,float e);
C3D_Mtx fils(const C3D_Mtx*p,float x,float y,float z,float rx,float ry,float rz);
void melangeAlpha(float opacite);void melangeAdditif(float opacite);
void dynDebut(void);int dynPos(void);
void dynQuad(float x,float y,float z,const float d[3],const float e[3],int texture,const u8 c[4]);
void dynDessine(int de,int a);
void droiteCamera(float d[3]);
void particule(float x,float y,float z,float vx,float vy,float vz,float duree,float taille,u32 couleur,int texture,bool additif);
void particulesMaj(float dt);void particulesPrepare(bool additif);

// ---------------------------------------------------------------- perso.c
typedef struct{float bas,tx,ty,tz,hx,hy,ap[2],ar[2],ae[2],lp[2],lk[2];}Pose;      // [0] gauche, [1] droite
enum{FEMININE,MASCULINE};
typedef struct{const Paquet*pq;int torse,tete,ferme,bras,avant,cuisse,tibia,pan,nu;float taille,ep;}Corps;      // nu : avant-bras gauche, manche remontée
typedef struct{const Corps*corps;float x,z,y,a,vit,ph,cligne,voile;Pose p;bool dort,marche,nu,muet;float vx,vz,va;C3D_Mtx main;}Perso;
extern Corps corpsAngel[2],corpsElior;
void persoInit(void);Corps corps(const Paquet*pq,const char*prefixe,float taille,float epaules);
void poseRepos(Pose*p,float t);void poseMarche(Pose*p,float phase,float v);void poseMele(Pose*a,const Pose*b,float k);
void persoMaj(Perso*p,float dt,const Pose*voulue);  // voulue NULL : repos ou marche selon la vitesse
void persoDessine(Perso*p,float echelle);
bool persoVers(Perso*p,float x,float z,float v,float dt);

// ---------------------------------------------------------------- son.c
enum{S_BIP,S_VALIDE,S_PAGE,S_PAS,S_FORME,S_TASSE,S_PORTE,S_TEL,S_VELO,S_RESOUT,S_CORDE,S_COUP,S_SORT,S_BARRIERE,S_SUIE,S_ETEINT,S_FRAGMENT,S_DECLIC,S_SONNE,S_NB};
void sonInit(void);void sonFin(void);void son(int s,float v);
extern int volMus,volBruit;
void musique(const char*nom);void musiqueMaj(float dt);

// ---------------------------------------------------------------- texte.c
int var(const char*nom);void varMet(const char*nom,int v);void varsVide(void);int varsNb(void);const char*varNom(int i);
typedef struct{char qui[24],t[320];int hum,n;float a;bool on;int nc,sel;char choix[4][64],vers[4][32];}Dialogue;
extern Dialogue D;extern float vitesseTexte;
typedef struct{char qui[24],t[320];}Ancien;extern Ancien anciens[4];extern int nAnciens;
void textesLit(const char*nom);
void dialogue(const char*scene,void(*fin)(void));
void dialogueMaj(float dt);void dialogueSuite(void);
extern void(*actionTexte)(const char*);             // appelée pour chaque ligne @action

// ---------------------------------------------------------------- lieu.c
typedef struct{char id[16],nom[40];float x,z,r,rx,rz;}Objet;
typedef struct{char id[16];float x0,x1;Camera c;}Plan;
typedef struct{char nom[48];float lx,lz,porte;Paquet decor;int nm,no,np,npt;float mur[96][4];Objet obj[12];Plan plan[10];struct{char id[16];float x,z,a;}pt[12];}Lieu;
extern Lieu lieu;
bool lieuLit(const char*nom);
bool lieuLibre(float x,float z,float r);
void lieuGlisse(float*x,float*z,float dx,float dz,float r);
void lieuPoint(const char*id,float*x,float*z,float*a);
int lieuObjet(float x,float z,float a);              // objet à portée, ou -1

// ---------------------------------------------------------------- interface.c
#define COUL(r,g,b,a) C2D_Color32(r,g,b,a)
enum{GAUCHE=0,CENTRE=C2D_AlignCenter,DROITE=C2D_AlignRight};
void interfaceInit(void);void interfaceImage(void);
void txt(float x,float y,float e,u32 c,int al,float largeur,const char*f,...);
void rect(float x,float y,float w,float h,u32 c);void cadre(float x,float y,float w,float h,u32 fond,u32 bord);
extern int tenueAngel;                              // 0 : à la maison, 1 : en tailleur
void portraitsCabinet(void);void portraitsRue(void);void portraitsNox(void);
void portrait(float x,float y,float t,const char*qui,int forme,int hum,bool parle);
void logo(float x,float y,float e,float opacite);
void bulle(int forme);                               // dialogue de l'écran du haut
