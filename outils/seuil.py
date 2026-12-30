#!/usr/bin/env python3
"""Version 1.1 : devant le cabinet, au matin (chapitre 1, scène 1), et le pain dans son sac.
Repère : x le long du trottoir (0 à 16 m), la façade est en z = 0, la chaussée commence à 3,60 m."""
import rue; from rue import *
LX,LZ=16.,5.4; m=rue.m=M(); obst=rue.obst=[]; rue.LZ=LZ; r=rue.r=random.Random(11)
for i in range(-12,30):
    for j in range(12):
        tr=j<4; z0,z1=(j*.9,(j+1)*.9) if tr else (3.6+(j-4),3.6+(j-3)); y=0. if tr else -.12
        m.quad((i,y,z1),(i+1,y,z1),(i+1,y,z0),(i,y,z0),"dalle" if tr else "pave",(.88,.83,.79) if tr else (.72,.68,.70))
for i in range(-12,30,2): boite(i,-.12,3.46,i+2,.02,3.62,"blanc",(.82,.79,.76),m)
maison(-12,-4,1,"8",(.84,.78,.70),(.44,.50,.60),(.62,.38,.34),2); maison(-4,3.2,1,"8",(.90,.80,.66),(.40,.54,.48),(.68,.40,.34),2,1.0)
maison(12.8,21,1,"10",(.78,.80,.80),(.56,.34,.36),(.64,.38,.36),2,1.0,(3.3,4.0),(.32,.40,.42),(.92,.72,.56)); maison(21,30,1,"10",(.90,.76,.70),(.42,.50,.44),(.60,.36,.34),2)
# la façade du cabinet : pierre claire, porte bordeaux sous un auvent, trois hautes fenêtres
F_=Mur(3.2,12.8,1); H=6.1; PI_=(.93,.86,.80); BX=(.50,.16,.24)
F_.pan(0,.5,9.6,H,"enduit",PI_); F_.pan(0,0,9.6,.5,"dalle",(.72,.68,.68)); F_.b(0,.47,0,2.87,.54,.05,"blanc",(.84,.80,.76)); F_.b(4.33,.47,0,9.6,.54,.05,"blanc",(.84,.80,.76)); F_.bandeau(3.15); F_.toit(H,(.50,.36,.40))
for k in range(7): F_.b(0,.62+k*.40,0,.09,.62+k*.40+.30,.05,"blanc",(.86,.80,.75)); F_.b(9.26,.62+k*.40,0,9.6,.62+k*.40+.30,.05,"blanc",(.86,.80,.75))
u=3.05
F_.b(u-.18,.14,0,u,2.62,.12,"blanc",(.96,.92,.86)); F_.b(u+1.1,.14,0,u+1.28,2.62,.12,"blanc",(.96,.92,.86)); F_.b(u-.18,2.62,0,u+1.28,2.80,.16,"blanc",(.96,.92,.86)); F_.q(u,.14,u+1.1,2.62,"portev",(.72,.26,.34),.02); F_.b(u-.30,0,0,u+1.40,.14,.42,"blanc",(.80,.76,.73))
F_.b(u-.34,2.92,0,u+1.44,3.00,.62,"tuile",(.50,.34,.40)); F_.b(u+.93,1.18,.02,u+1.0,1.28,.10,"blanc",OR)
F_.b(u+1.42,1.42,0,u+1.98,1.98,.035,"blanc",(.46,.32,.18)); F_.q(u+1.45,1.45,u+1.95,1.95,"plaque_c",(1,1,1),.04)      # la plaque
F_.b(u-.92,1.12,0,u-.50,1.60,.17,"blanc",(.60,.18,.22)); F_.b(u-.94,1.58,0,u-.48,1.64,.20,"blanc",(.48,.13,.18)); F_.b(u-.85,1.46,.16,u-.57,1.49,.18,"blanc",(.16,.10,.12))      # la boîte aux lettres
for x in(.62,5.75,7.65): F_.fen(x,1.05,.98,1.50,BX,x!=.62)
for i in range(4): F_.fen(.72+i*2.36,3.85,.92,1.40,BX,i in(1,2))
for x,z in((.9,2.75),(14.7,2.75)): rue.tilleul(x,z,int(x*3)+2)
for x in(9.1,):                                    # le banc, sous les fenêtres
    for k in range(3): boite(x,.42,.62+k*.17,x+1.8,.46,.76+k*.17,"bois",(.56,.36,.26),m)
    for k in range(2): boite(x,.58+k*.17,.56,x+1.8,.70+k*.17,.60,"bois",(.56,.36,.26),m)
    for a in(.12,1.6): boite(x+a,0,.60,x+a+.07,.44,1.10,"blanc",(.26,.28,.28),m); boite(x+a,.44,.56,x+a+.07,.92,.61,"blanc",(.26,.28,.28),m)
    obst.append((x,.4,x+1.8,1.12))
rue.jardiniere(4.2,.10,1.1); rue.jardiniere(11.3,.10,1.2); obst.append((5.95,0,7.65,.45))
cone(8,.12,0,.35,"blanc",(.24,.28,.28),3.0,3.1,r1=.07,m=m); cone(6,.05,.35,2.9,"blanc",(.24,.28,.28),3.0,3.1,r1=.035,m=m); cone(6,.09,2.9,3.25,"blanc",(1,.95,.80),3.0,3.1,r1=.15,m=m); cone(6,.20,3.25,3.42,"blanc",(.24,.28,.28),3.0,3.1,m=m); obst.append((2.86,2.96,3.14,3.24))
S=np.array([-.50,.50,.70]); S/=np.linalg.norm(S); AR=((.9,2.75),(14.7,2.75))
def lum(p,n,c):
    f=max(0,float(np.dot(n,S))); o=1.
    for x,z in AR:
        t=(3.35-p[1])/S[1]
        if t>0: d=math.hypot(p[0]+S[0]*t-x,p[2]+S[2]*t-z); o*=1-.60*max(0,1-(d/1.75)**4) if d<1.75 else 1
    if 2.7<p[0]-3.2<4.6 and p[1]<2.92 and p[2]<.3: o*=.62
    a=np.array([.55,.56,.68])*(.86+.14*n[1])+np.array([.66,.50,.32])*f*o; ao=1.
    if n[1]>.5 and p[1]<.05:
        ao*=.70+.30*min(1,max(0,p[2])/.7)
        for x0,z0,x1,z1 in obst: e=math.hypot(max(x0-p[0],0,p[0]-x1),max(z0-p[2],0,p[2]-z1)); ao*=.74+.26*min(1,e/.45)
    elif p[1]<.6: ao*=.84+.16*min(1,max(0,p[1])/.5)
    return tuple(min(1,float(x)) for x in np.array(c)*a*ao)
m=decoupe(m,1.4); L=Fichier(); L.modele("decor",m,lum); d0=L.n
for t in rue.ciel.t:
    for p,q,c in t: L.som(p,q,(0,1,0),c)
L.tab.append(("ciel",d0,L.n-d0)); L.ecrit(R+"/romfs/lieux/seuil.bin"); print("seuil",L.n//3,"triangles")
open(R+"/romfs/lieux/seuil.txt","w").write("# Devant le cabinet. Écrit par outils/seuil.py\nnom Devant le cabinet\ntaille %.2f %.2f\n"%(LX,LZ)+"".join("mur %.2f %.2f %.2f %.2f\n"%o for o in obst)+"""# objet nom x z rayon regard_x regard_z texte affiché
objet helene 6.90 2.00 1.40 6.90 1.35 Hélène
objet boite 5.55 0.90 0.95 5.55 0.00 La boîte aux lettres
objet plaque 8.05 0.90 0.95 8.05 0.00 La plaque
objet banc 10.00 1.70 1.10 10.00 0.80 Le banc
objet partir 14.90 1.60 1.30 16.50 1.60 Partir
# plan nom x0 x1, caméra x y z, cible x y z, angle
plan large -1 60 4.90 1.75 7.60 6.10 1.30 0.60 42
plan helene -1 60 4.55 1.52 3.15 6.95 1.24 1.30 32
plan angel -1 60 7.75 1.50 3.35 5.10 1.22 2.00 36
plan sac -1 60 5.55 1.42 2.95 6.72 0.80 1.42 36
plan loin -1 60 13.05 1.50 5.45 12.72 1.10 1.90 40
plan poche -1 60 13.35 1.42 3.75 12.32 1.12 2.00 36
# point nom x z angle
point angel 1.60 2.10 1.571
point elior 0.60 2.45 1.571
point helene 6.90 1.35 -1.45
point devant 5.10 2.00 1.86
point derriere 4.15 2.45 1.86
point fin_angel 12.20 2.00 1.35
point fin_elior 13.20 1.80 -1.50
""")
# ------------------------------------------------ le pain, dans son sac en papier
q=M(); KR=(.84,.68,.48); loft([(0,.085,.058,0,0),(.13,.092,.064,0,0),(.24,.088,.050,0,0),(.262,.096,.058,0,0)],.35,"tissu",KR,m=q,haut=False)
for i in range(4): pointe(q,(-.07+i*.047,.25,.052),(.004,.034,.004),.024,(.90,.75,.55),"blanc")
k=M(); loft([(0,.050,.046,0,0),(.12,.062,.056,0,0),(.21,.052,.048,0,0),(.25,.026,.024,0,0)],.6,"croute",(.92,.66,.36),m=k); q.add(k,mat(.012,.13,0,.3,1,.06,.10))
F=Fichier(); F.modele("sac",q.contour(.008)); F.ecrit(R+"/romfs/persos/pain.bin"); print("pain",F.n//3,"triangles")
