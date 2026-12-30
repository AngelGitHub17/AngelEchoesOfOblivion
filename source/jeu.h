// Ce que les scènes du jeu partagent.
#pragma once
#include "moteur.h"
enum{TITRE,PARTIES,PRONOM,CINE,JEU,SORTIE,CAB,RUE,BOUL,SOIR,FIN,CHAPITRE,SEUIL};
typedef struct{float x,z;bool a,b,x_,y,l,r,start,haut,bas,gauche,droite,touche,tient,lt,rt,bt;int tx,ty;}Entrees;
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
void tailleurCharge(void);void marchalCharge(void);
// Angel et Elior, partagés avec la scène 1 (main.c)
void noter(void);void suit(float dt);int formeA(void);void formeMet(int f);void mueVers(int f);bool mueEnCours(void);bool mueJoue(float dt,Pose*p);float mueForce(void);const Corps*corpsTenue(int f);
// scène 3 : rue.c
void rueEntre(void);void rueJoue(float dt);void rueCamera(Camera*c);void rueOmbres(void(*ombre)(float,float,float));void rueReperes(void);void rueDessine(void);void rueAmbiance(float dt);
void rueHaut(void);void rueBas(void);void rueMenus(void);bool rueAction(const char*a);
void rueVers(float dx,float dz);void rueFacteur(float*x,float*z);float rueRap(void);      // robot de test
void rueReprend(void);void costumeCharge(void);     // la rue pendant la scène 4 : l'entrée dans le mur, puis la sortie
// scène 4 : boul.c
extern float limite;                                 // la limite de suie, en x
void boulEntre(void);void boulJoue(float dt);void boulCamera(Camera*c);void boulOmbres(void(*ombre)(float,float,float));void boulLueurs(void);void boulDessine(void);void boulAmbiance(float dt);
void boulHaut(void);void boulBas(void);void boulMenus(void);bool boulAction(const char*a);void boulRobot(void);
// le combat : combat.c
extern Perso clients[3];extern float stabilite;
bool combatOn(void);void combatDebut(void(*fin)(void));void combatJoue(float dt);void combatMenus(void);void combatCamera(Camera*c);int combatCadrage(void);void combatLueurs(void);void combatHaut(void);void combatBas(void);void combatRobot(void);
// scènes 5 et 6 : soir.c
void couloirEntre(void);void soirEntre(void);void soirJoue_(float dt);void soirCamera(Camera*c);void soirOmbres(void(*ombre)(float,float,float));void soirLueurs(void);void soirDessine(void);void soirAmbiance(float dt);
void soirHaut(void);void soirBas(void);bool soirAction(const char*a);void soirRobot(void);void porteFermee(void);
// chapitre 1 : chap1.c. Scène 8 « Une place vide » : devant le cabinet (SEUIL) ou rue des Tilleuls (RUE), selon var("choix_helene") ; scène 9 : la suite n'existe pas encore
void chapEntre(void);void chapReprend(void);void chapMaj(void);void chapHaut(void);void chapFin(void);void chapPoche(Pose*p);
void rueLendemain(void);bool rueMatin(void);
void seuilJoue(float dt);void seuilCamera(Camera*c);void seuilOmbres(void(*ombre)(float,float,float));void seuilLueurs(void);void seuilDessine(void);void seuilAmbiance(float dt);void seuilHaut(void);void seuilBas(void);bool seuilAction(const char*a);
void chapRobot(void);
// sauvegardes : sauve.c
typedef struct{bool pleine;int scene,minutes,pronom;}Resume;
extern int partie;                                   // emplacement en cours, 0 à 2
bool sauve(void);bool charge(int n);Resume resume_(int n);
int varsNb(void);const char*varNom(int i);
