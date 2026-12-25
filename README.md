# Angel, Echoes of Oblivion

JRPG au tour par tour pour Nintendo 3DS. **Jeu, univers et personnages : DidiKaria.**

Version 0.1 : la première scène du prologue, « Le matin ». Se déplacer, regarder, changer de forme, lire les dialogues.

| Touche | Action |
| --- | --- |
| Pad circulaire ou croix | Se déplacer, choisir |
| A, ou le bouton tactile | Regarder, continuer |
| Y, ou le bouton tactile | Changer de forme, une fois appris |
| START | Pause : pronom d'Angel, vitesse du texte |
| START + SELECT | Quitter |

## Compiler

Avec devkitARM (ou l'image Docker `devkitpro/devkitarm`) :

    make donnees        # images, modèles, sons : python3, numpy, pillow, fonttools
    make                # build/echoes.3dsx
    cia/faire_cia.sh    # build/echoes.cia : makerom et bannertool nécessaires
    make TEST=1         # un robot joue la scène et note tout dans sdmc:/echoes_test.txt

## Où se trouve quoi

- `romfs/textes/` : tous les dialogues, modifiables sans toucher au code
- `romfs/lieux/` : murs, objets et caméras de chaque lieu
- `outils/` : fabrication des modèles, textures, musiques et portraits
- `source/` : le moteur, un fichier par rôle, issu d'*Angel and the Freezing Memory*

Les portraits viennent de l'outil du jeu DS *Angel and The Life Broken*. Polices : Cinzel et Jersey 15 (licence OFL, dans `gfx/licences`).
