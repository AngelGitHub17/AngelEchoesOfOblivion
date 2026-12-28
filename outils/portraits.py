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
# --- version 0.3 : la rue. Rangée 0 : Angel en costume (1,95 m). Rangées 1 et 2 : deux voisins par rangée, neutre puis troublé.
an=dict(m,nom="Angel costume",haut=(112,34,56),lisere=(228,186,64),cravate=(140,62,186)); P.RETOUCHES["Angel costume"]=dict(P.RETOUCHES["Angel (démon)"],tenue="uniforme")
fl=nouveau("Le fleuriste","uniforme","mature","soigne_court",None,cheveux=(142,132,122),reflet=(186,178,168),style="soigne",barbe=True,yeux=(96,70,46),cravate=(86,128,92),pantalon=(96,88,84))
fa=nouveau("Le facteur","uniforme","jeune","soigne",None,cheveux=(172,116,64),reflet=(222,170,108),yeux=(78,112,150),cravate=(228,186,64),pantalon=(66,72,98))
en=nouveau("La petite fille","uniforme","doux","attache",26,cils=True,joues=(246,170,160),cheveux=(82,52,40),reflet=(132,88,64),yeux=(112,78,48),cravate=(220,66,86),pantalon=(214,160,66))
da=nouveau("La vieille dame","uniforme","doux","attache",21,cils=True,joues=(240,184,176),cheveux=(206,202,206),reflet=(244,242,246),yeux=(104,120,124),lunettes=True,cravate=(204,158,168),pantalon=(112,92,138))
im=Image.new("RGB",(1024,512))
for rang,col,q,veste,chemise,hum in((0,0,an,(112,34,56),(240,236,244),("neutre","colere","inquiet","sourire")),(1,0,fl,(209,189,158),(226,210,184),("neutre","inquiet")),(1,4,fa,(61,87,143),(230,230,240),("sourire","inquiet")),(2,0,en,(242,194,87),(250,244,236),("sourire","neutre")),(2,4,da,(204,158,168),(133,112,158),("sourire","inquiet"))):
    P.PG.U_VESTE,P.PG.U_CHEMISE=veste,chemise
    for i,e_ in enumerate(hum):
        for b in(0,2):
            x=P.portrait(q,e_,0,b,k=P.K*4//3 if isinstance(P.K,int) else P.K); x=x[0] if isinstance(x,tuple) else x; im.paste(x.convert("RGB").resize((128,128),Image.LANCZOS),((col+i*2+b//2)*128,rang*128))
im.save(R+"/gfx/portraits_rue.png")

# --- version 0.5 : Nox, tel que le jeu DS le dessine (fiche de DidiKaria)
im=Image.new("RGB",(1024,512)); q=PS["Nox"]
for i,e_ in enumerate(("neutre","colere","inquiet","sourire")):
    for b in(0,2):
        x=P.portrait(q,e_,0,b,k=P.K*4//3 if isinstance(P.K,int) else P.K); x=x[0] if isinstance(x,tuple) else x; im.paste(x.convert("RGB").resize((128,128),Image.LANCZOS),((i*2+b//2)*128,0))
im.save(R+"/gfx/portraits_nox.png")
