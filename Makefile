.SUFFIXES:
-include $(DEVKITARM)/3ds_rules
APP_TITLE:=Angel, Echoes of Oblivion
V:=$(shell cat VERSION)
APP_DESCRIPTION:=Version $(V) - Un jeu de DidiKaria
APP_AUTHOR:=DidiKaria - NounoursCorp
T:=build$(if $(TEST),_test$(TEST))
ARCH:=-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CF:=-O2 -Wall -Wno-misleading-indentation -mword-relocations -ffunction-sections -ffast-math $(ARCH) -D__3DS__ -DVERSION='"$(V)"' -I$(CTRULIB)/include -Isource $(if $(TEST),-DAUTOTEST=$(TEST))
OBJ:=$(patsubst source/%.c,$(T)/%.o,$(wildcard source/*.c))
all: $(T)/echoes.3dsx
# refabrique images, modèles et sons (python3, numpy, pillow)
donnees: ; python3 outils/appartement.py && python3 outils/rue.py && python3 outils/boulangerie.py && python3 outils/nox.py && python3 outils/seuil.py && python3 outils/sons.py && python3 outils/interface.py && python3 outils/verifie_textes.py
$(T): ; mkdir -p $@
romfs/scene.shbin: source/scene.v.pica ; picasso -o $@ $<
romfs/atlas.t3x: gfx/atlas.png ; tex3ds -f rgba8 -z auto -o $@ $<
romfs/logo.t3x: gfx/logo.png ; tex3ds -f rgba8 -z auto -o $@ $<
romfs/portraits.t3x: gfx/portraits.png ; tex3ds -f rgb565 -z auto -o $@ $<
romfs/portraits_cabinet.t3x: gfx/portraits_cabinet.png ; tex3ds -f rgb565 -z auto -o $@ $<
romfs/portraits_rue.t3x: gfx/portraits_rue.png ; tex3ds -f rgb565 -z auto -o $@ $<
romfs/suie.t3x: gfx/suie.png ; tex3ds -f rgba8 -z auto -o $@ $<
romfs/photo_soir.t3x: gfx/photo_soir.png ; tex3ds -f rgb565 -z auto -o $@ $<
romfs/portraits_nox.t3x: gfx/portraits_nox.png ; tex3ds -f rgb565 -z auto -o $@ $<
romfs/photo.t3x: gfx/photo.png ; tex3ds -f rgb565 -z auto -o $@ $<
romfs/pixel.bcfnt: gfx/pixel.ttf ; mkbcfnt -s 11 -o $@ $<
romfs/dialogue.bcfnt: gfx/pixel.ttf ; mkbcfnt -s 14 -o $@ $<
RF:=romfs/scene.shbin romfs/atlas.t3x romfs/suie.t3x romfs/logo.t3x romfs/portraits.t3x romfs/portraits_cabinet.t3x romfs/portraits_rue.t3x romfs/photo.t3x romfs/photo_soir.t3x romfs/portraits_nox.t3x romfs/pixel.bcfnt romfs/dialogue.bcfnt
$(T)/%.o: source/%.c source/moteur.h source/genere.h source/robot.h source/jeu.h source/maj.h VERSION | $(T) ; arm-none-eabi-gcc $(CF) -c $< -o $@
$(T)/echoes.elf: $(OBJ) ; arm-none-eabi-gcc -specs=3dsx.specs $(ARCH) $^ -L$(CTRULIB)/lib -lcitro2d -lcitro3d -lctru -lm -o $@
$(T)/echoes.smdh: gfx/icon.png VERSION | $(T) ; smdhtool --create "$(APP_TITLE)" "$(APP_DESCRIPTION)" "$(APP_AUTHOR)" $< $@
$(T)/echoes.3dsx: $(T)/echoes.elf $(T)/echoes.smdh $(RF) $(wildcard romfs/*/*) $(wildcard romfs/*.raw) $(wildcard romfs/*.ima) ; 3dsxtool $(T)/echoes.elf $@ --smdh=$(T)/echoes.smdh --romfs=romfs
