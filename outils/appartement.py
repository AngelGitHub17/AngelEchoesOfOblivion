#!/usr/bin/env python3
"""Fabrique romfs/modeles.bin (personnages, objets), romfs/lieux/appartement.bin et .txt, source/genere.h.
Repère : x vers la droite (0 à 9 m), y vers le haut, z vers le joueur (0 à 7 m). Le mur de devant n'existe pas."""
from personnages import *
LX,LZ,H=9.,7.,2.9
MUR=(.86,.72,.66); LAMB=(.47,.24,.27); PLAN=(.82,.56,.40); BOISF=(.50,.27,.24); BOISC=(.72,.45,.32); CREME=(.96,.90,.82)
s=M(); obst=[]                                    # décor fixe, obstacles (x0,z0,x1,z1)
def B(*a,o=True,**k):
    boite(*a,m=s,**k)
    if o: obst.append((a[0],a[2],a[3],a[5]))
# sol
for i in range(9):
    for j in range(7): s.quad((i,0,j+1),(i+1,0,j+1),(i+1,0,j),(i,0,j),"parquet",PLAN)
def mur(P,L_,y0,y1,tex,col,pas=1.):               # P(u,y) -> point ; u de 0 à L_
    n=max(1,round(L_/pas)); m_=max(1,round((y1-y0)/pas))
    for i in range(n):
        for j in range(m_):
            u0,u1=i*L_/n,(i+1)*L_/n; a,b=y0+(y1-y0)*j/m_,y0+(y1-y0)*(j+1)/m_; s.quad(P(u0,a),P(u1,a),P(u1,b),P(u0,b),tex,col)
FX0,FX1,FY0,FY1=1.15,3.05,1.02,2.45; PX0,PX1,PH=7.35,8.45,2.25; LB=.95
def fond(x0,x1,y0,y1):                            # morceau du mur du fond, lambris en bas
    if y0<LB:
        mur(lambda u,y:(x0+u,y,0),x1-x0,y0,min(y1,LB),"panneau",LAMB,.95)
        boite(x0,LB-.02,0,x1,LB+.05,.05,"bois",BOISF,s)
    if y1>LB: mur(lambda u,y:(x0+u,y,0),x1-x0,max(y0,LB),y1,"papier",MUR)
fond(0,FX0,0,H); fond(FX0,FX1,0,FY0); fond(FX0,FX1,FY1,H); fond(FX1,PX0,0,H); fond(PX0,PX1,PH,H); fond(PX1,LX,0,H)
for cote,P in((0,lambda u,y:(0,y,LZ-u)),(1,lambda u,y:(LX,y,u))):
    mur(P,LZ,0,LB,"panneau",LAMB,1.); mur(P,LZ,LB,H,"papier",MUR)
    x0,x1=((0,.05),(LX-.05,LX))[cote]; boite(x0,LB-.02,0,x1,LB+.05,LZ,"bois",BOISF,s,1.); boite(x0,0,0,x1,.12,LZ,"bois",BOISF,s,1.); boite(x0,H-.10,0,x1,H,LZ,"bois",BOISF,s,1.)
for a,b in((0,PX0),(PX1,LX)): boite(a,0,0,b,.12,.05,"bois",BOISF,s,1.)
boite(0,H-.10,0,LX,H,.06,"bois",BOISF,s,1.)
# fenêtre : cadre, croisillons, rideaux ; l'extérieur est un modèle à part, toujours lumineux
E_=.10
for a in((FX0-E_,FY0-E_,0,FX0,FY1+E_,.09),(FX1,FY0-E_,0,FX1+E_,FY1+E_,.09),(FX0,FY1,0,FX1,FY1+E_,.09),(FX0-.18,FY0-E_,0,FX1+.18,FY0,.22)): boite(*a,"bois",CREME,s)
xm=(FX0+FX1)/2; boite(xm-.035,FY0,0,xm+.035,FY1,.05,"bois",CREME,s); boite(FX0,1.95,0,FX1,2.0,.05,"bois",CREME,s)
boite(FX0-.45,2.62,.05,FX1+.45,2.67,.12,"blanc",OR,s)
for sg,x0 in((-1,FX0-.38),(1,FX1-.06)):
    for i in range(5): u=x0+i*.088; boite(u,.42,.07+.03*(i%2),u+.092,2.62,.15+.03*(i%2),"tissu",(.60,.13,.21) if i%2 else (.70,.17,.25),s)
dehors=M(); dehors.quad((FX0-.6,FY0-.4,-.35),(FX1+.6,FY0-.4,-.35),(FX1+.6,FY1+.3,-.35),(FX0-.6,FY1+.3,-.35),"dehors",(1,1,1))
# bureau : Angel y dort, face au joueur
B(1.15,.70,1.95,3.05,.77,2.72,tex="bois",col=BOISC); 
for x0 in(1.20,2.45): boite(x0,0,2.0,x0+.55,.70,2.66,"bois",BOISF,s,texs={"av":"panneau"})
boite(1.75,.25,2.62,2.45,.70,2.66,"panneau",BOISF,s)
boite(1.76,.771,2.12,2.42,.785,2.58,"blanc",(.55,.16,.22),s)                                 # dossier ouvert
for x0 in(1.79,2.10): s.quad((x0,.79,2.55),(x0+.29,.79,2.55),(x0+.29,.79,2.15),(x0,.79,2.15),"page",(1,1,1))
for i,(w,c) in enumerate(((.34,(.35,.42,.58)),(.31,(.68,.50,.32)),(.33,(.45,.20,.28)))): boite(1.24+i*.012,.77+i*.05,2.06,1.24+w,.82+i*.05,2.34,"blanc",c,s)
cone(8,.075,.77,.79,"blanc",OR,2.88,2.15,m=s,haut=True,r1=.075); cone(6,.014,.79,1.14,"blanc",OR,2.88,2.15,r1=.014,m=s); cone(8,.13,1.10,1.25,"tissu",(.98,.86,.62),2.88,2.15,r1=.07,m=s,haut=True)
# table d'écriture contre le mur de gauche, avec le manuscrit
B(.05,.70,3.30,.78,.76,4.75,tex="bois",col=BOISC)
for z in(3.36,4.63): boite(.62,0,z,.70,.70,z+.07,"bois",BOISF,s); boite(.08,0,z,.16,.70,z+.07,"bois",BOISF,s)
boite(.22,.76,3.82,.66,.79,4.22,"blanc",(.93,.88,.78),s); s.quad((.66,.795,4.22),(.66,.795,3.82),(.22,.795,3.82),(.22,.795,4.22),"page12",(1,1,1))
s.quad((.62,.765,4.58),(.70,.765,4.30),(.36,.765,4.24),(.28,.765,4.52),"page",(1,1,1)); boite(.30,.76,3.45,.42,.90,3.57,"blanc",(.20,.18,.30),s); pointe(s,(.36,.90,3.51),(.10,.30,.03),.022,(.95,.93,.98),"blanc")
def chaise(x,z,ry,c=(.62,.17,.24),ob=True):
    q=M()
    for a in(-.19,.19):
        for b in(-.18,.18): boite(a-.022,0,b-.022,a+.022,.44 if b>0 else 1.0,b+.022,"bois",BOISF,q)
    boite(-.23,.42,-.22,.23,.49,.22,"tissu",c,q); boite(-.20,.62,-.205,.20,.98,-.165,"tissu",c,q); s.add(q,mat(x,0,z,ry))
    if ob: obst.append((x-.24,z-.24,x+.24,z+.24))
chaise(1.18,4.02,-math.pi/2); chaise(2.10,1.42,0)
# bibliothèque : l'étagère du haut est à 2,25 m
def biblio(x0,x1,h,nb,z1=.42):
    B(x0,0,.02,x0+.05,h,z1,tex="bois",col=BOISF,o=False); B(x1-.05,0,.02,x1,h,z1,tex="bois",col=BOISF,o=False); obst.append((x0,0,x1,z1)); boite(x0,0,.0,x1,h,.05,"bois",(.36,.18,.18),s)
    for k in range(nb+1):
        y=.08+(h-.13)*k/nb; boite(x0,y-.03,.02,x1,y+.015,z1,"bois",BOISF,s)
        if k<nb:
            hh=(h-.13)/nb; L_=(x1-x0-.1); v=((0,1),(0,.62),(.30,1),(0,.55),(0,0))[k%5]
            if v[1]>v[0]:
                a=x0+.05+L_*v[0]; b=x0+.05+L_*v[1]; n=max(1,round((b-a)/.42)); boite(a,y+.015,.06,b,y+hh*.80,z1-.07,"blanc",(.40,.24,.24),s,texs={"d":"blanc","g":"blanc"})
                for i in range(n): u0=a+(b-a)*i/n; u1=a+(b-a)*(i+1)/n; s.quad((u0,y+.015,z1-.066),(u1,y+.015,z1-.066),(u1,y+hh*.80,z1-.066),(u0,y+hh*.80,z1-.066),"livres",(1,1,1))
biblio(3.95,5.35,2.62,5)
boite(4.80,.55+.10,.10,4.98,.86,.32,"blanc",(.92,.78,.62),s); cone(7,.10,1.62,1.80,"blanc",(.36,.55,.56),5.05,.22,r1=.07,m=s,haut=True)
MOD_dossier=M(); boite(-.17,0,-.05,.17,.27,.05,"blanc",(.80,.16,.24),MOD_dossier); boite(-.05,.08,.045,.05,.18,.056,"page",(1,1,1),MOD_dossier); MOD["dossier"]=MOD_dossier.contour(.012)
# meuble bas et microscope sous sa housse
B(5.75,0,.02,6.85,.82,.52,tex="bois",col=BOISC,texs={"av":"panneau"}); boite(5.71,.82,.0,6.89,.87,.56,"bois",BOISF,s)
loft([(.87,.17,.16,6.25,.28),(1.02,.155,.14,6.25,.28),(1.12,.10,.12,6.24,.27),(1.34,.075,.085,6.21,.24),(1.40,.03,.04,6.20,.23)],.6,"tissu",(.74,.74,.80),m=s)
loft([(.87,.19,.18,6.25,.28),(.90,.172,.162,6.25,.28)],.6,"tissu",(.66,.66,.74),m=s); boite(6.55,.87,.18,6.73,1.09,.22,"blanc",OR,s); s.quad((6.565,.885,.223),(6.715,.885,.223),(6.715,1.075,.223),(6.565,1.075,.223),"page",(.9,.86,.84))
s.quad((6.05,1.72,.03),(6.55,1.72,.03),(6.55,2.22,.03),(6.05,2.22,.03),"horloge",(1,1,1))
# coin cuisine, contre le mur de droite
B(8.34,0,2.55,8.99,.86,5.15,tex="bois",col=(.50,.56,.56),texs={"g":"panneau"},rep=.87); boite(8.29,.86,2.50,8.99,.91,5.20,"blanc",CREME,s,.9)
for i in range(6): z=2.55+i*.435; s.quad((8.985,.91,z),(8.985,.91,z+.435),(8.985,1.34,z+.435),(8.985,1.34,z),"faience",(.95,.90,.86))
for z in(2.75,3.05): 
    q=M(); cone(8,.045,0,.10,"blanc",(.96,.93,.88) if z<3 else (.62,.17,.24),r1=.055,m=q); s.add(q,mat(8.55,.91,z))
boite(8.45,.91,3.45,8.88,.93,3.95,"metal" if "metal" in T else "blanc",(.24,.22,.26),s); boite(8.72,1.78,2.7,8.99,1.82,4.9,"bois",BOISF,s,1.)
for i,(z,c) in enumerate(((2.85,(.84,.60,.36)),(3.1,(.40,.52,.52)),(3.35,(.72,.26,.30)),(4.2,(.92,.86,.76)),(4.45,(.92,.86,.76)))): q=M(); cone(7,.075,0,.20,"blanc",c,r1=.07,m=q,haut=True); s.add(q,mat(8.86,1.82,z))
b=M(); loft([(0,.115,.115,0,0),(.10,.12,.12,0,0),(.17,.075,.075,0,0),(.19,.03,.03,0,0),(.215,.028,.028,0,0)],.6,"blanc",(.70,.20,.26),m=b); pointe(b,(-.09,.06,0),(-.13,.12,0),.032,(.70,.20,.26),"blanc")
boite(-.075,.24,-.012,.075,.262,.012,"blanc",(.2,.16,.2),b); boite(-.075,.13,-.012,-.055,.25,.012,"blanc",(.2,.16,.2),b); boite(.055,.13,-.012,.075,.25,.012,"blanc",(.2,.16,.2),b); MOD["bouilloire"]=b.contour(.01)
c=M(); cone(9,.036,0,.085,"blanc",(.97,.95,.92),r1=.05,m=c); cone(9,.044,.078,.079,"blanc",(.34,.17,.12),r1=.0,m=c,base=False); boite(.045,.02,-.008,.075,.065,.008,"blanc",(.97,.95,.92),c); MOD["tasse"]=c.contour(.008)
# table ronde, deux chaises, tapis
s.quad((3.9,.012,4.75),(6.5,.012,4.75),(6.5,.012,2.55),(3.9,.012,2.55),"tapis",(.95,.95,.95))
cone(12,.52,.70,.75,"bois",BOISC,5.2,3.65,r1=.54,m=s,haut=True); cone(6,.05,0,.70,"bois",BOISF,5.2,3.65,r1=.05,m=s); cone(8,.24,0,.05,"bois",BOISF,5.2,3.65,r1=.20,m=s,haut=True); obst.append((4.78,3.23,5.62,4.07))
base=s; s=M(); ob0=len(obst)                       # à part : ce qui change entre le matin et le soir
chaise(4.45,3.65,math.pi/2,(.36,.46,.50)); chaise(5.95,3.65,-math.pi/2,(.36,.46,.50))
cone(8,.06,.75,.95,"blanc",(.36,.55,.56),5.2,3.65,r1=.045,m=s); 
for i in range(7): a=i*.9; pointe(s,(5.2,.94,3.65),(.13*math.sin(a),.24+.05*(i%3),.13*math.cos(a)),.014,(.36,.56,.36),"blanc"); cone(5,.035,1.18+.05*(i%3),1.22+.05*(i%3),"blanc",(.95,.72,.40) if i%2 else (.86,.28,.36),5.2+.125*math.sin(a),3.65+.125*math.cos(a),r1=.02,m=s,haut=True)
matin_=s; s=base; ob1=len(obst)
# porte manteau, plante, porte de la chambre
cone(8,.17,0,.04,"bois",BOISF,8.78,.42,r1=.14,m=s,haut=True); cone(6,.022,.04,1.85,"bois",BOISF,8.78,.42,r1=.018,m=s,haut=True); loft([(.78,.17,.10,8.76,.46),(1.45,.13,.09,8.76,.45),(1.66,.05,.05,8.77,.43)],.5,"tissu",(.34,.18,.30),m=s); obst.append((8.55,0,9,.66))
cone(8,.17,0,.34,"blanc",(.62,.36,.28),.38,5.95,r1=.23,m=s); cone(8,.21,.32,.325,"blanc",(.25,.15,.13),.38,5.95,m=s,base=False,r1=.0); obst.append((0,5.7,.64,6.2)); r=random.Random(3)
for i in range(15): a=r.uniform(0,6.28); l=r.uniform(.22,.42); pointe(s,(.38+.04*math.sin(a),.34,5.95+.04*math.cos(a)),(l*math.sin(a),r.uniform(.45,.95),l*math.cos(a)),.045,r.choice([(.30,.50,.32),(.38,.58,.34),(.26,.44,.34)]),"blanc")
for z0,z1,y1 in((1.05,2.05,2.1),): boite(0,0,z0-.09,.07,y1+.09,z1+.09,"bois",BOISF,s); boite(.0,0,z0,.085,y1,z1,"panneau",BOISC,s,1.05); boite(.085,1.0,z1-.13,.13,1.06,z1-.07,"blanc",OR,s)
# porte d'entrée : cadre fixe, battant animé, palier derrière
for a in((PX0-.10,0,0,PX0,PH+.10,.10),(PX1,0,0,PX1+.10,PH+.10,.10),(PX0-.10,PH,0,PX1+.10,PH+.10,.10)): boite(*a,"bois",BOISF,s)
q=M(); boite(0,0,-.05,1.1,PH,0,"bois",BOISC,q); 
for y0,y1 in((.12,.95),(1.08,2.12)):
    for x0,x1 in((.10,.50),(.60,1.0)): q.quad((x0,y0,.003),(x1,y0,.003),(x1,y1,.003),(x0,y1,.003),"panneau",(.66,.40,.29))
boite(.97,1.0,0,1.04,1.06,.07,"blanc",OR,q); MOD["porte"]=q
pal=M(); pal.quad((PX0-.3,0,0),(PX1+.3,0,0),(PX1+.3,0,-1.6),(PX0-.3,0,-1.6),"parquet",(.55,.40,.36)); pal.quad((PX0-.3,0,-1.6),(PX1+.3,0,-1.6),(PX1+.3,2.6,-1.6),(PX0-.3,2.6,-1.6),"papier",(.62,.52,.52))
pal.quad((PX0-.3,0,0),(PX0-.3,0,-1.6),(PX0-.3,2.6,-1.6),(PX0-.3,2.6,0),"papier",(.50,.42,.44)); pal.quad((PX1+.3,0,-1.6),(PX1+.3,0,0),(PX1+.3,2.6,0),(PX1+.3,2.6,-1.6),"papier",(.50,.42,.44))
# ------------------------------------------------ lumière du matin, calculée par sommet
FE=np.array([xm,1.75,.15]); SOL=np.array([.30,-.62,.72]); SOL/=np.linalg.norm(SOL)
def matin(p,n,c):
    v=FE-p; d=np.linalg.norm(v)+1e-6; l=max(0,np.dot(n,v/d))*.75+.25
    a=np.array([.54,.50,.60])+np.array([.80,.62,.42])*l/(1+(d/2.7)**2)+np.array([.30,.20,.10])*max(0,np.dot(n,np.array([-.3,.7,.65])))
    v=np.array([8.3,2.3,3.9])-p; d=np.linalg.norm(v)+1e-6; a+=np.array([.42,.26,.12])*(max(0,np.dot(n,v/d))*.7+.3)/(1+(d/1.6)**2)
    ao=1.
    for q in(p[0],LX-p[0],p[2],p[1]):
        if q>.02: ao*=.80+.20*min(1,q/.55)
    if p[1]<.02 and n[1]>.5:                          # ombre douce au pied des meubles
        for x0,z0,x1,z1 in obst:
            e=math.hypot(max(x0-p[0],0,p[0]-x1),max(z0-p[2],0,p[2]-z1)); ao*=.70+.30*min(1,e/.45)
    return tuple(min(1,float(x)) for x in np.array(c)*a*ao)
nu=M().add(s); s=M().add(s).add(matin_); s=decoupe(s,.62); L=Fichier(); L.modele("decor",s,matin); L.modele("palier",pal,lambda p,n,c:tuple(x*.62 for x in c)); L.modele("dehors",dehors)
# taches de soleil au sol et rayons (additifs, transparence par sommet)
sol=M(); ray=M()
for x0,x1 in((FX0,xm-.035),(xm+.035,FX1)):
    for y0,y1 in((FY0,1.95),(2.0,FY1)):
        Q=[np.array((x,y,0.)) for x,y in((x0,y0),(x1,y0),(x1,y1),(x0,y1))]; G=[q+SOL*(q[1]-.02)/-SOL[1] for q in Q]; z=uv("blanc",.5,.5); up=np.array([0,1.,0])
        sol.tri(G[2],G[1],G[0],z,z,z,(1,.80,.50),up); sol.tri(G[3],G[2],G[0],z,z,z,(1,.80,.50),up)
        for i,j in((0,1),(1,2),(2,3),(3,0)): ray.t.append([(Q[i],1),(Q[j],1),(G[j],0),up,(1,.86,.62)]); ray.t.append([(Q[i],1),(G[j],0),(G[i],0),up,(1,.86,.62)])
L.modele("soleil",sol); d0=L.n
for t in ray.t:
    for p,a in t[:3]: L.som(p,uv("blanc",.5,.5),(0,1,0),t[4],.15*a)
L.tab.append(("rayons",d0,L.n-d0)); L.ecrit(R+"/romfs/lieux/appartement.bin")
F=Fichier()
for k,m in MOD.items(): F.modele(k,m)
F.ecrit(R+"/romfs/modeles.bin")
open(R+"/romfs/lieux/appartement.txt","w").write("""# Appartement d'Angel et Elior. Écrit par outils/appartement.py
nom Chez Angel et Elior
taille %.2f %.2f
"""%(LX,LZ)+"".join("mur %.2f %.2f %.2f %.2f\n"%o for o in obst)+"""# objet nom x z rayon regard_x regard_z texte affiché
objet manuscrit 1.05 4.75 0.95 0.40 4.05 Le manuscrit
objet etagere 4.65 0.95 0.80 4.65 0.10 L'étagère haute
objet microscope 6.25 1.05 0.70 6.25 0.20 Sous la housse
objet porte 7.90 0.75 0.75 7.90 0.00 La porte
# plan nom x0 x1 (zone du joueur) caméra x y z, cible x y z, angle
plan bureau -1 3.5 2.60 2.55 7.90 2.05 0.95 1.70 38
plan centre 3.5 6.2 5.00 2.75 8.60 5.00 0.95 1.80 38
plan entree 6.2 10 7.00 2.50 7.90 7.35 1.05 1.40 38
# point nom x z angle
point reveil 3.35 1.70 0.5
point elior 3.60 3.05 -2.4
point porte_angel 7.55 1.35 3.14
point porte_elior 6.75 1.75 1.9
""")
# ------------------------------------------------ le même appartement, le soir (version 0.5)
obst[ob0:ob1]=[]; s=M()
for x in(4.94,5.55): chaise(x,2.85,0,(.36,.46,.50))
cone(6,.012,2.05,H,"blanc",(.2,.16,.2),5.24,3.45,r1=.012,m=s,base=False); abat=M(); cone(10,.27,1.92,2.10,"tissu",(1,.86,.58),5.24,3.45,r1=.12,m=abat,base=False); cone(10,.25,1.925,1.93,"blanc",(1,.95,.78),5.24,3.45,m=abat,r1=.0)
boite(4.66,.75,3.58,4.80,.77,3.80,"blanc",(.93,.88,.78),s)                                   # le carnet d'Elior
nu.add(s); LS=np.array([5.24,1.86,3.45])
def soir(p,n,c):
    v=LS-p; d=np.linalg.norm(v)+1e-6; bas=1 if p[1]<1.95 else .35; a=np.array([.25,.23,.34])+np.array([1.30,.92,.52])*bas*(max(0,np.dot(n,v/d))*.8+.2)/(1+(d/1.75)**2)
    v=np.array([2.88,1.16,2.15])-p; d=np.linalg.norm(v)+1e-6; a+=np.array([.62,.42,.22])*(max(0,np.dot(n,v/d))*.7+.3)/(1+(d/.85)**2)
    v=FE-p; d=np.linalg.norm(v)+1e-6; a+=np.array([.05,.09,.20])*(max(0,np.dot(n,v/d)))/(1+(d/2.2)**2); ao=1.
    for q in(p[0],LX-p[0],p[2],p[1]):
        if q>.02: ao*=.78+.22*min(1,q/.55)
    if p[1]<.02 and n[1]>.5:
        for x0,z0,x1,z1 in obst: e=math.hypot(max(x0-p[0],0,p[0]-x1),max(z0-p[2],0,p[2]-z1)); ao*=.62+.38*min(1,e/.45)
    return tuple(min(1,float(x)) for x in np.array(c)*a*ao)
nu=decoupe(nu,.50); S=Fichier(); S.modele("decor",nu,soir); S.modele("abat",abat)
nuit=M(); nuit.quad((FX0-.6,FY0-.4,-.35),(FX1+.6,FY0-.4,-.35),(FX1+.6,FY1+.3,-.35),(FX0-.6,FY1+.3,-.35),"dehors",(.15,.17,.36)); rn=random.Random(12)
nuit.quad((2.35,2.02,-.34),(2.60,2.02,-.34),(2.60,2.27,-.34),(2.35,2.27,-.34),"rond",(.90,.92,1.))
for i in range(13): x,y=rn.uniform(1.2,2.95),rn.uniform(1.06,1.24); nuit.quad((x,y,-.34),(x+.045,y,-.34),(x+.045,y+.065,-.34),(x,y+.065,-.34),"blanc",rn.choice([(1,.80,.42),(1,.88,.60),(.86,.60,.34)]))
S.modele("dehors",nuit); S.ecrit(R+"/romfs/lieux/soir.bin")
open(R+"/romfs/lieux/soir.txt","w").write("""# L'appartement, le soir. Écrit par outils/appartement.py
nom Chez Angel et Elior
taille %.2f %.2f
"""%(LX,LZ)+"".join("mur %.2f %.2f %.2f %.2f\n"%o for o in obst)+"""objet manuscrit 1.05 4.75 0.95 0.40 4.05 Le manuscrit
objet fenetre 2.95 0.85 0.90 2.50 0.00 La fenêtre
objet table 5.20 4.50 0.95 5.20 3.65 La table
plan bureau -1 3.5 2.60 2.55 7.90 2.05 0.95 1.70 38
plan centre 3.5 6.2 5.00 2.60 8.40 5.00 0.95 2.20 38
plan entree 6.2 10 7.00 2.50 7.90 7.35 1.05 1.40 38
plan table -1 10 5.24 1.70 6.50 5.24 0.98 3.00 38
plan verre -1 10 5.75 1.30 4.95 5.22 0.86 3.60 32
plan angel -1 10 5.60 1.36 4.75 4.96 1.17 2.95 32
plan elior -1 10 4.70 1.55 5.75 6.00 1.36 3.75 34
plan epaules -1 10 5.24 1.38 5.05 5.24 1.13 2.95 33
plan tel -1 10 4.20 1.42 4.90 4.98 1.14 2.98 32
point angel 3.55 2.30 1.2
point elior 6.10 3.80 -1.6
point angel_assis 4.94 2.93 0
point elior_assis 5.55 2.93 0
""")
print("soir",S.n//3,"triangles")
h="// Écrit par outils/appartement.py : ne pas modifier\n#pragma once\nenum{"+",".join("T_"+t.upper() for t in T)+"};\nstatic const float TUV[][2]={"+",".join("{%.5ff,%.5ff}"%uv(t,0,0) for t in T)+"};\n#define TUVL %.5ff\n"%((CA-2)/AT)
open(R+"/source/genere.h","w").write(h)
print("décor",L.tab[0][2]//3,"triangles ;",{k:MOD[k].t.__len__() for k in("f_tete","m_tete","e_tete")},"; personnage f",sum(len(m.t) for k,m in MOD.items() if k[:2]=="f_" and k!="f_tete_f"),"; sommets",F.n)
