#!/usr/bin/env python3
"""Vérifie romfs/textes avant la compilation : scènes introuvables, lettres absentes de la police, bulles trop longues."""
import glob,os,re,sys
from PIL import ImageFont
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); fo=ImageFont.truetype(R+"/gfx/pixel.ttf",19); vide=fo.getmask("\uffff").getbbox(); err=0; nb=0
try:
    from fontTools.ttLib import TTFont; car=set(TTFont(R+"/gfx/pixel.ttf").getBestCmap())
except ImportError: car=None
code="".join(open(f).read() for f in glob.glob(R+"/source/*.[ch]"))
code+="".join('"%s"'%l.split()[1] for f in glob.glob(R+"/romfs/lieux/*.txt") for l in open(f) if l.startswith("objet "))
lieux="".join(open(f).read() for f in glob.glob(R+"/romfs/lieux/*.txt"))
def mal(*a):
    global err; err+=1; print("ERREUR",*a)
def lignes(t,l):
    n,c=1,""
    for m in t.split(" "):
        if c and fo.getlength(c+" "+m)>l: n+=1; c=m
        else: c=(c+" "+m).strip()
    return n
for f in ("journal","photo"):                          # une donnée par ligne, pas de scènes
    for i,l in enumerate(open(R+"/romfs/textes/%s.txt"%f).read().split("\n"),1):
        if not l or l[0]=="#": continue
        t=l.split("|"); u=t[-1]
        if len(t)!=(3 if f=="journal" else 2): mal(f,i,"ligne mal écrite",l)
        petite=ImageFont.truetype(R+"/gfx/pixel.ttf",15 if f=="journal" else 19); grand=fo; fo=petite
        if lignes(u,286 if f=="journal" else 350)>(3 if f=="journal" else 1): mal(f,i,"trop long",u)
        fo=grand
        if car and any(ord(c) not in car for c in l): mal(f,i,"lettre absente de la police")
codeq=" ".join('"q_%s_%s"'%(a,b) for a in("helene","paul") for b in("adresse","mere","preuve")); code+=codeq
for f in glob.glob(R+"/romfs/textes/*.txt"):
    if os.path.basename(f) in("journal.txt","photo.txt"): continue
    s=open(f).read(); sc=re.findall(r"^\[(\w+)\]",s,re.M)
    for x in set(sc):
        if sc.count(x)>1: mal("scène en double",x)
        if '"%s"'%x not in code and "?%s|"%x not in s: mal("scène jamais utilisée",x)
    for i,l in enumerate(s.split("\n"),1):
        if not l or l[0] in "#[": continue
        if l.startswith("si "): l=l.split(":",1)[1].strip()
        if l.startswith("@plan "):
            if '"%s"'%l[6:] not in code and "plan %s "%l[6:] not in lieux: mal(i,"plan inconnu",l)
            continue
        if l[0]=="@":
            if '"%s"'%l[1:] not in code: mal(i,"action inconnue",l)
            continue
        if l[0]=="+": continue
        p=l.split("|",2)
        if l[0]=="?":
            if p[0][1:] not in sc: mal(i,"réponse vers une scène absente",l)
            t=l.split("|",1)[1]
        else:
            if len(p)<3 or p[1] not in "0123": mal(i,"ligne mal écrite",l); continue
            t=p[2]; nb+=1
        for g in(0,1):
            u=re.sub(r"\{([^|}]*)\|([^}]*)\}",lambda m:m.group(1+g),t); n=lignes(u,282 if p[0] else 356)
            if n>3: mal(i,"plus de 3 lignes",u)
            if len(u.encode())>318: mal(i,"trop long",u)
        if car:
            for c in t:
                if ord(c) not in car: mal(i,"lettre absente de la police",repr(c))
print(nb,"répliques vérifiées,",err,"erreur(s)"); sys.exit(err>0)
