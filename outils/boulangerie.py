#!/usr/bin/env python3
"""Version 0.4 : la boulangerie du 12, en deux versions superposées (propre, brûlée), et les Clients de cendre.
Le jeu dessine les deux et les coupe à la limite de suie (source/rendu.c, coupe). Repère : le mur du fond est z = 0, l'entrée z = 8."""
from cabinet import *
r=random.Random(51); LX=LZ=8.
CROU=[(.86,.58,.32),(.80,.50,.26),(.92,.68,.40)]
def pain(L_=.30,w=.075,c=CROU[0]):
    q=loft([(-L_/2,w*.35,w*.35,0,0),(-L_*.34,w*.85,w*.8,0,0),(0,w,w*.92,0,0),(L_*.34,w*.85,w*.8,0,0),(L_/2,w*.35,w*.35,0,0)],.6,"croute",c); return q
def etagere(m,x0,x1,b):
    L_=x1-x0; z1=.42; bo=BOISC; q=M()
    for x in(0,L_-.06): boite(x,0,.02,x+.06,2.30,z1,"bois",bo,q)
    boite(0,0,0,L_,2.30,.05,"bois",BOISF,q); boite(-.03,2.26,0,L_+.03,2.34,z1+.03,"bois",BOISF,q)
    for k in range(4):
        y=.30+k*.50; g=r.uniform(-.10,.10) if b else 0
        p=M(); boite(-L_/2+.04,-.03,.04,L_/2-.04,.02,z1-.01,"bois",bo,p); q.add(p,mat(L_/2,y,0,0,1,.14*(k%2) if b else .10,g))
        if b:
            for i in range(3): u=r.uniform(.2,L_-.2); cone(5,.07,y+.02,y+.10,"suie",(.5,.45,.45),u,.24,r1=.02,m=q)
            continue
        if k%2==0:
            n=int(L_/.21)
            for i in range(n): p=pain(.34,.08,r.choice(CROU)); q.add(p,mat(.15+i*(L_-.26)/max(1,n-1),y+.10,.24,r.uniform(-.1,.1),1,math.pi/2-.10))
        else:
            n=int(L_/.33)
            for i in range(n): u=.20+i*(L_-.38)/max(1,n-1); p=loft([(0,.12,.12,0,0),(.05,.145,.135,0,0),(.12,.11,.10,0,0),(.15,.04,.04,0,0)],.6,"croute",r.choice(CROU)); q.add(p,mat(u,y+.03,.23))
    m.add(q,mat(x0,0,.02))
def boutique(b):
    """b : la même boutique, trente ans après l'incendie"""
    P=Piece(8,8,3.0,(.97,.88,.74) if not b else (.60,.56,.56),(.56,.72,.66),(1,1,1),1.05); P.m=M(); m=P.m
    for i in range(8):
        for j in range(8): m.quad((i,0,j+1),(i+1,0,j+1),(i+1,0,j),(i,0,j),"carreau",(.98,.94,.90))
    P.fond(0,8,0,3.0); P.cotes()
    for i in range(4):
        for j in range(4): m.quad((i*2,3.0,j*2),(i*2+2,3.0,j*2),(i*2+2,3.0,j*2+2),(i*2,3.0,j*2+2),"enduit",(.92,.88,.82))
    # l'ardoise des prix, au milieu : la limite la coupe en deux
    boite(3.34,1.42,0,4.66,2.42,.05,"bois",BOISF,m); m.quad((3.42,1.50,.055),(4.58,1.50,.055),(4.58,2.34,.055),(3.42,2.34,.055),"ardoise_b" if b else "ardoise",(1,1,1))
    boite(3.30,.0,.0,4.70,.92,.44,"bois",BOISC,m,texs={"av":"panneau"}); boite(3.26,.92,0,4.74,.97,.48,"bois",BOISF,m)
    q=M(); cone(9,.12,0,.05,"blanc",OR,m=q,haut=True,r1=.10); boite(-.02,.05,-.02,.02,.26,.02,"blanc",OR,q); boite(-.20,.24,-.015,.20,.27,.015,"blanc",OR,q)
    for s in(-1,1): cone(8,.09,.12,.15,"blanc",OR,s*.18,0,r1=.10,m=q,haut=True)
    m.add(q,mat(4.0,.97,.24,.3))
    E=[M(),M()]
    for k,(x0,x1) in enumerate(((.35,1.75),(1.88,3.18),(4.82,6.12),(6.25,7.65))): etagere(E[k] if k<2 and not b else m,x0,x1,b)
    # comptoir
    boite(1.20,0,2.62,6.80,.90,3.28,"bois",(.60,.40,.32),m,.9,texs={"av":"panneau"}); boite(1.12,.90,2.54,6.88,.97,3.38,"blanc",(.94,.90,.86) if not b else (.60,.56,.56),m,.9); boite(1.18,0,3.28,6.82,.10,3.31,"bois",BOISF,m)
    for x in(1.75,2.85,5.0,6.1):
        if b: cone(7,.16,.97,1.02,"suie",(.5,.44,.44),x,2.95,r1=.05,m=m); continue
        q=M(); cone(9,.24,0,.10,"bois",(.82,.62,.40),r1=.28,m=q)
        for i in range(5): q.add(pain(.40,.065,r.choice(CROU)),mat(-.14+i*.07,.13+.03*(i%2),0,r.uniform(-.3,.3),1,math.pi/2))
        m.add(q,mat(x,.97,2.95))
    q=M(); boite(-.20,0,-.16,.20,.20,.16,"blanc",(.42,.22,.26),q); boite(-.17,.20,-.14,.17,.34,.02,"blanc",(.50,.28,.32),q); boite(-.12,.23,.021,.12,.31,.03,"blanc",OR,q); m.add(q,mat(4.0,.97,2.92,math.pi if False else 0))
    # tables basses, paniers à baguettes, lampes
    for x in(.62,7.38):
        q=M(); cone(9,.20,0,.62,"bois",(.78,.56,.36),r1=.25,m=q)
        if not b:
            for i in range(9): w=i*.7; q.add(pain(.80,.055,r.choice(CROU)),mat(.11*math.sin(w),.72,.11*math.cos(w),0,1,.10*math.cos(w),-.10*math.sin(w)))
        m.add(q,mat(x,0,4.15) if not b or x<4 else mat(x-.4,.20,4.4,0,1,0,1.45))
    for x in(2.2,5.8): cone(4,.012,2.05,3.0,"blanc",(.24,.20,.22),x,3.0,r1=.012,m=m,base=False); cone(9,.24,1.92,2.10,"blanc",(.86,.42,.36),x,3.0,r1=.06,m=m,base=False); cone(9,.10,1.90,1.96,"blanc",(1,.96,.82) if not b else (.2,.18,.18),x,3.0,r1=.10,m=m)
    if b:                                          # poutres tombées, gravats
        for a,y,z,ry,rz in((5.7,1.05,1.6,.5,.62),(6.9,.75,4.9,1.9,.38),(5.2,.12,6.9,.3,.02),(1.5,.10,6.7,-.5,.02)): q=M(); boite(-1.3,-.07,-.08,1.3,.07,.08,"suie",(.55,.50,.50),q,.8); m.add(q,mat(a,y,z,ry,1,0,rz))
        for i in range(34): x,z=r.uniform(.3,7.7),r.uniform(3.5,7.8); pointe(m,(x,0,z),(r.uniform(-.06,.06),r.uniform(.04,.16),r.uniform(-.06,.06)),r.uniform(.05,.13),(.5,.46,.46),"suie")
    # le mur de l'entrée, vu seulement quand la caméra se retourne
    d=M(); mu=(.97,.88,.74) if not b else (.56,.52,.52)
    def pd(x0,x1,y0,y1,t,c):
        n=max(1,round(x1-x0)); k=max(1,round(y1-y0))
        for i in range(n):
            for j in range(k): a,e=x0+(x1-x0)*i/n,x0+(x1-x0)*(i+1)/n; y,Y=y0+(y1-y0)*j/k,y0+(y1-y0)*(j+1)/k; d.quad((e,y,8),(a,y,8),(a,Y,8),(e,Y,8),t,c)
    pd(0,8,0,.7,"panneau",(.56,.72,.66)); pd(0,.6,.7,3,"papier",mu); pd(2.9,3.4,.7,3,"papier",mu); pd(4.6,5.1,.7,3,"papier",mu); pd(7.4,8,.7,3,"papier",mu); pd(.6,2.9,2.4,3,"papier",mu); pd(3.4,4.6,2.4,3,"papier",mu); pd(5.1,7.4,2.4,3,"papier",mu)
    for x0,x1 in((.6,2.9),(3.4,4.6),(5.1,7.4)):
        pd(x0,x1,.7,2.4,"blanc",(1.6,1.5,1.3) if not b else (.75,.62,.60))
        for a in((x0-.05,x0+.05),((x0+x1)/2-.03,(x0+x1)/2+.03),(x1-.05,x1+.05)): boite(a[0],.7,7.90,a[1],2.4,7.99,"bois",BOISF,d)
        boite(x0-.05,2.36,7.90,x1+.05,2.46,7.99,"bois",BOISF,d); boite(x0-.05,.66,7.86,x1+.05,.74,7.99,"bois",BOISF,d)
    return m,E,d
q0=random.Random(7); BR={}
def lum(b):
    lampes=[np.array((2.2,1.8,3.2)),np.array((5.8,1.8,3.2))]
    def f(p,n,c):
        ao=1.
        for q in(p[0],8-p[0],p[2]):
            if q>.02: ao*=.78+.22*min(1,q/.6)
        if p[1]<.02 and n[1]>.5: e=math.hypot(max(1.2-p[0],0,p[0]-6.8),max(2.6-p[2],0,p[2]-3.3)); ao*=.66+.34*min(1,e/.5)
        if b:
            k=tuple(np.round(p,2)); w=BR.setdefault(k,q0.uniform(.72,1.12)); g=.30*c[0]+.45*c[1]+.25*c[2]; h=.5+.5*max(0,float(np.dot(n,(-.3,.6,.7)))); a=np.array([.40,.34,.36])*w*h*ao; return tuple(min(1,float(x)) for x in (np.array(c)*.35+g*.65)*a)
        a=np.array([.58,.52,.50])+np.array([.24,.19,.12])*max(0,float(np.dot(n,(-.25,.55,.79))))
        for l in lampes: v=l-p; d=np.linalg.norm(v)+1e-6; a=a+np.array([.62,.46,.26])*(max(0,float(np.dot(n,v/d)))*.7+.3)/(1+(d/1.7)**2)
        return tuple(min(1,float(x)) for x in np.array(c)*a*ao)
    return f
L=Fichier()
for b in(0,1):
    m,E,d=boutique(b); f=lum(b); x="b" if b else "p"; L.modele(x,decoupe(m,.95),f); L.modele(x+"dev",decoupe(d,1.2),f)
    if not b:
        for k in(0,1): L.modele("pe%d"%k,decoupe(E[k],.95),f)
L.ecrit(R+"/romfs/lieux/boulangerie.bin"); print("boulangerie",L.n//3,"triangles",[(a,k//3) for a,_,k in L.tab])
open(R+"/romfs/lieux/boulangerie.txt","w").write("""# La boulangerie du 12, rue des Tilleuls. Écrit par outils/boulangerie.py
nom Le 12, rue des Tilleuls
taille 8.00 8.00
mur 0.00 0.00 8.00 3.42
mur 0.36 3.90 0.88 4.40
mur 6.70 4.10 7.90 4.70
# objet nom x z rayon regard_x regard_z texte affiché
objet pain 2.30 3.95 0.75 2.30 3.00 Le pain
objet ardoise_propre 3.45 3.95 0.62 3.75 0.20 L'ardoise, côté propre
objet ardoise_brulee 4.65 3.95 0.62 4.30 0.20 L'ardoise, côté brûlé
objet suie 4.00 5.60 0.70 4.00 5.00 La limite
# plan nom x0 x1, caméra x y z, cible x y z, angle
plan general -1 10 4.00 2.55 11.20 4.00 0.95 3.20 38
plan entree -1 10 4.00 1.70 9.80 4.00 1.05 3.00 40
plan comptoir -1 10 2.90 2.00 5.60 3.90 1.05 1.20 42
plan leve -1 10 6.30 1.50 8.40 3.60 0.80 4.00 40
plan pains -1 10 1.50 1.60 7.60 4.40 0.90 3.90 42
plan fragment -1 10 1.60 1.95 4.55 3.00 0.62 1.60 40
plan main -1 10 1.75 1.42 3.30 2.76 1.18 1.75 32
plan regard -1 10 4.35 1.55 3.95 2.95 1.16 2.60 42
# point nom x z angle
point angel 3.40 7.10 3.142
point elior 4.60 7.30 3.142
""")
# ------------------------------------------------ les Clients de cendre
N,N2=(.17,.15,.18),(.23,.20,.23); BRAISE=(.62,.22,.08)
def crane_c(): return loft([(-.06,.055,.055,0,-.01),(.0,.115,.105,0,0),(.06,.165,.15,0,.01),(.24,.19,.175,0,0),(.40,.17,.155,0,0),(.47,.08,.08,0,0)],.5,"suie",N2)
def client(p,tete,larg,jupe):
    t=loft([(-.10,.185*larg,.14*larg,0,0),(.14,.17*larg,.12*larg,0,0),(.38,.21*larg,.14*larg,0,0),(.52,.19*larg,.11*larg,0,0),(.60,.08,.075,0,0)],.45,"suie",N)
    perso(p,t,N,N2,N,N,N2,tete,tete,larg,e=.013)
    c=loft([(-jupe,.25*larg,.20*larg,0,0),(0,.18*larg,.135*larg,0,0)],.45,"suie",N,bas=False); MOD[p+"pan"]=c.contour(.013)
    for k in list(MOD):
        if k.startswith(p): MOD[k].t=[[a,b,c_,n,BRAISE if col==(.09,.03,.06) else col] for a,b,c_,n,col in MOD[k].t]
h=crane_c(); loft([(.36,.24,.24,0,.01),(.39,.24,.24,0,.01)],.6,"suie",N,m=h); loft([(.38,.17,.165,0,0),(.54,.15,.145,0,0)],.6,"suie",N,m=h); client("ce_",h,1.04,.46)
h=crane_c(); loft([(.34,.06,.05,0,-.17),(.42,.10,.08,0,-.19),(.50,.05,.05,0,-.17)],.55,"suie",N,m=h); loft([(.10,.19,.11,0,-.07),(.30,.205,.16,0,-.03),(.46,.13,.12,0,-.01)],.55,"suie",N,m=h); client("cf_",h,.90,.62)
# objets : le pain qu'on emporte, le fragment
MOD["pain"]=pain(.42,.085,CROU[0]).contour(.008)
q=M()
for s in(1,-1): cone(4,.030,0,.085*s,"blanc",(.86,.92,1.),0,0,rot=.4,m=q,base=False) if s>0 else None
c=M(); cone(4,.030,0,.060,"blanc",(.70,.80,.98),0,0,rot=.4,m=c,base=False); q.add(c,mat(0,0,0,0,1,math.pi)); MOD["fragment"]=q.contour(.004,(.55,.62,.95))
F=Fichier(); [F.modele(k,m) for k,m in MOD.items() if k.startswith(("ce_","cf_"))]; F.modele("pain",MOD["pain"]); F.modele("fragment",MOD["fragment"]); F.ecrit(R+"/romfs/persos/cendre.bin"); print("cendre",F.n//3,"triangles")
