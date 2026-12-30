#!/usr/bin/env python3
"""Version 0.3 : la rue des Tilleuls, ses voisins, et Angel en costume (forme masculine).
Repère : x le long de la rue (0 à 48 m), z du trottoir des numéros pairs (0) à celui des impairs (14)."""
from cabinet import *
LX,LZ=48.,14.; r=random.Random(33)
# ------------------------------------------------ Angel en costume : le même ensemble que le tailleur, coupe droite
t=loft([(-.06,.176,.120,0,0),(.14,.162,.110,0,0),(.38,.214,.133,0,0),(.52,.20,.11,0,0),(.58,.08,.07,0,0)],.45,"tissu",TAIL)
boite(-.05,.16,.10,.05,.55,.142,"tissu",BLANC,t); boite(-.018,.20,.12,.018,.53,.152,"tissu",VIOLET,t)
for s in(-1,1): boite(min(s*.05,s*.098),.24,.10,max(s*.05,s*.098),.55,.150,"tissu",TAILF,t); boite(s*.03-.012,.08+.05*(s>0),.10,s*.03+.012,.104+.05*(s>0),.130,"blanc",OR,t)
loft([(.545,.12,.092,0,0),(.60,.098,.086,0,0)],.5,"blanc",BLANC,m=t); boite(-.150,.44,.10,-.10,.455,.146,"blanc",OR,t)
perso("c_",t,TAIL,SK,JUPE,(.20,.16,.22),BLANC,tete_m("v_angel_m"),tete_m("v_angel_m_f"))
c=loft([(-.17,.206,.152,0,0),(0,.182,.126,0,0)],.45,"tissu",TAIL,bas=False); loft([(-.175,.208,.154,0,0),(-.155,.206,.152,0,0)],.45,"blanc",OR,bas=False,m=c); MOD["c_pan"]=c.contour(.014)
# ------------------------------------------------ les voisins
def homme(face,c,c2,barbe=None,casquette=None,graine=8):
    h=casque(crane(face),c); q=random.Random(graine)
    for i in range(14):
        a=q.uniform(0,2*math.pi); el=q.uniform(.3,.98); y=.30+.17*el; rr=.20*(1-.45*el)
        if math.cos(a)>.35 and y<.42: continue
        if not casquette: pointe(h,(rr*math.sin(a),y,rr*.9*math.cos(a)-.01),(math.sin(a)*.03-.02,.03*el,math.cos(a)*.03-.03),.05,c2 if q.random()<.35 else c)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.42,.152),(-.05,-.05-.02*(i%2),.045),.042,c2 if i in(1,4) else c)
    for s in(-1,1): boite(s*.198-.012,.13,.02,s*.198+.012,.30,.09,"cheveux",c,h)
    if barbe: loft([(-.035,.10,.04,0,.075),(.03,.150,.125,0,.018),(.13,.180,.10,0,-.01)],.5,"cheveux",barbe,m=h,haut=False)
    if casquette:
        loft([(.36,.226,.205,0,-.01),(.42,.236,.215,0,-.01),(.50,.215,.20,0,-.02),(.52,.13,.12,0,-.02)],.55,"tissu",casquette,m=h); loft([(.352,.16,.10,0,.20),(.372,.16,.10,0,.20)],.55,"blanc",(.16,.17,.24),m=h); boite(-.035,.40,.19,.035,.46,.212,"blanc",OR,h)
    return h
def torse(col,col2,w=1.): 
    t=loft([(-.06,.176*w,.122*w,0,0),(.14,.164*w,.112*w,0,0),(.38,.210*w,.134*w,0,0),(.52,.195*w,.11*w,0,0),(.58,.08,.07,0,0)],.45,"tissu",col); loft([(.54,.115,.09,0,0),(.60,.10,.085,0,0)],.5,"tissu",col2,m=t); return t
# le fleuriste : tablier vert, et de la farine sur la manche gauche
CH_=(.82,.74,.62); TV=(.34,.50,.36); t=torse(CH_,CH_,1.06); boite(-.125,-.06,.10,.125,.42,.150,"tissu",TV,t); boite(-.06,.02,.15,.06,.14,.158,"tissu",(.28,.42,.30),t)
for s in(-1,1): boite(s*.09-.015,.42,.10,s*.09+.015,.56,.146,"tissu",TV,t)
perso("fl_",t,CH_,SK,(.40,.36,.34),(.28,.20,.18),CH_,homme("v_fleur",(.56,.52,.48),(.64,.60,.56),(.62,.58,.54)),homme("v_fleur_f",(.56,.52,.48),(.64,.60,.56),(.62,.58,.54)),1.05)
c=loft([(-.34,.196,.150,0,0),(0,.186,.130,0,0)],.45,"tissu",CH_,bas=False); boite(-.13,-.42,.10,.13,0,.158,"tissu",TV,c); MOD["fl_pan"]=c.contour(.016)
a=loft([(-.24,.076,.082,0,0),(-.19,.079,.084,0,0),(.02,.065,.069,0,0)],.5,"tissu",CH_); loft([(-.225,.080,.086,0,0),(-.10,.076,.081,0,0)],.5,"blanc",(1,1,.98),m=a,bas=False,haut=False)
for i in range(5): w=i*1.25; pointe(a,(.066*math.sin(w),-.10,.07*math.cos(w)),(.004*math.sin(w),.055,.004*math.cos(w)),.026,(1,1,.98),"blanc")
loft([(-.37,.037,.047,0,.01),(-.31,.054,.061,0,.01),(-.23,.044,.052,0,0)],.5,"blanc",SK,m=a); MOD["fl_nu"]=a.contour(.016)
# le facteur : veste bleue, casquette, sacoche
BL,BL2=(.24,.34,.56),(.18,.24,.42); t=torse(BL,(.90,.90,.94)); boite(-.012,.0,.10,.012,.52,.140,"tissu",BL2,t)
for y in(.10,.24,.38): boite(.02,y,.10,.044,y+.024,.144,"blanc",OR,t)
q=M(); boite(-.03,-.03,-.012,.03,.62,.012,"tissu",(.52,.34,.22),q); t.add(q,mat(.02,.02,.135,rz=.62)); boite(-.36,-.16,-.13,-.19,.10,.13,"tissu",(.56,.36,.22),t); boite(-.375,-.02,-.135,-.19,.11,.135,"tissu",(.48,.30,.19),t)
perso("fa_",t,BL,SK,(.26,.28,.38),(.16,.14,.17),BL2,homme("v_fact",(.68,.46,.26),(.78,.56,.32),None,BL,4),homme("v_fact_f",(.68,.46,.26),(.78,.56,.32),None,BL,4))
MOD["fa_pan"]=loft([(-.14,.204,.148,0,0),(0,.182,.126,0,0)],.45,"tissu",BL,bas=False).contour(.016)
# la petite fille : deux couettes, robe jaune ; la corde est à part
BR,BR2=(.34,.21,.16),(.42,.27,.20); JA,JA2=(.95,.76,.34),(.84,.62,.26)
def fille(face):
    h=casque(crane(face),BR)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.43,.150),(.01,-.13-.02*(i%2),.04),.045,BR2 if i==2 else BR)
    for s in(-1,1):
        loft([(-.02,.03,.03,s*.30,-.05),(.10,.062,.062,s*.29,-.05),(.24,.066,.066,s*.25,-.05),(.31,.035,.035,s*.21,-.05)],.5,"cheveux",BR,m=h); boite(s*.215-.03,.27,-.085,s*.215+.03,.32,-.015,"blanc",(.86,.26,.34),h); pointe(h,(s*.30,0,-.05),(s*.03,-.10,0),.03,BR2)
    return h
def dame_(p,rob,rob2,gil,h1,h2,larg,st,jupe,jambe=(.93,.80,.74),pied=(.34,.20,.18),tablier=None):
    t=loft([(-.08,.165,.120,0,0),(.12,.140,.104,0,0),(.31,.172,.136,0,.008),(.41,.182,.130,0,.004),(.52,.170,.102,0,0),(.58,.075,.07,0,0)],.5,"tissu",rob)
    if gil:
        for s in(-1,1): boite(min(s*.07,s*.180),-.06,.02,max(s*.07,s*.180),.54,.142,"tissu",gil,t)
        boite(-.184,-.06,-.125,.184,.54,.03,"tissu",gil,t)
    if tablier: boite(-.115,-.06,.09,.115,.40,.152,"tissu",tablier,t)
    perso(p,t,gil or rob,SK,rob,pied,gil or rob2,h1,h2,larg,st=st)
    a=loft([(-.40,.050*larg/.86,.055*larg/.86,0,0),(-.15,.062,.068,0,0)],.45,"tissu",jambe); loft([(-.17,.098,.108,0,0),(-.02,.096,.106,0,0),(.05,.080,.09,0,0)],.45,"tissu",rob2,m=a); loft([(-.47,.066,.13,0,.05),(-.40,.056,.10,0,.03),(-.36,.05,.055,0,0)],.4,"blanc",pied,m=a); MOD[p+"tibia"]=a.contour(.016)
    c=loft([(-jupe,.25,.205,0,0),(-jupe/2,.215,.170,0,0),(0,.162,.120,0,0)],.45,"tissu",rob2,bas=False)
    if tablier: boite(-.13,-jupe+.06,.13,.13,0,.200,"tissu",tablier,c)
    MOD[p+"pan"]=c.contour(.014)
dame_("en_",JA,JA2,None,fille("v_fille"),fille("v_fille_f"),.92,1.62,.34,(.98,.96,.94),(.78,.22,.30))
G1,G2=(.84,.82,.83),(.92,.90,.92); dame_("da_",(.52,.44,.62),(.44,.36,.54),(.80,.62,.66),tete_h("v_dame",G1,G2,True),tete_h("v_dame_f",G1,G2,True),.88,1.20,.5)
def marchande(face):
    h=casque(crane(face),(.20,.13,.12)); loft([(.10,.214,.13,0,-.075),(.27,.224,.18,0,-.036),(.38,.226,.21,0,-.012),(.45,.19,.18,0,-.01),(.505,.09,.09,0,-.01)],.55,"tissu",(.78,.32,.26),m=h); pointe(h,(0,.12,-.20),(0,-.16,-.06),.07,(.78,.32,.26),"tissu")
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.40,.155),(-.03,-.06,.03),.04,(.20,.13,.12))
    return h
dame_("ma_",(.56,.30,.32),(.46,.24,.27),None,marchande("v_march"),marchande("v_march_f"),.96,1.18,.5,tablier=(.95,.92,.86))
def corde():                                      # la corde, dans le plan des deux mains ; elle tourne autour de x
    q=M(); n=14; P=[np.array((-.40*math.cos(math.pi*i/n),-.66*math.sin(math.pi*i/n)**.8,0)) for i in range(n+1)]
    for i in range(n):
        for u,v in(((0,.011,0),(0,0,.011)),((0,0,.011),(0,-.011,0)),((0,-.011,0),(0,0,-.011)),((0,0,-.011),(0,.011,0))): u,v=np.array(u),np.array(v); q.quad(P[i]+u,P[i+1]+u,P[i+1]+v,P[i]+v,"blanc",(.96,.92,.84))
    return q
MOD["corde"]=corde()
for nom,pref in(("costume",("c_",)),("rue",("fl_","fa_","en_","da_","ma_"))):
    F=Fichier(); [F.modele(k,m) for k,m in MOD.items() if k.startswith(pref)]
    if nom=="rue": F.modele("corde",MOD["corde"])
    F.ecrit(f"{R}/romfs/persos/{nom}.bin"); print(nom,F.n//3,"triangles")
# ------------------------------------------------ la rue
m=M(); obst=[]; plats=[]
def B(*a,o=False,**k):
    boite(*a,m=m,**k)
    if o: obst.append((a[0],a[2],a[3],a[5]))
for i in range(-6,54):
    for j in range(14):
        tr=j<4 or j>=11; y=.0 if tr else -.10; m.quad((i,y,j+1),(i+1,y,j+1),(i+1,y,j),(i,y,j),"dalle" if tr else "pave",(.86,.82,.78) if tr else (.74,.70,.70))
for z,a in((4,1),(11,-1)):                        # bordures
    for i in range(-6,54,2): boite(i,-.10,z-.14 if a>0 else z,i+2,.02,z if a>0 else z+.14,"blanc",(.80,.77,.74),m)
class Mur:
    """façade : u le long du mur, d vers la rue. s=1 côté pair, s=-1 côté impair"""
    def __init__(s,x0,x1,sens): s.x0,s.x1,s.s=x0,x1,sens
    def p(s,u,y,d=0): return (s.x0+u,y,d) if s.s>0 else (s.x1-u,y,LZ-d)
    def q(s,u0,y0,u1,y1,tex,col,d=0,r=(0,0,1,1)): m.quad(s.p(u0,y0,d),s.p(u1,y0,d),s.p(u1,y1,d),s.p(u0,y1,d),tex,col,r)
    def pan(s,u0,y0,u1,y1,tex,col,pas=1.5):
        n=max(1,round((u1-u0)/pas)); k=max(1,round((y1-y0)/pas))
        for i in range(n):
            for j in range(k): s.q(u0+(u1-u0)*i/n,y0+(y1-y0)*j/k,u0+(u1-u0)*(i+1)/n,y0+(y1-y0)*(j+1)/k,tex,col)
    def b(s,u0,y0,d0,u1,y1,d1,tex="blanc",col=(1,1,1),**k): a,c=s.p(u0,y0,d0),s.p(u1,y1,d1); boite(min(a[0],c[0]),y0,min(a[2],c[2]),max(a[0],c[0]),y1,max(a[2],c[2]),tex,col,m,**k)
    def fen(s,u,y,l,h,vol,fleurs=False):
        s.b(u-.08,y-.10,0,u+l+.08,y,.14,"blanc",(.92,.88,.82)); s.b(u-.07,y+h,0,u+l+.07,y+h+.10,.07,"blanc",(.92,.88,.82)); s.q(u,y,u+l,y+h,"fen",(1,1,1),.02)
        for a in(u-.09-l*.46,u+l+.09): s.b(a,y,0,a+l*.46,y+h,.05,"volet",vol)
        if fleurs:
            s.b(u,y,.03,u+l,y+.16,.20,"bois",(.60,.36,.26))
            for i in range(6): a=s.p(u+l*(i+.5)/6,y+.14,.12); pointe(m,a,(r.uniform(-.06,.06),r.uniform(.12,.22),r.uniform(-.05,.05)),.07,r.choice([(.90,.30,.36),(.96,.62,.40),(.50,.66,.40),(.95,.86,.90)]),"feuilles")
    def porte(s,u,num,col,y0=.12):
        s.b(u-.12,y0,0,u,2.42,.09,"blanc",(.90,.86,.80)); s.b(u+1.05,y0,0,u+1.17,2.42,.09,"blanc",(.90,.86,.80)); s.b(u-.12,2.42,0,u+1.17,2.56,.12,"blanc",(.90,.86,.80)); s.q(u,y0,u+1.05,2.42,"portev",col,.02); s.b(u-.12,0,0,u+1.17,y0,.34,"blanc",(.78,.75,.72))
        i=("8","10","14","16","9","11","13","15").index(num); a,b=(i%2)/2,1-(i//2+1)/4; s.q(u+1.24,1.75,u+1.66,1.96,"numeros",(1,1,1),.03,(a,b,a+.5,b+.25))
    def vitrine(s,u,l,store=None):
        s.b(u-.08,.0,0,u+l+.08,.35,.12,"bois",BOISF); s.q(u,.35,u+l,2.35,"vitrine",(1,1,1),.03); s.b(u-.08,2.35,0,u+l+.08,2.72,.12,"bois",BOISF)
        if store:
            n=max(1,round(l/1.0))
            for i in range(n): a,b=u+l*i/n,u+l*(i+1)/n; m.quad(s.p(a,2.18,1.05),s.p(b,2.18,1.05),s.p(b,2.68,.12),s.p(a,2.68,.12),"store",store); m.quad(s.p(b,2.18,1.05),s.p(a,2.18,1.05),s.p(a,2.68,.12),s.p(b,2.68,.12),"store",tuple(v*.6 for v in store))
    def toit(s,H,col,prof=2.6,mont=1.7):
        L_=s.x1-s.x0; s.b(-.05,H-.22,0,L_+.05,H,.26,"blanc",(.90,.86,.80)); n=max(1,round(L_/1.4))
        for i in range(n):
            a,b=L_*i/n,L_*(i+1)/n
            for k in(0,1): m.quad(s.p(a,H+mont*k/2,.26-prof*k/2),s.p(b,H+mont*k/2,.26-prof*k/2),s.p(b,H+mont*(k+1)/2,.26-prof*(k+1)/2),s.p(a,H+mont*(k+1)/2,.26-prof*(k+1)/2),"tuile",col)
        for u in(L_*.22,): s.b(u,H+.7,-1.9,u+.55,H+2.3,-1.4,"brique",(.72,.44,.38))
    def bandeau(s,y): s.b(0,y,0,s.x1-s.x0,y+.12,.06,"blanc",(.92,.88,.82))
PIER=(.70,.68,.66)
def maison(x0,x1,sens,num,mur_,vol,toit,etages=2,porte=1.,vit=None,col_p=(.42,.30,.34),store=None,sans=(),trou=None):
    F_=Mur(x0,x1,sens); L_=x1-x0; H=3.15+2.75*(etages-1)
    if trou:                                       # une vraie ouverture : la fenêtre de la vieille dame
        a,b,c,d=trou; F_.pan(0,.45,a,H,"enduit",mur_); F_.pan(b,.45,L_,H,"enduit",mur_); F_.pan(a,.45,b,c,"enduit",mur_); F_.pan(a,d,b,H,"enduit",mur_)
    else: F_.pan(0,.45,L_,H,"enduit",mur_)
    F_.pan(0,0,L_,.45,"dalle",PIER); F_.b(0,.42,0,L_,.48,.04,"blanc",(.82,.79,.75))
    F_.bandeau(3.02); F_.toit(H,toit); F_.porte(porte,num,col_p)
    if vit: F_.vitrine(vit[0],vit[1],store)
    else:
        u=porte+2.55
        while u+1.0<L_-.55:
            if not trou or u+1.6<trou[0] or u-.6>trou[1]: F_.fen(u,1.05,.95,1.35,vol,r.random()<.4)
            u+=2.35
    for e in range(1,etages):
        n=max(1,int(L_/2.25)); 
        for i in range(n): F_.fen(L_*(i+.5)/n-.45,3.15+2.75*(e-1)+.72,.90,1.42,vol,r.random()<.45)
    return F_
# côté pair : 8, 10, le mur, 14, 16
maison(-6,0,1,"8",(.86,.76,.66),(.44,.52,.58),(.62,.36,.32),2); maison(0,8,1,"8",(.92,.84,.70),(.38,.52,.50),(.70,.40,.34),2,1.0)
maison(8,18,1,"10",(.90,.72,.64),(.36,.46,.60),(.62,.38,.36),3,8.2 if False else .8,(3.3,5.2),(.30,.44,.38),(.62,.86,.66))
maison(25,34,1,"14",(.78,.82,.78),(.62,.34,.32),(.70,.42,.34),3,.9); maison(34,42,1,"16",(.94,.86,.76),(.40,.44,.62),(.58,.36,.36),2,1.,(3.4,3.6),(.44,.28,.30),(.92,.66,.52)); maison(42,54,1,"16",(.84,.74,.74),(.42,.54,.46),(.66,.40,.36),2)
# le mur de briques, entre le 10 et le 14, et les deux pignons aveugles
BRI=(.86,.52,.42); W=Mur(18,25,1); W.pan(0,0,7,3.3,"brique",BRI,1.0); boite(17.95,3.3,-.30,25.05,3.42,.08,"blanc",(.80,.74,.70),m)
for i in range(26): u=r.uniform(.1,6.9); y=r.choice((0,0,0,3.42)); pointe(m,(18+u,y,.03 if y==0 else -.1),(r.uniform(-.05,.05),r.uniform(.08,.20),r.uniform(.0,.06)),.05,r.choice([(.40,.52,.34),(.50,.60,.38)]),"feuilles")
for x,h,s in((18,8.65,1),(25,8.65,-1)):
    for i in range(4):
        for j in range(5): a,b=-i*1.6,-(i+1)*1.6; y0,y1=h*j/5,h*(j+1)/5; Q=[(x,y0,a),(x,y0,b),(x,y1,b),(x,y1,a)] if s>0 else [(x,y0,b),(x,y0,a),(x,y1,a),(x,y1,b)]; m.quad(*Q,"enduit",(.80,.72,.66))
    q=[(x,h,.26),(x,h,-2.6),(x,h+1.7,-2.34)]; q=q if s>0 else [q[1],q[0],q[2]]; m.tri(*q,*[uv("enduit",.5,.5)]*3,(.80,.72,.66))
# derrière le mur : des toits lointains et un arbre
for x0,x1,h,z,c in((17,20.5,5.2,-15,(.80,.72,.72)),(20.5,23.4,4.4,-16,(.84,.78,.74)),(23.4,27,5.8,-15,(.78,.70,.74))): boite(x0,0,z-2,x1,h,z,"blanc",c,m); m.quad((x0-.2,h,z+.2),(x1+.2,h,z+.2),(x1+.2,h+1.4,z-1.4),(x0-.2,h+1.4,z-1.4),"tuile",(.70,.50,.50))
# côté impair : 9, 11 (la vieille dame), 13, 15
maison(-6,6,-1,"9",(.84,.80,.72),(.46,.40,.56),(.64,.38,.34),2); maison(6,17,-1,"9",(.82,.86,.88),(.36,.50,.62),(.60,.38,.38),2,1.2)
TR=(3.55,5.05,1.02,2.25); FD=maison(17,26,-1,"11",(.95,.80,.72),(.40,.56,.46),(.70,.42,.36),2,6.6,trou=TR)      # u : depuis x=26 vers x=17 -> fenêtre en x 20,95 à 22,45
maison(26,37,-1,"13",(.90,.86,.74),(.62,.38,.36),(.62,.38,.34),2,1.4,(4.2,4.4),(.34,.36,.48),(.70,.76,.94)); maison(37,54,-1,"15",(.82,.74,.70),(.38,.46,.54),(.66,.40,.36),2)
xa,xb=26-TR[1],26-TR[0]; za=LZ
for a,b in(((xa,TR[2],za+1.1),(xb,TR[3],za+1.1)),): m.quad((b[0],a[1],a[2]),(a[0],a[1],a[2]),(a[0],b[1],a[2]),(b[0],b[1],a[2]),"papier",(.62,.46,.42))
m.quad((xa,TR[2],za),(xa,TR[3],za),(xa,TR[3],za+1.1),(xa,TR[2],za+1.1),"blanc",(.50,.38,.36)); m.quad((xb,TR[2],za+1.1),(xb,TR[3],za+1.1),(xb,TR[3],za),(xb,TR[2],za),"blanc",(.50,.38,.36)); m.quad((xa,TR[3],za),(xb,TR[3],za),(xb,TR[3],za+1.1),(xa,TR[3],za+1.1),"blanc",(.42,.32,.32)); m.quad((xa,TR[2],za+1.1),(xb,TR[2],za+1.1),(xb,TR[2],za),(xa,TR[2],za),"bois",BOISF)
boite(xa-.12,TR[2]-.10,za-.20,xb+.12,TR[2],za+.05,"blanc",(.92,.88,.82),m)
for a in((xa-.10,TR[2],xa),(xb,TR[2],xb+.10)): boite(a[0],a[1],za-.07,a[2],TR[3],za,"blanc",(.92,.88,.82),m)
boite(xa-.10,TR[3],za-.07,xb+.10,TR[3]+.10,za,"blanc",(.92,.88,.82),m); boite(xa-.80,TR[2],za-.05,xa-.12,TR[3],za,"volet",(.40,.56,.46),m); boite(xb+.12,TR[2],za-.05,xb+.80,TR[3],za,"volet",(.40,.56,.46),m)
# bouts de rue : deux façades en travers
for x,s in((-6,1),(54,-1)):
    c=(.86,.78,.72) if s>0 else (.80,.80,.76)
    for i in range(7):
        for j in range(4): z0,z1=i*2,(i+1)*2; y0,y1=j*1.6,(j+1)*1.6; Q=[(x,y0,z1),(x,y0,z0),(x,y1,z0),(x,y1,z1)] if s>0 else [(x,y0,z0),(x,y0,z1),(x,y1,z1),(x,y1,z0)]; m.quad(*Q,"enduit",c)
    for i in range(5):
        for y in(1.0,3.8): z=1.2+i*2.6; e=x+s*.03; Q=[(e,y,z+1),(e,y,z),(e,y+1.4,z),(e,y+1.4,z+1)] if s>0 else [(e,y,z),(e,y,z+1),(e,y+1.4,z+1),(e,y+1.4,z)]; m.quad(*Q,"fen")
    Q=[(x+s*.2,6.4,14.2),(x+s*.2,6.4,-.2),(x-s*2.2,8.0,-.2),(x-s*2.2,8.0,14.2)]; m.quad(*(Q if s>0 else [Q[1],Q[0],Q[3],Q[2]]),"tuile",(.66,.40,.36))
# plaques, enseigne
Mur(8,18,1).q(6.9 if False else 8.9,3.5,9.85,3.95,"plaque",(1,1,1),.04,(0,.5,1,1)); Mur(25,34,1).q(.15,3.3,1.1,3.75,"plaque",(1,1,1),.04,(0,.5,1,1)); Mur(8,18,1).q(4.7,2.38,7.1,2.70,"plaque",(1,1,1),.14,(0,.03,1,.47))
# les tilleuls
TIL=[(5.5,4.7),(15.6,4.9),(27.4,4.7),(38.6,4.9),(45.4,4.7),(3.2,10.6),(11.4,10.4),(17.0,10.6),(26.6,10.5),(34.4,10.6),(43.0,10.5)]
def tilleul(x,z,k):
    cone(6,.17,-.10,2.7,"bois",(.52,.38,.32),x,z,rot=k,r1=.10,m=m); boite(x-.55,-.10,z-.55,x+.55,.015,z+.55,"blanc",(.46,.34,.28),m); q=random.Random(k)
    for i in range(4): a=k+i*1.6; pointe(m,(x,2.3,z),(.7*math.sin(a),1.0,.7*math.cos(a)),.07,(.50,.36,.30),"bois")
    for i,(dx,y,dz,R_) in enumerate(((0,3.0,0,1.45),(.75,3.2,.35,.95),(-.70,3.25,.30,.95),(.05,3.25,-.75,.95),(.10,4.2,.05,1.05))):
        c=q.choice([(.52,.68,.34),(.58,.74,.38),(.46,.62,.32)]); a=q.uniform(-.1,.1); loft([(y-.42*R_,.45*R_,.45*R_,x+dx,z+dz,tuple(v*.66 for v in c)),(y-.12*R_,.92*R_,.92*R_,x+dx+a,z+dz,tuple(v*.84 for v in c)),(y+.38*R_,.86*R_,.86*R_,x+dx,z+dz,c),(y+.74*R_,.42*R_,.42*R_,x+dx-a,z+dz,tuple(min(1,v*1.14) for v in c))],.62,"feuilles",c,m=m)
    for i in range(16):
        a=q.uniform(0,6.28); y=q.uniform(2.75,4.1); rr=1.42-.32*abs(y-3.2); pointe(m,(x+rr*.88*math.sin(a),y,z+rr*.88*math.cos(a)),(.34*math.sin(a),-.16,.34*math.cos(a)),.17,q.choice([(.60,.76,.40),(.50,.66,.34),(.90,.88,.56)]),"feuilles")
    obst.append((x-.22,z-.22,x+.22,z+.22))
for i,(x,z) in enumerate(TIL): tilleul(x,z,i+1)
# réverbères, bancs, jardinières
for x,z in((9.6,4.45),(33.6,4.45),(21.5,10.75)):
    cone(8,.12,0,.35,"blanc",(.24,.28,.28),x,z,r1=.07,m=m); cone(6,.05,.35,2.9,"blanc",(.24,.28,.28),x,z,r1=.035,m=m); cone(6,.09,2.9,3.25,"blanc",(1,.95,.80),x,z,r1=.15,m=m); cone(6,.20,3.25,3.42,"blanc",(.24,.28,.28),x,z,m=m); obst.append((x-.14,z-.14,x+.14,z+.14))
for x,z,s in((29.8,1.0,1),(8.0,12.9,-1),(39.4,12.9,-1)):
    for k in range(3): B(x,.42,z-.24+k*.17,x+1.7,.46,z-.10+k*.17,tex="bois",col=(.56,.36,.26))
    zb=z-.30 if s>0 else z+.26
    for k in range(2): B(x,.58+k*.17,zb,x+1.7,.70+k*.17,zb+.04,tex="bois",col=(.56,.36,.26))
    for a in(.12,1.5): B(x+a,0,z-.26,x+a+.07,.44,z+.26,tex="blanc",col=(.26,.28,.28)); B(x+a,.44,zb,x+a+.07,.92,zb+.05,tex="blanc",col=(.26,.28,.28))
    obst.append((x,z-.3,x+1.7,z+.3))
def jardiniere(x,z,l=1.2):
    B(x,0,z,x+l,.42,z+.42,tex="bois",col=(.62,.42,.32),o=True)
    for i in range(int(l*9)): pointe(m,(x+r.uniform(.05,l-.05),.40,z+r.uniform(.06,.36)),(r.uniform(-.1,.1),r.uniform(.18,.40),r.uniform(-.1,.1)),.08,r.choice([(.44,.60,.36),(.52,.68,.40),(.92,.36,.42),(.97,.80,.42),(.94,.90,.95)]),"feuilles")
for x,z in((4.6,.06),(26.9,.06),(37.6,.06),(12.6,13.52),(18.2,13.52),(30.2,13.52),(44.0,13.52)): jardiniere(x,z)
# les étals
def etal(x,z,l,col,quoi):
    p=1.0; B(x,.70,z,x+l,.76,z+p,tex="bois",col=(.72,.50,.36)); boite(x+.02,.16,z+p-.05,x+l-.02,.70,z+p,"tissu",col,m,.8); boite(x+.02,.16,z,x+l-.02,.70,z+.04,"tissu",col,m,.8)
    for a in(x+.03,x+l-.09):
        for b in(z+.02,z+p-.08): boite(a,-.10,b,a+.06,2.42 if b<z+.5 else 2.12,b+.06,"bois",(.56,.38,.30),m)
    n=max(1,round(l))
    for i in range(n):
        a,b=x-.12+(l+.24)*i/n,x-.12+(l+.24)*(i+1)/n
        for zz0,y0,zz1,y1 in((z+p+.40,2.02,z+p*.4,2.52),): m.quad((a,y0,zz0),(b,y0,zz0),(b,y1,zz1),(a,y1,zz1),"store",col); m.quad((b,y1,zz1),(a,y1,zz1),(a,y1-.22,z-.25),(b,y1-.22,z-.25),"store",col); m.quad((b,y0,zz0),(a,y0,zz0),(a,y1,zz1),(b,y1,zz1),"store",tuple(v*.62 for v in col)); m.quad((a,y1,zz1),(b,y1,zz1),(b,y1-.22,z-.25),(a,y1-.22,z-.25),"store",tuple(v*.62 for v in col)); m.quad((a,y0-.16,zz0),(b,y0-.16,zz0),(b,y0,zz0),(a,y0,zz0),"store",tuple(v*.92 for v in col))
    k=max(1,round(l/.62))
    for i in range(k):
        for j in(0,1):
            a=x+.08+(l-.16)*i/k; b=a+(l-.16)/k-.05; c0=z+.06+j*.46; h=.80+.10*(1-j)
            if quoi=="fleurs":
                xx,zz=(a+b)/2,c0+.2; cone(7,.13,h-.04,h+.20,"blanc",r.choice([(.50,.56,.62),(.70,.42,.34),(.44,.54,.48)]),xx,zz,r1=.16,m=m); cf=r.choice([(.92,.34,.42),(.98,.80,.36),(.80,.60,.90),(.98,.92,.94),(.96,.56,.38)])
                for g in range(11): w=r.uniform(0,6.28); d=r.uniform(.02,.14); tx=(xx+d*math.sin(w),h+.18,zz+d*math.cos(w)); l_=(.14*math.sin(w),r.uniform(.14,.32),.14*math.cos(w)); pointe(m,tx,l_,.03,(.42,.60,.36),"blanc"); cone(5,.045,tx[1]+l_[1]-.03,tx[1]+l_[1]+.04,"blanc",cf,tx[0]+l_[0],tx[2]+l_[2],r1=.075,m=m,haut=True)
            elif quoi=="legumes": boite(a,h-.04,c0,b,h+.10,c0+.40,"bois",(.80,.60,.42),m); m.quad((a+.02,h+.105,c0+.38),(b-.02,h+.105,c0+.38),(b-.02,h+.105,c0+.02),(a+.02,h+.105,c0+.02),"fruits",r.choice([(.92,.34,.28),(.98,.62,.24),(.52,.70,.34),(.96,.84,.40),(.62,.40,.62)]))
            else: cone(9,.16,h-.02,h+.10,"blanc",r.choice([(.98,.90,.66),(.96,.82,.48),(.95,.93,.88)]),(a+b)/2,c0+.2,r1=.16,m=m,haut=True); cone(9,.10,h+.10,h+.18,"blanc",r.choice([(.96,.86,.58),(.92,.60,.40),(.97,.95,.90)]),(a+b)/2,c0+.2,r1=.10,m=m,haut=True)
    obst.append((x-.05,z-.05,x+l+.05,z+p+.05))
etal(10.6,5.9,3.4,(.66,.88,.68),"fleurs"); etal(29.2,5.9,2.8,(.98,.88,.62),"fromages"); etal(32.8,5.9,2.8,(.95,.62,.56),"legumes")
for x,z in((14.4,6.2),(28.5,6.4),(36.0,6.1)): B(x,-.10,z,x+.55,.22,z+.42,tex="bois",col=(.78,.58,.42),o=True); B(x+.04,.22,z+.03,x+.52,.50,z+.40,tex="bois",col=(.70,.50,.36))
# ------------------------------------------------ lumière : le soleil vient du côté impair, comme celui des personnages
S=np.array([-.32,.66,.68]); S/=np.linalg.norm(S)
def lum(p,n,c):
    if p[2]<-10: return tuple(min(1,v*1.0) for v in c)
    f=max(0,float(np.dot(n,S))); o=1.
    if p[2]<13.9:
        t=(14-p[2])/S[2]; h=p[1]+S[1]*t; o*=min(1,max(.0,(h-5.7)/.9+.5))
    for x,z in TIL:
        t=(3.35-p[1])/S[1]
        if t>0: d=math.hypot(p[0]+S[0]*t-x,p[2]+S[2]*t-z); o*=1-.62*max(0,1-(d/1.75)**4) if d<1.75 else 1
    for a in((10.6,14.0),(29.2,32.0),(32.8,35.6)):
        t=(2.3-p[1])/S[1]
        if t>0:
            x,z=p[0]+S[0]*t,p[2]+S[2]*t
            if a[0]<x<a[1] and 5.7<z<7.2: o*=.35
    a=np.array([.56,.58,.70])*(.86+.14*n[1])+np.array([.62,.50,.34])*f*o; ao=1.
    if n[1]>.5 and p[1]<.05:
        for q in(p[2],14-p[2]): ao*=.74+.26*min(1,max(0,q)/.7)
        for x0,z0,x1,z1 in obst: e=math.hypot(max(x0-p[0],0,p[0]-x1),max(z0-p[2],0,p[2]-z1)); ao*=.74+.26*min(1,e/.45)
    elif p[1]<.6: ao*=.86+.14*min(1,max(0,p[1])/.5)
    return tuple(min(1,float(x)) for x in np.array(c)*a*ao)
m=decoupe(m,1.75); L=Fichier(); NB=8; tr=[M() for _ in range(NB)]
for t in m.t: tr[int(max(0,min(NB-1,sum(q[0][0] for q in t[:3])/3//6)))].t.append(t)
for i,q in enumerate(tr): L.modele("d%d"%i,q,lum)
ciel=M(); u=uv("blanc",.5,.5); N=16
for i in range(N):
    a,b=2*math.pi*i/N,2*math.pi*(i+1)/N
    for (y0,r0,c0),(y1,r1,c1) in zip([(-4,31,(.98,.88,.76)),(3,31,(.99,.90,.78)),(9,29,(.80,.88,.92)),(17,22,(.52,.74,.92))],[(3,31,(.99,.90,.78)),(9,29,(.80,.88,.92)),(17,22,(.52,.74,.92)),(24,.01,(.40,.64,.90))]):
        P=[(r0*math.sin(a),y0,r0*math.cos(a)),(r0*math.sin(b),y0,r0*math.cos(b)),(r1*math.sin(b),y1,r1*math.cos(b)),(r1*math.sin(a),y1,r1*math.cos(a))]; ciel.t.append([(P[1],u,c0),(P[0],u,c0),(P[3],u,c1)]); ciel.t.append([(P[1],u,c0),(P[3],u,c1),(P[2],u,c1)])
d0=L.n
for t in ciel.t:
    for p,q,c in t: L.som(p,q,(0,1,0),c)
L.tab.append(("ciel",d0,L.n-d0)); 
# version 0.4 : le mur cède comme un rideau. Huit lés de 25 cm, dessinés devant le mur ; et le passage, derrière eux
for i in range(8):
    p=M()
    for j in range(5): y0,y1=.0+j*.5,.5+j*.5; Q=[(-.125,y0,0),(.125,y0,0),(.125,y1,0),(-.125,y1,0)]; u0=(i%4)/4; p.quad(*Q,"brique",BRI,(u0,(j%2)/2,u0+.25,(j%2)/2+.5)); p.quad(Q[1],Q[0],Q[3],Q[2],"brique",tuple(v*.6 for v in BRI),(u0,(j%2)/2,u0+.25,(j%2)/2+.5))
    L.modele("le%d"%i,p,lambda p_,n,c:tuple(min(1,v*(.86+.10*min(1,p_[1]))) for v in c))
p=M()
for j in range(5):
    for i in range(8): c=(.98,.80-.05*abs(i-3.5),.52-.06*abs(i-3.5)); p.quad((-1+i*.25,j*.5,0),(-.75+i*.25,j*.5,0),(-.75+i*.25,j*.5+.5,0),(-1+i*.25,j*.5+.5,0),"blanc",c)
L.modele("passage",p,lambda p_,n,c:c)
L.ecrit(R+"/romfs/lieux/rue.bin"); print("rue",L.n//3,"triangles,",[k//3 for _,_,k in L.tab])
open(R+"/romfs/lieux/rue.txt","w").write("# La rue des Tilleuls. Écrit par outils/rue.py\nnom Rue des Tilleuls\ntaille 48.00 14.00\n"+"".join("mur %.2f %.2f %.2f %.2f\n"%o for o in obst)+"""# objet nom x z rayon regard_x regard_z texte affiché
objet fleuriste 12.30 7.55 1.35 12.30 5.35 Le fleuriste
objet fille 21.50 2.20 1.60 21.50 1.60 La petite fille
objet facteur 40.00 3.00 1.50 40.00 3.00 Le facteur
objet dame 21.70 12.70 1.40 21.70 14.30 La vieille dame
objet marchande 32.40 7.40 1.40 32.40 5.35 La marchande
objet mur 19.30 0.80 1.00 19.30 0.00 Le mur
objet mur 24.00 0.80 1.00 24.00 0.00 Le mur
objet partir 3.20 7.60 1.60 1.50 7.60 Quitter la rue
# plan nom x0 x1, caméra x y z, cible x y z, angle
plan arrivee -1 60 3.20 3.10 9.60 13.00 1.30 4.20 44
plan mur -1 60 21.50 1.70 10.20 21.50 1.80 0.00 42
plan enigme -1 60 17.60 1.90 6.60 22.40 1.40 0.00 42
# point nom x z angle
point angel 6.20 7.60 1.571
point elior 5.10 8.50 1.571
point fleuriste 12.30 5.35 0
point fille 21.50 1.60 0.1
point facteur 40.00 3.00 -1.571
point dame 21.70 14.42 3.142
point marchande 32.40 5.30 0
point main 23.60 0.70 3.142
""")
