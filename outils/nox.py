#!/usr/bin/env python3
"""Version 0.5 : « Ailleurs, Nox ». Fabrique romfs/persos/nox.bin (Nox, la porte, le verre, les barrières, le fragment, le téléphone) et romfs/lieux/couloir.bin/.txt.
Nox, fiche du jeu DS : 1,93 m, mince, longs cheveux blanc argenté ondulés, peau très pâle, manteau noir bordé d'argent, chemise sombre ouverte au col."""
from maillage import *
from textures import *
import personnages as P
PALE=(.945,.89,.905); NOIR=(.085,.075,.11); NOIR2=(.13,.115,.16); ARG=(.80,.82,.90); CHEM=(.23,.17,.29); CH1,CH2=(.88,.88,.94),(.75,.75,.85)
P.SK=PALE; MOD=P.MOD; avant=set(MOD)
def tete_n(face):
    h=P.casque(P.crane(face),CH1); r=random.Random(31)
    loft([(-.46,.10,.030,0,-.180),(-.32,.185,.046,.012,-.185),(-.16,.205,.055,-.012,-.176),(.02,.212,.060,.008,-.150),(.20,.208,.09,0,-.10)],.5,"cheveux",CH1,m=h)
    for i in range(8): x=-.17+i*.049; pointe(h,(x,-.34+.02*(i%2),-.185),(x*.2+(.03 if i%2 else -.03),-.20-.07*((i*3)%4)/3,-.01),.047,CH2 if i%3==1 else CH1)
    for s in(-1,1):         # deux longues mèches ondulées, devant les épaules
        loft([(-.34,.018,.034,s*.186,.085),(-.22,.030,.052,s*.206,.060),(-.10,.026,.050,s*.190,.080),(.06,.034,.066,s*.208,.056),(.32,.036,.078,s*.196,.05)],.4,"cheveux",CH1 if s<0 else CH2,m=h); pointe(h,(s*.186,-.33,.085),(s*.02,-.14,0),.032,CH1)
    for x,dx,l,c in((-.155,-.03,.21,CH1),(-.10,-.045,.17,CH2),(-.045,-.05,.12,CH1),(.03,.05,.11,CH1),(.09,.045,.16,CH1),(.150,.03,.22,CH2)): pointe(h,(x,.43,.150),(dx,-l,.045),.043,c)
    for i in range(6): a=r.uniform(-2.4,2.4)+math.pi; pointe(h,(.15*math.sin(a),.43,.14*math.cos(a)),(.03*math.sin(a),.03,.03*math.cos(a)-.04),.045,CH1)
    return h
t=loft([(-.06,.150,.108,0,0),(.14,.146,.102,0,0),(.38,.198,.124,0,0),(.52,.188,.108,0,0),(.58,.08,.07,0,0)],.45,"tissu",NOIR)
boite(-.055,-.03,.09,.055,.44,.128,"tissu",CHEM,t); t.quad((-.045,.40,.131),(.045,.40,.131),(.060,.545,.122),(-.060,.545,.122),"blanc",PALE)      # la chemise, ouverte au col
for s in(-1,1):
    boite(min(s*.055,s*.105),.10,.09,max(s*.055,s*.105),.55,.137,"tissu",NOIR2,t); boite(min(s*.105,s*.115),.08,.09,max(s*.105,s*.115),.55,.139,"blanc",ARG,t)
loft([(.49,.125,.112,0,-.012),(.635,.150,.128,0,-.030)],.5,"tissu",NOIR2,m=t,haut=False); loft([(.625,.151,.129,0,-.030),(.642,.152,.130,0,-.031)],.5,"blanc",ARG,m=t,haut=False)
boite(-.10,.30,.137,.02,.306,.145,"blanc",ARG,t); pointe(t,(0,.385,.140),(0,-.05,.004),.014,(.46,.24,.66),"blanc")                          # chaînette et pierre
P.perso("n_",t,NOIR,PALE,(.10,.09,.13),(.07,.06,.09),ARG,tete_n("v_nox"),tete_n("v_nox_f"),.93); MOD["n_neutre"]=M().add(tete_n("v_nox_n"),mat(s=1.16)).contour(.016)
c=loft([(-.66,.255,.215,0,-.03),(-.35,.215,.175,0,-.015),(0,.166,.118,0,0)],.45,"tissu",NOIR,bas=False); loft([(-.672,.258,.218,0,-.03),(-.650,.255,.215,0,-.03)],.45,"blanc",ARG,bas=False,m=c); MOD["n_pan"]=c.contour(.015)
# la porte qui n'est fixée à rien : un cadre, un battant, la même des deux côtés (centrée en x, z = 0)
q=M(); CAD=(.74,.71,.68); BAT=(.60,.57,.56)
for x0 in(-.60,.48): boite(x0,0,-.09,x0+.12,2.18,.09,"bois",CAD,q)
boite(-.64,2.18,-.11,.64,2.32,.11,"bois",CAD,q,bas=True); boite(-.62,0,-.12,.62,.035,.12,"bois",(.52,.49,.48),q); boite(-.48,.035,-.035,.48,2.18,.035,"bois",BAT,q)
for sg in(-1,1):
    for y0,y1 in((.16,.86),(1.02,2.04)):
        for x0,x1 in((-.41,-.05),(.05,.41)): boite(x0,y0,min(sg*.035,sg*.052),x1,y1,max(sg*.035,sg*.052),"panneau",(.68,.65,.64),q)
    cone(8,.035,0,.05,"blanc",ARG,r1=.03,m=(b:=M()),haut=True); q.add(b,mat(.40,.98,sg*.035,0,1,sg*math.pi/2))
MOD["porte"]=q.contour(.010)
q=M(); cone(4,.030,0,.075,"blanc",(.86,.92,1.),rot=.4,m=q,base=False); b=M(); cone(4,.030,0,.060,"blanc",(.70,.80,.98),rot=.4,m=b,base=False); q.add(b,mat(0,0,0,0,1,math.pi)); MOD["fragment"]=q.contour(.004,(.55,.62,.95))
q=M(); boite(-.10,0,-.09,.10,.05,.09,"blanc",(.16,.13,.17),q); boite(-.07,.05,-.05,.07,.085,.05,"blanc",(.16,.13,.17),q); cone(10,.055,.085,.092,"blanc",P.OR,0,.03,r1=.055,m=q,haut=True); MOD["tel"]=q.contour(.008)
q=M(); boite(-.022,-.10,-.02,.022,.10,.012,"blanc",(.16,.13,.17),q)
for y in(-.10,.10): b=M(); cone(8,.036,-.02,.02,"blanc",(.16,.13,.17),r1=.036,m=b,haut=True); q.add(b,mat(0,y,.022,0,1,math.pi/2))
MOD["combine"]=q.contour(.007)
F_=Fichier(); [F_.modele(k,m) for k,m in MOD.items() if k not in avant]
def voile(nom,m,col,a,bord=0):                    # surface transparente : plus claire sur les bords
    d=F_.n
    for x in m.t:
        for p,u in x[:3]: F_.som(p,u,x[3],col,a(p) if callable(a) else a)
    F_.tab.append((nom,d,F_.n-d))
g=M(); cone(12,.105,0,.20,"blanc",(1,1,1),r1=.078,m=g,base=False); voile("verre",g,(.80,.90,1.),.20); g=M(); cone(12,.078,.20,.201,"blanc",(1,1,1),r1=0,m=g,base=False); cone(12,.107,0,.008,"blanc",(1,1,1),r1=.107,m=g,base=False); cone(12,.080,.193,.201,"blanc",(1,1,1),r1=.080,m=g,base=False); voile("bord",g,(.92,.97,1.),.55)
g=M(); n=8
for i in range(4):
    a0,a1=i*math.pi/8,(i+1)*math.pi/8; cone(n,math.cos(a0),math.sin(a0),math.sin(a1),"blanc",(1,1,1),r1=math.cos(a1) if i<3 else 0,m=g,base=False)
voile("dome",g,(.30,1.,.62),lambda p:.42*(1-p[1])**2+.05)
F_.ecrit(R+"/romfs/persos/nox.bin"); print("nox",{k:len(m.t) for k,m in MOD.items() if k not in avant and k in("n_tete","n_torse","n_pan","porte")},F_.n//3,"triangles")
# ------------------------------------------------ le couloir : long, sans fenêtre, une lumière au plafond tous les 4 m
LX,LZ,H=3.6,30.,3.; ZP=13.; s=M(); MU=(.52,.49,.60); PL=(.40,.36,.46)
for i in range(4):
    for j in range(int(LZ)): x0,x1=i*.9,(i+1)*.9; s.quad((x0,0,j+1),(x1,0,j+1),(x1,0,j),(x0,0,j),"carreau",PL); s.quad((x0,H,j),(x1,H,j),(x1,H,j+1),(x0,H,j+1),"enduit",(.36,.34,.44))
for j in range(int(LZ)):
    for y0,y1,tex,c in((0,1,"panneau",(.34,.30,.40)),(1,2,"enduit",MU),(2,3,"enduit",MU)): s.quad((0,y0,j+1),(0,y0,j),(0,y1,j),(0,y1,j+1),tex,c); s.quad((LX,y0,j),(LX,y0,j+1),(LX,y1,j+1),(LX,y1,j),tex,c)
for x0,x1 in((0,.05),(LX-.05,LX)):
    for a,b in((0,.14),(.98,1.05),(H-.10,H)): boite(x0,a,0,x1,b,LZ,"bois",(.24,.21,.29),s,1.)
for z in range(1,int(LZ),4):
    for x0,x1 in((0,.16),(LX-.16,LX)): boite(x0,0,z-.14,x1,H,z+.14,"enduit",(.42,.39,.50),s,1.)
    boite(0,H-.18,z-.14,LX,H,z+.14,"enduit",(.42,.39,.50),s,1.,bas=True)
s.quad((0,0,0),(LX,0,0),(LX,H,0),(0,H,0),"enduit",(.05,.04,.06)); s.quad((LX,0,LZ),(0,0,LZ),(0,H,LZ),(LX,H,LZ),"enduit",(.05,.04,.06))
def lum(p,n,c):
    a=np.array([.17,.15,.23])
    for z in range(3,int(LZ),4): v=np.array([LX/2,H-.15,z])-p; d=np.linalg.norm(v)+1e-6; a=a+np.array([.62,.62,.80])*(max(0,np.dot(n,v/d))*.8+.2)/(1+(d/1.25)**2)
    ao=1.
    for q in(p[0],LX-p[0],p[1]):
        if q>.02: ao*=.78+.22*min(1,q/.5)
    return tuple(min(1,float(x)) for x in np.array(c)*a*ao)
s=decoupe(s,.75); L=Fichier(); L.modele("decor",s,lum); g=M()
for z in range(3,int(LZ),4): g.quad((LX/2-.42,H-.012,z-.09),(LX/2+.42,H-.012,z-.09),(LX/2+.42,H-.012,z+.09),(LX/2-.42,H-.012,z+.09),"blanc",(.92,.93,1.))
L.modele("neons",g); L.ecrit(R+"/romfs/lieux/couloir.bin")
open(R+"/romfs/lieux/couloir.txt","w").write("""# Le couloir de Nox. Écrit par outils/nox.py
nom Ailleurs
taille %.2f %.2f
plan loin -1 10 1.80 1.55 23.50 1.80 1.20 13.00 32
plan nox -1 10 2.55 1.62 13.70 1.18 1.60 15.10 34
plan touche -1 10 2.95 1.62 15.60 1.55 1.30 13.20 42
plan marche -1 10 1.95 1.50 20.40 1.72 1.24 14.00 36
plan bas -1 10 3.05 0.55 14.05 1.75 0.98 13.45 48
plan fin -1 10 2.78 1.02 13.22 1.62 1.00 13.32 40
point nox 1.15 15.20 3.0
point porte 1.80 13.00 0
"""%(LX,LZ)); print("couloir",L.n//3,"triangles")
