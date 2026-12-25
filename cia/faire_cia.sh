#!/bin/bash
# Après « make » : fabrique les paquets .cia au numéro écrit dans VERSION. Il faut makerom et bannertool (OUTILS = leur dossier).
#   cia/faire_cia.sh base   jeu complet, et base-X.json à garder dans le dépôt
#   cia/faire_cia.sh maj    mise à jour native : seulement ce qui a changé depuis le dernier jeu complet
set -e; cd "$(dirname "$0")/.."; O=${OUTILS:-/home/claude/outils3ds}; V=$(cat VERSION); G=${1:?base ou maj}
export MAKEROM=${MAKEROM:-$(command -v makerom || echo $O/makerom)}; BT=$(command -v bannertool || echo $O/bannertool)
python3 - <<'P'
import numpy as np,wave
a=np.fromfile('romfs/titre.raw','<i2').reshape(-1,2)[:int(22050*2.9)].astype(float); n=len(a); a*=np.minimum(1,(n-np.arange(n))/9000)[:,None]
w=wave.open('build/banniere.wav','wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(22050); w.writeframes(a.astype('<i2').tobytes())
P
$BT makebanner -i cia/banniere.png -a build/banniere.wav -o build/banniere.bnr
$BT makesmdh -s "Angel, Echoes of Oblivion" -l "Angel, Echoes of Oblivion - Version $V" -p "DidiKaria - NounoursCorp" -i gfx/icon.png -f visible,allow3d -o build/icone.icn
python3 paquet3ds.py "$G" "$V" paquet.json
