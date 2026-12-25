// Ce que les scènes du jeu partagent.
#pragma once
#include "moteur.h"
enum{TITRE,PARTIES,PRONOM,CINE,JEU,SORTIE,CAB,FIN};
typedef struct{float x,z;bool a,b,x_,y,l,r,start,haut,bas,gauche,droite,touche,tient;int tx,ty;}Entrees;
extern Entrees In;extern int etat;extern float tEtat,noir,noirBut;extern bool camVite,pause_,journal_;
extern Perso A,E_;
static const u32 FOND=0xFF1C0D18,OR_=0xFF60B2E2,CLAIR=0xFFECF4FF,GRIS=0xFFB4A8B8,ROUGE_=0xFF2C1878,ETEINT=0xFF7C6C80,TRAIT=0xFF4C3850;
bool dans(int x,int y,int w,int h);
void va(int etat);
void bouton(int x,int y,int w,int h,bool actif,const char*touche,const char*texte);
void conversation(void);                             // ce qui vient d'être dit, sur l'écran du bas
void lieuDemande(const char*nom,void(*apres)(void)); // change de lieu quand la 3D ne dessine plus rien
// journal
void journalMaj(void);void journalBas(void);int journalNb(void);
// scène 2 : cabinet.c
void cabEntre(void);                                 // va dans la scène, à l'étape var("cab")
void cabJoue(float dt);void cabCamera(Camera*c);void cabOmbres(void(*ombre)(float,float,float));void cabDessine(void);
void cabHaut(void);void cabBas(void);bool cabMenus(void);bool cabAction(const char*a);bool cabLibre(void);
int qui_(void);int quoi_(void);                      // la question choisie (robot de test)
extern Corps corpsTailleur,corpsHelene,corpsPaul;
// sauvegardes : sauve.c
typedef struct{bool pleine;int scene,minutes,pronom;}Resume;
extern int partie;                                   // emplacement en cours, 0 à 2
bool sauve(void);bool charge(int n);Resume resume_(int n);
int varsNb(void);const char*varNom(int i);
