#!/usr/bin/env python3
"""Portraits, dessinés avec l'outil du jeu DS de DidiKaria.  Usage : portraits.py chemin/vers/AngelAndTheLifeBroken
Une rangée par visage (Angel 1,64 m, Angel 1,95 m, Elior), 4 humeurs x bouche fermée / ouverte."""
import os,sys
from PIL import Image
sys.path.insert(0,os.path.abspath(sys.argv[1])+"/outils"); import portraits as P
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PS={q["nom"]:dict(q) for q in P.PG.PERSOS}
def yeux(t,p,r,expr,etat,couleur_sort=None):
    q=P.parametres_yeux(p,r,expr); y=p["yeux2"] if "yeux2" in p else (p["yeux"],)*2
    for s in(-1,1): P.oeil(t,dict(p,yeux=y[(s+1)//2]),r,q,50+s*9.6,s,etat,couleur_sort)
    if p.get("mark2") and etat<2:              # œil gauche : Mark 2, dissimulé (anneau fin, point de lumière)
        cx,cy=59.9,(q["haut"]+q["bas"])/2+.6; t.trait(P.ellipse_pts(cx,cy,2.5,2.9,20),(255,236,196),.45); t.ellipse(cx,cy,.8,.8,(240,253,255),contour=None)
    return q
P.RETOUCHES["Angel (démon)"].update(tenue="ange",epaules=14)      # tenue d'intérieur au lieu du manteau royal
P.yeux=yeux; f,m,e=PS["Angel (ange)"],PS["Angel (démon)"],PS["Elior"]
f.update(mark2=True); m.update(mark2=True,sourire=False); e.update(yeux2=((242,212,40),(60,190,96)))
for k in("manteau","manteau_bord","doublure","col_haut","boutons","chemise"): m.pop(k,None)
m.update(haut=(238,232,242),ceinture=(140,62,186),pantalon=(152,122,192))      # tenue d'intérieur, la même pour les deux formes
im=Image.new("RGB",(1024,512))
for j,p in enumerate((f,m,e)):
    for i,h in enumerate(("neutre","colere","inquiet","sourire")):
        for b in(0,2):
            x=P.portrait(p,h,0,b,k=P.K*4//3 if isinstance(P.K,int) else P.K); x=x[0] if isinstance(x,tuple) else x; im.paste(x.convert("RGB").resize((128,128),Image.LANCZOS),((i*2+b//2)*128,j*128))
im.save(R+"/gfx/portraits.png")
# --- version 0.2 : planche à part, pour que les mises à jour restent petites. Angel en tailleur, Hélène, Paul.
def nouveau(nom,tenue,visage,coiffure,ep=None,**k):
    P.RETOUCHES[nom]=dict(tenue=tenue,visage=visage,coiffure=coiffure,**({"epaules":ep} if ep else {})); return dict(nom=nom,peau=(246,214,190),peau_ombre=(222,180,156),**k)
t=dict(f,nom="Angel tailleur",haut=(112,34,56),lisere=(228,186,64),chemise=(240,236,244),cravate=(140,62,186)); P.RETOUCHES["Angel tailleur"]=dict(P.RETOUCHES["Angel (ange)"],tenue="uniforme")
h=nouveau("Hélène","uniforme","doux","epaules",20,cils=True,joues=(240,176,160),cheveux=(120,74,48),reflet=(172,116,76),longueur="epaules",yeux=(86,120,78),cravate=(76,118,120),pantalon=(76,118,120))
p=nouveau("Paul","uniforme","mature","soigne_court",None,cheveux=(120,74,48),reflet=(172,116,76),style="soigne",barbe=True,yeux=(112,74,42),cravate=(146,162,190),pantalon=(92,92,108))
im=Image.new("RGB",(1024,512))
for j,(q,veste,chemise) in enumerate(((t,(112,34,56),(240,236,244)),(h,(220,194,152),(76,118,120)),(p,(108,80,62),(158,174,204)))):
    P.PG.U_VESTE,P.PG.U_CHEMISE=veste,chemise
    for i,e_ in enumerate(("neutre","colere","inquiet","sourire")):
        for b in(0,2):
            x=P.portrait(q,e_,0,b,k=P.K*4//3 if isinstance(P.K,int) else P.K); x=x[0] if isinstance(x,tuple) else x; im.paste(x.convert("RGB").resize((128,128),Image.LANCZOS),((i*2+b//2)*128,j*128))
im.save(R+"/gfx/portraits_cabinet.png")
