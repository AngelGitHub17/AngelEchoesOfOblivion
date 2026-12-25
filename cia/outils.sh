#!/bin/bash
# Compile makerom et bannertool à des versions fixées, dans $OUTILS.
set -e; mkdir -p "$OUTILS"; cd "$OUTILS"
prendre(){ git init -q "$1"; git -C "$1" fetch -q --depth 1 "$2" "$3"; git -C "$1" checkout -q FETCH_HEAD; }
prendre ctr https://github.com/3DSGuy/Project_CTR "$MAKEROM_COMMIT"; (cd ctr/makerom && make deps && make -j4) > makerom.log 2>&1 || { tail -30 makerom.log; exit 1; }
cp ctr/makerom/bin/makerom .
prendre bt https://github.com/Epicpkmn11/bannertool "$BANNERTOOL_COMMIT"; cd bt/source
for f in $(find . -name '*.c'); do gcc -O2 -w -I. -c "$f" -o "$f.o"; done
g++ -O2 -std=c++11 -w -DVERSION_MAJOR=1 -DVERSION_MINOR=2 -DVERSION_MICRO=0 -I. -o ../../bannertool $(find . -name '*.cpp') $(find . -name '*.c.o')
ls -la "$OUTILS/makerom" "$OUTILS/bannertool"
