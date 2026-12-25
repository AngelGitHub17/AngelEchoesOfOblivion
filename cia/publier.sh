#!/bin/bash
# Lancé par GitHub (.github/workflows/publier.yml). Choisit seul entre jeu complet et mise à jour :
#   « maj_natives » à false dans paquet.json, ou base-X.json présent pour la version X -> jeu complet ; sinon -> mise à jour depuis le dernier jeu complet.
set -euo pipefail; cd "$(dirname "$0")/.."
stop(){ echo "::error::$1"; exit 1; }
V=$(tr -d '[:space:]' < VERSION); E=${ESSAI:-}
if [ -n "$E" ]; then [[ $E =~ ^[0-9]+\.[0-9]+(\.[0-9])?$ ]] || stop "Numéro d'essai attendu : 1.2 ou 1.2.3"; V=$E; echo "$V" > VERSION; fi
[[ $V =~ ^[0-9]+\.[0-9]+(\.[0-9])?$ ]] || stop "VERSION doit contenir 1.2 ou 1.2.3"
N=AngelEchoesOfOblivion
if [ -z "$E" ]; then
  T=$(gh api --paginate "repos/$GITHUB_REPOSITORY/releases?per_page=100" --jq '.[].tag_name')       # une panne de GitHub arrête tout ici
  if grep -qxF "v$V" <<< "$T"; then DEJA=1; else DEJA=0; fi
  NOTES=$(awk -v v="## $V" '$0==v{p=1;next} /^## /{p=0} p' NOUVEAUTES.md)
  [ "$DEJA" = 1 ] || [ -n "${NOTES//[[:space:]]/}" ] || stop "Ajoute une partie « ## $V » dans NOUVEAUTES.md."
fi
# les données viennent du dépôt : marquées récentes, elles ne sont pas refabriquées et restent identiques
find romfs -type f -exec touch {} +
docker run --rm -v "$PWD":/j -w /j "$IMAGE" sh -c "make -j4 && chown -R $(id -u):$(id -g) build"
[ -z "$(git status --porcelain romfs)" ] || stop "La compilation a modifié romfs/ : lance make sur ton ordinateur et ajoute romfs/ au commit."
# « maj_natives » à false dans paquet.json : toujours le jeu complet. Sur la vraie 3DS, une petite mise à jour s'installe mais la console lance encore l'ancien jeu.
if [ -f "base-$V.json" ] || python3 -c 'import json,sys; sys.exit(json.load(open("paquet.json")).get("maj_natives", True))'; then G=base; F=build/$N-$V.cia; else G=maj; F=build/$N-$V-maj.cia; fi
cia/faire_cia.sh $G
if [ $G = base ]; then git diff --exit-code "base-$V.json" || stop "base-$V.json ne correspond plus aux données du dépôt : refais « cia/faire_cia.sh base »."
else
  P=$(stat -c %s "$F"); C=$(( $(du -sb romfs | cut -f1) + $(stat -c %s build/echoes.elf) ))
  echo "Mise à jour : $((P/1024)) Ko, soit $((100*P/C)) % du jeu complet"
  [ $((2*P)) -le $C ] || stop "La mise à jour dépasse la moitié du jeu : publie un jeu complet (cia/faire_cia.sh base, puis ajoute base-$V.json au dépôt)."
fi
cp build/echoes.3dsx "build/$N-$V.3dsx"; (cd build; sha256sum "$(basename "$F")" "$N-$V.3dsx")
if [ -n "$E" ]; then echo "::notice::Essai $V réussi ($G), rien n'a été publié."; exit 0; fi
if [ "$DEJA" = 1 ]; then echo "::notice::La version $V est déjà publiée. Change VERSION pour en publier une nouvelle."; exit 0; fi
gh release create "v$V" "$F" "build/$N-$V.3dsx" --repo "$GITHUB_REPOSITORY" --target "$GITHUB_SHA" --title "Version $V" --notes "$NOTES"
echo "::notice::Version $V publiée ($G). NounoursStore la trouvera à sa prochaine recherche."
