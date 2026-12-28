# Angel, Echoes of Oblivion

JRPG au tour par tour pour Nintendo 3DS. **Jeu, univers et personnages : DidiKaria.**

Version 0.4 : les quatre premières scènes du prologue, « Le matin », « Le cabinet », « Rue des Tilleuls » et « Le fragment ». Se déplacer, regarder, changer de forme, interroger, combattre au tour par tour, tenir un journal, sauvegarder.

| Touche | Action |
| --- | --- |
| Pad circulaire ou croix | Se déplacer, choisir |
| A, ou le bouton tactile | Regarder, continuer |
| Y, ou le bouton tactile | Changer de forme, une fois appris |
| X, ou le bouton tactile | Journal, au cabinet et dans la rue |
| B | Courir, dans la rue |
| L et R | Tourner la vue dans la rue ; rapprocher les colonnes de l'énigme |
| L et R, ou l'écran tactile | Zoomer et déplacer la photographie |
| START | Pause : sauvegarder, pronom d'Angel, vitesse du texte, retour au titre |
| START + SELECT | Quitter |

## Compiler

Avec devkitARM (ou l'image Docker `devkitpro/devkitarm`) :

    make donnees             # images, modèles, sons : python3, numpy, pillow, fonttools
    make                     # build/echoes.3dsx
    make TEST=1              # un robot joue la scène et note tout dans sdmc:/echoes_test.txt

## Publier une version

1. Changer le numéro dans `VERSION` et ajouter une partie du même numéro dans `NOUVEAUTES.md`.
2. Lancer `make` (et `make donnees` si des images, modèles ou sons ont changé), puis envoyer le tout sur `main`, `romfs/` compris.

GitHub compile, crée le **jeu complet** (`maj_natives` est à `false` dans `paquet.json` : sur la vraie 3DS, les petites mises à jour ne sont pas prises en compte) et publie la release. NounoursStore la trouve ensuite toute seule.
Avec `maj_natives` à `true` : si la mise à jour dépasse la moitié du jeu, GitHub s'arrête et le dit : lancer alors `cia/faire_cia.sh base` et ajouter `base-X.json` au dépôt, il publiera un **jeu complet**.

Pour essayer sans publier : onglet *Actions > Publier le jeu > Run workflow*, avec un numéro d'essai.

Ne jamais changer l'`UniqueId` de `cia/jeu.rsf`. Dans le code, ouvrir les fichiers avec `ouvre()`, `lire()` ou `chemin()`, jamais avec `romfs:/`.
Outils et méthode : `paquet3ds.py` et `source/maj.h` viennent de NounoursStore.

## Où se trouve quoi

- `romfs/textes/` : tous les dialogues, modifiables sans toucher au code
- `romfs/textes/journal.txt` : les notes du journal ; `photo.txt` : les légendes de la photographie
- `romfs/lieux/` : murs, objets et caméras de chaque lieu
- `outils/` : fabrication des modèles, textures, musiques et portraits
- `source/` : le moteur, un fichier par rôle, issu d'*Angel and the Freezing Memory*

Les portraits viennent de l'outil du jeu DS *Angel and The Life Broken*. Polices : Cinzel et Jersey 15 (licence OFL, dans `gfx/licences`).
