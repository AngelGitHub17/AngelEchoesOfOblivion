#!/usr/bin/env python3
"""Version 0.2 : le cabinet, Angel en tailleur, Hélène et Paul Marchal, la photographie."""
from personnages import *
import decor
from decor import Piece,BOISF,BOISC,CREME
# ------------------------------------------------ Angel en tailleur (forme féminine)
TAIL=(.44,.13,.22); TAILF=(.34,.10,.17); JUPE=(.27,.22,.30)
t=loft([(-.10,.162,.116,0,0),(.12,.132,.098,0,0),(.31,.170,.132,0,.012),(.41,.182,.128,0,.006),(.52,.170,.102,0,0),(.58,.075,.07,0,0)],.5,"tissu",TAIL)
boite(-.045,.16,.09,.045,.55,.138,"tissu",BLANC,t); boite(-.016,.24,.12,.016,.53,.148,"tissu",VIOLET,t)
for s in(-1,1): boite(min(s*.045,s*.088),.24,.09,max(s*.045,s*.088),.55,.146,"tissu",TAILF,t); boite(s*.028-.012,.10+.05*(s>0),.10,s*.028+.012,.124+.05*(s>0),.128,"blanc",OR,t)
loft([(.545,.112,.088,0,0),(.60,.090,.080,0,0)],.5,"blanc",BLANC,m=t); boite(-.135,.44,.10,-.085,.455,.142,"blanc",OR,t)
perso("t_",t,TAIL,SK,JUPE,(.20,.16,.22),BLANC,tete_f("v_angel_f"),tete_f("v_angel_f_f"),.84,st=1.24)
c=loft([(-.20,.200,.156,0,0),(0,.164,.121,0,0)],.45,"tissu",TAIL,bas=False); loft([(-.205,.203,.159,0,0),(-.185,.201,.157,0,0)],.45,"blanc",OR,bas=False,m=c); MOD["t_pan"]=c.contour(.014)
# ------------------------------------------------ Hélène et Paul : la quarantaine, le même châtain
CHA,CHA2=(.47,.29,.19),(.56,.36,.23); ROBE=(.30,.46,.47); ROBE2=(.24,.38,.40); GILET=(.86,.76,.60)
def tete_h(face,c=CHA,c2=CHA2,chignon=False):
    h=casque(crane(face),c); r=random.Random(21)
    if chignon:
        loft([(.30,.05,.05,0,-.20),(.36,.10,.09,0,-.22),(.45,.10,.09,0,-.22),(.51,.05,.05,0,-.20)],.55,"cheveux",c2,m=h); loft([(.02,.18,.05,0,-.125),(.20,.205,.09,0,-.10)],.5,"cheveux",c,m=h)
    else:
        loft([(-.06,.205,.060,0,-.125),(.05,.222,.085,0,-.115),(.22,.212,.10,0,-.10)],.55,"cheveux",c,m=h)
        for i in range(7): x=-.17+i*.057; pointe(h,(x,-.03,-.13),(x*.10,-.10-.02*(i%2),.015),.045,c2 if i%3==1 else c)
    for s in(-1,1):
        if not chignon: loft([(-.04,.030,.070,s*.205,.045),(.12,.036,.080,s*.210,.045),(.34,.036,.080,s*.196,.045)],.45,"cheveux",c,m=h); pointe(h,(s*.202,-.03,.06),(-s*.03,-.09,.02),.045,c2)
        else: loft([(.10,.018,.05,s*.196,.04),(.34,.03,.07,s*.194,.04)],.4,"cheveux",c,m=h)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.43,.150),(.05+r.uniform(-.02,.02),-.10-.03*(i>3),.04),.045,c2 if i==2 else c)
    return h
def tete_p(face):
    h=casque(crane(face),CHA); r=random.Random(8)
    for i in range(16):
        a=r.uniform(0,2*math.pi); el=r.uniform(.3,.98); y=.30+.17*el; rr=.20*(1-.45*el)
        if math.cos(a)>.35 and y<.42: continue
        pointe(h,(rr*math.sin(a),y,rr*.9*math.cos(a)-.01),(math.sin(a)*.03+.03,.03*el,math.cos(a)*.03-.03),.05,CHA2 if r.random()<.35 else CHA)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.43,.150),(.06,-.05-.02*(i%2),.045),.042,CHA2 if i in(1,4) else CHA)
    for s in(-1,1): boite(s*.198-.012,.13,.02,s*.198+.012,.30,.09,"cheveux",CHA,h)
    loft([(-.035,.10,.04,0,.075),(.03,.150,.125,0,.018),(.13,.180,.10,0,-.01)],.5,"cheveux",(.46,.29,.20),m=h,haut=False)      # barbe
    return h
def robe(p,gil,rob,rob2,tablier=False):
    t=loft([(-.08,.165,.120,0,0),(.12,.136,.102,0,0),(.31,.172,.136,0,.012),(.41,.184,.130,0,.006),(.52,.170,.102,0,0),(.58,.075,.07,0,0)],.5,"tissu",rob)
    if tablier: boite(-.105,-.06,.09,.105,.44,.150,"tissu",(.96,.94,.90),t)
    else:
        for s in(-1,1): boite(min(s*.075,s*.178),-.06,.02,max(s*.075,s*.178),.54,.142,"tissu",gil,t)
        boite(-.182,-.06,-.125,.182,.54,.03,"tissu",gil,t); boite(-.022,.46,.13,.022,.50,.146,"blanc",OR,t)
    perso(p,t,gil if not tablier else rob,SK,rob,(.34,.20,.18),gil if not tablier else rob2,tete_h(*(("v_mere",(.74,.72,.71),(.82,.80,.80),True) if tablier else ("v_helene",))),tete_h(*(("v_mere_f",(.74,.72,.71),(.82,.80,.80),True) if tablier else ("v_helene_f",))),.88,st=1.18)
    a=loft([(-.40,.050,.055,0,0),(-.15,.062,.068,0,0)],.45,"tissu",(.93,.80,.74)); loft([(-.17,.098,.108,0,0),(-.02,.096,.106,0,0),(.05,.080,.09,0,0)],.45,"tissu",rob2,m=a); loft([(-.47,.066,.13,0,.05),(-.40,.056,.10,0,.03),(-.36,.05,.055,0,0)],.4,"blanc",(.34,.20,.18),m=a); MOD[p+"tibia"]=a.contour(.016)
    c=loft([(-.50,.235,.190,0,0),(-.25,.215,.170,0,0),(0,.162,.120,0,0)],.45,"tissu",rob2,bas=False); 
    if tablier: boite(-.12,-.44,.13,.12,0,.185,"tissu",(.96,.94,.90),c)
    MOD[p+"pan"]=c.contour(.014)
robe("h_",GILET,ROBE,ROBE2); robe("g_",GILET,(.56,.40,.50),(.48,.33,.43),True)
CHEM=(.62,.68,.80); VEL=(.42,.31,.24)
t=loft([(-.06,.176,.122,0,0),(.14,.164,.112,0,0),(.38,.210,.134,0,0),(.52,.195,.11,0,0),(.58,.08,.07,0,0)],.45,"tissu",VEL); boite(-.055,.02,.10,.055,.54,.140,"tissu",CHEM,t)
for s in(-1,1): boite(min(s*.055,s*.105),.26,.09,max(s*.055,s*.105),.55,.146,"tissu",(.35,.25,.20),t)
loft([(.54,.115,.09,0,0),(.60,.10,.085,0,0)],.5,"tissu",CHEM,m=t)
perso("p_",t,VEL,SK,(.36,.36,.42),(.26,.17,.14),CHEM,tete_p("v_paul"),tete_p("v_paul_f"))
MOD["p_pan"]=loft([(-.15,.206,.150,0,0),(0,.182,.126,0,0)],.45,"tissu",VEL,bas=False).contour(.016)
# avant-bras de Paul, manche remontée : la peau est lisse
a=loft([(-.24,.050,.056,0,0),(-.06,.060,.066,0,0)],.5,"blanc",SK); loft([(-.09,.078,.084,0,0),(.02,.066,.070,0,0)],.5,"tissu",CHEM,m=a); loft([(-.37,.035,.045,0,.01),(-.31,.052,.058,0,.01),(-.23,.042,.05,0,0)],.5,"blanc",SK,m=a); MOD["p_nu"]=a.contour(.016)
# ------------------------------------------------ objets
q=M(); boite(-.10,0,-.09,.10,.05,.09,"blanc",(.16,.13,.17),q); boite(-.07,.05,-.05,.07,.085,.05,"blanc",(.16,.13,.17),q); cone(10,.055,.085,.092,"blanc",OR,0,.03,r1=.055,m=q,haut=True); MOD["telephone"]=q.contour(.008)
q=M(); boite(-.022,-.10,-.02,.022,.10,.012,"blanc",(.16,.13,.17),q)
for y in(-.10,.10): cone(8,.036,-.02,.02,"blanc",(.16,.13,.17),0,0,r1=.036,m=(k:=M()),haut=True); q.add(k,mat(0,y,.022,0,1,math.pi/2))
MOD["combine"]=q.contour(.007)
q=M(); q.quad((-.075,-.055,0),(.075,-.055,0),(.075,.055,0),(-.075,.055,0),"blanc",(.97,.95,.90)); q.quad((-.066,-.046,.001),(.066,-.046,.001),(.066,.046,.001),(-.066,.046,.001),"blanc",(.62,.66,.58)); MOD["photo"]=q
for nom,pref in(("tailleur",("t_",)),("marchal",("h_","p_"))):
    F=Fichier(); [F.modele(k,m) for k,m in MOD.items() if k.startswith(pref)]
    if nom=="marchal": [F.modele(k,MOD[k]) for k in("telephone","combine","photo")]
    os.makedirs(R+"/romfs/persos",exist_ok=True); F.ecrit(f"{R}/romfs/persos/{nom}.bin"); print(nom,F.n//3,"triangles")
# ------------------------------------------------ le cabinet : 7 x 6 m
P=Piece(7,6,2.9,(.70,.74,.72),(.36,.22,.24),(.70,.46,.36)); m=P.m
FX0,FX1,FY0,FY1=2.15,4.25,1.02,2.42; PX0,PX1,PH=5.45,6.55,2.25
for a in((0,FX0,0,2.9),(FX0,FX1,0,FY0),(FX0,FX1,FY1,2.9),(FX1,PX0,0,2.9),(PX0,PX1,PH,2.9),(PX1,7,0,2.9)): P.fond(*a)
P.cotes([(PX0,PX1)]); dehors=P.fenetre(FX0,FX1,FY0,FY1,(.30,.42,.40))
for a in((PX0-.10,0,0,PX0,PH+.10,.10),(PX1,0,0,PX1+.10,PH+.10,.10),(PX0-.10,PH,0,PX1+.10,PH+.10,.10)): boite(*a,"bois",BOISF,m)
# bureau d'Angel, en travers : Angel à gauche, les clients à droite
P.B(2.55,.72,1.85,3.45,.79,4.05,tex="bois",col=BOISC,o=True); P.B(2.60,0,1.92,3.40,.72,2.50,"bois",BOISF,texs={"d":"panneau","av":"panneau"}); P.B(2.60,0,3.40,3.40,.72,3.98,"bois",BOISF,texs={"d":"panneau","av":"panneau"}); P.B(3.34,.22,2.5,3.38,.72,3.40,"panneau",BOISF)
P.B(2.68,.79,2.62,3.02,.802,3.24,"blanc",(.55,.16,.22))
for z in(2.65,2.95): m.quad((2.70,.806,z),(2.70,.806,z+.26),(2.99,.806,z+.26),(2.99,.806,z),"page")
for i,(w,c) in enumerate(((.40,(.35,.42,.58)),(.36,(.68,.50,.32)),(.38,(.45,.20,.28)))): P.B(2.70+i*.015,.79+i*.05,3.52,3.00+i*.01,.84+i*.05,3.52+w,"blanc",c)
q=M(); cone(8,.085,0,.02,"blanc",OR,m=q,haut=True,r1=.085); cone(6,.014,.02,.36,"blanc",OR,r1=.014,m=q); boite(-.09,.33,-.17,.09,.42,.17,"blanc",(.20,.44,.34),q); m.add(q,mat(3.18,.79,2.12))
P.B(3.20,.79,2.86,3.24,.86,3.20,"blanc",OR); m.quad((3.241,.80,3.19),(3.241,.80,2.87),(3.241,.85,2.87),(3.241,.85,3.19),"page",(.9,.86,.8))
P.chaise(2.00,2.95,math.pi/2,(.52,.17,.26)); CL=(.34,.44,.44); P.chaise(4.62,2.52,-math.pi/2,CL); P.chaise(4.62,3.30,-math.pi/2,CL); P.chaise(6.62,4.60,-math.pi/2,CL)
m.quad((1.45,.012,4.5),(5.3,.012,4.5),(5.3,.012,1.4),(1.45,.012,1.4),"tapis",(.62,.74,.72))
# mur d'Angel : les codes, le diplôme ; mur des clients : gravures, meuble à dossiers
P.biblio(1.75,2.45,5,mat(0,0,5.35,math.pi/2),((0,1),)*5); P.obst.append((0,3.6,.40,5.35)); P.biblio(1.30,2.45,5,mat(0,0,1.50,math.pi/2),((0,1),(0,1),(.25,1),(0,1),(0,.7))); P.obst.append((0,.2,.40,1.5))
def cadre_g(z,y,l,h,tex,col=(1,1,1)): P.B(0,y-.04,z-.04,.03,y+h+.04,z+l+.04,"bois",BOISF); m.quad((.034,y,z+l),(.034,y,z),(.034,y+h,z),(.034,y+h,z+l),tex,col)
cadre_g(2.10,1.45,.55,.70,"diplome"); cadre_g(2.95,1.60,.42,.42,"horloge")
def cadre_d(z,y,l,h,tex,col=(1,1,1)): P.B(6.97,y-.04,z-.04,7,y+h+.04,z+l+.04,"bois",BOISF); m.quad((6.966,y,z),(6.966,y,z+l),(6.966,y+h,z+l),(6.966,y+h,z),tex,col)
cadre_d(1.75,1.40,1.05,.70,"dehors",(.86,.80,.74)); cadre_d(3.25,1.50,.55,.55,"tapis",(.80,.86,.80))
for i in range(3):
    P.B(6.42,i*.42,1.55,6.98,.02+(i+1)*.42-.03,2.95,"bois",(.44,.50,.48),texs={"g":"panneau"}); 
    for z in(1.90,2.60): P.B(6.39,i*.42+.19,z-.07,6.42,i*.42+.23,z+.07,"blanc",OR)
P.obst.append((6.4,1.55,7,2.95)); P.B(6.38,1.25,1.50,7,1.29,3.0,"bois",BOISF); q=M(); cone(8,.10,0,.22,"blanc",(.62,.30,.26),r1=.07,m=q,haut=True)
r=random.Random(5)
for i in range(11): a=r.uniform(0,6.28); l=r.uniform(.14,.28); pointe(q,(.03*math.sin(a),.2,.03*math.cos(a)),(l*math.sin(a),r.uniform(.22,.5),l*math.cos(a)),.035,r.choice([(.30,.50,.36),(.38,.58,.38)]),"blanc")
m.add(q,mat(6.70,1.29,2.62)); 
cone(8,.17,0,.04,"bois",BOISF,4.85,.40,r1=.14,m=m,haut=True); cone(6,.022,.04,1.85,"bois",BOISF,4.85,.40,r1=.018,m=m,haut=True); loft([(.72,.17,.10,4.83,.44),(1.45,.13,.09,4.83,.43),(1.66,.05,.05,4.84,.41)],.5,"tissu",(.52,.44,.34),m=m); P.obst.append((4.6,0,5.1,.66))
pal=M(); W=(.50,.44,.46)
pal.quad((PX0-.3,0,0),(PX1+.3,0,0),(PX1+.3,0,-1.6),(PX0-.3,0,-1.6),"parquet",(.50,.36,.32)); pal.quad((PX0-.3,0,-1.6),(PX1+.3,0,-1.6),(PX1+.3,2.6,-1.6),(PX0-.3,2.6,-1.6),"papier",W); pal.quad((PX0-.3,0,0),(PX0-.3,0,-1.6),(PX0-.3,2.6,-1.6),(PX0-.3,2.6,0),"papier",W); pal.quad((PX1+.3,0,-1.6),(PX1+.3,0,0),(PX1+.3,2.6,0),(PX1+.3,2.6,-1.6),"papier",W)
SOLE=np.array([-.22,-.66,.70]); SOLE/=np.linalg.norm(SOLE); lum=P.lumiere((.56,.54,.60),(.74,.62,.46),(3.1,1.35,2.2),(.30,.24,.14))
L=Fichier(); L.modele("decor",decoupe(m,.62),lum); L.modele("palier",pal,lambda p,n,c:tuple(x*.7 for x in c)); L.modele("dehors",dehors); P.soleil(L,SOLE); L.ecrit(R+"/romfs/lieux/cabinet.bin"); print("cabinet",L.n//3,"triangles")
open(R+"/romfs/lieux/cabinet.txt","w").write("# Le cabinet d'Angel. Écrit par outils/cabinet.py\nnom Le cabinet\ntaille 7.00 6.00\n"+"".join("mur %.2f %.2f %.2f %.2f\n"%o for o in P.obst)+"""# plan nom x0 x1, caméra x y z, cible x y z, angle : choisis par le nom de celui qui parle
plan general -1 10 3.45 2.35 8.10 3.40 0.82 2.60 38
plan angel -1 10 4.15 1.62 5.05 1.88 0.84 2.40 40
plan helene -1 10 2.95 1.55 4.85 4.72 0.80 2.70 36
plan paul -1 10 3.05 1.60 5.25 4.75 0.80 3.05 34
plan bras -1 10 3.15 1.75 5.00 4.45 0.60 3.10 32
plan elior -1 10 3.55 1.75 4.60 1.35 1.00 1.90 36
point angel 1.98 2.95 1.571
point helene 4.64 2.52 -1.571
point paul 4.64 3.30 -1.571
point elior 1.85 1.20 1.00
porte 5.45
""")
s=open(R+"/romfs/lieux/appartement.txt").read()
h="// Écrit par outils/appartement.py : ne pas modifier\n#pragma once\nenum{"+",".join("T_"+t.upper() for t in T)+"};\nstatic const float TUV[][2]={"+",".join("{%.5ff,%.5ff}"%uv(t,0,0) for t in T)+"};\n#define TUVL %.5ff\n"%((CA-2)/AT); open(R+"/source/genere.h","w").write(h)
if __name__=="__main__": import photo
