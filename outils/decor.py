"""De quoi bâtir une pièce : murs, fenêtre, meubles, lumière calculée par sommet. Repère : z vers le joueur, le mur de devant n'existe pas."""
from maillage import *
from textures import *
BOISF=(.50,.27,.24); BOISC=(.72,.45,.32); CREME=(.96,.90,.82); OR=(.92,.70,.28)
class Piece:
    def __init__(s,lx,lz,h,mur,lambris,plancher,LB=.95):
        s.m=M(); s.obst=[]; s.lx,s.lz,s.h,s.cm,s.cl,s.LB=lx,lz,h,mur,lambris,LB
        for i in range(int(lx)):
            for j in range(int(lz)): s.m.quad((i,0,j+1),(i+1,0,j+1),(i+1,0,j),(i,0,j),"parquet",plancher)
    def B(s,*a,o=False,**k):
        boite(*a,m=s.m,**k)
        if o: s.obst.append((a[0],a[2],a[3],a[5]))
    def pan(s,P,L_,y0,y1,tex,col,pas=1.):
        n=max(1,round(L_/pas)); q=max(1,round((y1-y0)/pas))
        for i in range(n):
            for j in range(q): u0,u1=i*L_/n,(i+1)*L_/n; a,b=y0+(y1-y0)*j/q,y0+(y1-y0)*(j+1)/q; s.m.quad(P(u0,a),P(u1,a),P(u1,b),P(u0,b),tex,col)
    def fond(s,x0,x1,y0,y1):
        if y0<s.LB: s.pan(lambda u,y:(x0+u,y,0),x1-x0,y0,min(y1,s.LB),"panneau",s.cl,.95); s.B(x0,s.LB-.02,0,x1,s.LB+.05,.05,"bois",BOISF)
        if y1>s.LB: s.pan(lambda u,y:(x0+u,y,0),x1-x0,max(y0,s.LB),y1,"papier",s.cm)
    def cotes(s,trous=()):
        for c,P in((0,lambda u,y:(0,y,s.lz-u)),(1,lambda u,y:(s.lx,y,u))):
            s.pan(P,s.lz,0,s.LB,"panneau",s.cl); s.pan(P,s.lz,s.LB,s.h,"papier",s.cm); x0,x1=((0,.05),(s.lx-.05,s.lx))[c]
            for a,b in((s.LB-.02,s.LB+.05),(0,.12),(s.h-.10,s.h)): s.B(x0,a,0,x1,b,s.lz,"bois",BOISF,rep=1.)
        s.B(0,s.h-.10,0,s.lx,s.h,.06,"bois",BOISF,rep=1.)
        x=0
        for a,b in list(trous)+[(s.lx,s.lx)]: s.B(x,0,0,a,.12,.05,"bois",BOISF,rep=1.); x=b
    def fenetre(s,x0,x1,y0,y1,rideau):
        e=.10; m=s.m
        for a in((x0-e,y0-e,0,x0,y1+e,.09),(x1,y0-e,0,x1+e,y1+e,.09),(x0,y1,0,x1,y1+e,.09),(x0-.16,y0-e,0,x1+.16,y0,.20)): boite(*a,"bois",CREME,m)
        xm=(x0+x1)/2; boite(xm-.035,y0,0,xm+.035,y1,.05,"bois",CREME,m); boite(x0,y1-.5,0,x1,y1-.45,.05,"bois",CREME,m); boite(x0-.42,y1+.17,.05,x1+.42,y1+.22,.12,"blanc",OR,m)
        for u0 in(x0-.36,x1-.06):
            for i in range(5): u=u0+i*.084; boite(u,.42,.07+.03*(i%2),u+.088,y1+.17,.15+.03*(i%2),"tissu",tuple(v*(.86 if i%2 else 1) for v in rideau),m)
        d=M(); d.quad((x0-.6,y0-.4,-.35),(x1+.6,y0-.4,-.35),(x1+.6,y1+.3,-.35),(x0-.6,y1+.3,-.35),"dehors"); s.vitres=[(a,b,c,f) for a,b in((x0,xm-.035),(xm+.035,x1)) for c,f in((y0,y1-.5),(y1-.45,y1))]; s.fen=np.array([xm,(y0+y1)/2,.15]); return d
    def soleil(s,L,sol):
        p=M(); r=[]; z=uv("blanc",.5,.5); up=np.array([0,1.,0]); c=(1,.82,.54)
        for x0,x1,y0,y1 in s.vitres:
            Q=[np.array((x,y,0.)) for x,y in((x0,y0),(x1,y0),(x1,y1),(x0,y1))]; G=[q+sol*(q[1]-.02)/-sol[1] for q in Q]
            p.tri(G[2],G[1],G[0],z,z,z,c,up); p.tri(G[3],G[2],G[0],z,z,z,c,up)
            for i,j in((0,1),(1,2),(2,3),(3,0)): r+=[[(Q[i],1),(Q[j],1),(G[j],0)],[(Q[i],1),(G[j],0),(G[i],0)]]
        L.modele("soleil",p); d0=L.n
        for t in r:
            for q,a in t: L.som(q,z,(0,1,0),(1,.88,.66),.13*a)
        L.tab.append(("rayons",d0,L.n-d0))
    def chaise(s,x,z,ry,c,ob=True):
        q=M()
        for a in(-.19,.19):
            for b in(-.18,.18): boite(a-.022,0,b-.022,a+.022,.44 if b>0 else 1.0,b+.022,"bois",BOISF,q)
        boite(-.23,.42,-.22,.23,.49,.22,"tissu",c,q); boite(-.20,.62,-.205,.20,.98,-.165,"tissu",c,q); s.m.add(q,mat(x,0,z,ry))
        if ob: s.obst.append((x-.24,z-.24,x+.24,z+.24))
    def biblio(s,L_,h,nb,pose,motif=((0,1),(0,.62),(.30,1),(0,1),(0,.8))):
        """bibliothèque pleine de livres, construite dos au mur puis placée par la matrice « pose »"""
        q=M(); z1=.36; boite(0,0,.02,.05,h,z1,"bois",BOISF,q); boite(L_-.05,0,.02,L_,h,z1,"bois",BOISF,q); boite(0,0,0,L_,h,.05,"bois",(.36,.18,.18),q)
        for k in range(nb+1):
            y=.08+(h-.13)*k/nb; hh=(h-.13)/nb; boite(0,y-.03,.02,L_,y+.015,z1,"bois",BOISF,q)
            if k<nb:
                v=motif[k%len(motif)]; a=.05+(L_-.1)*v[0]; b=.05+(L_-.1)*v[1]; n=max(1,round((b-a)/.42)); boite(a,y+.015,.06,b,y+hh*.80,z1-.07,"blanc",(.40,.24,.24),q)
                for i in range(n): u0=a+(b-a)*i/n; u1=a+(b-a)*(i+1)/n; q.quad((u0,y+.015,z1-.066),(u1,y+.015,z1-.066),(u1,y+hh*.80,z1-.066),(u0,y+hh*.80,z1-.066),"livres")
        s.m.add(q,pose)
    def lumiere(s,amb,chaud,lampe,cl,force=1.):
        lp=np.array(lampe,float); fe=s.fen
        def f(p,n,c):
            v=fe-p; d=np.linalg.norm(v)+1e-6; l=max(0,np.dot(n,v/d))*.75+.25; a=np.array(amb)+np.array(chaud)*l/(1+(d/2.8)**2)+np.array([.26,.20,.13])*max(0,np.dot(n,np.array([-.2,.75,.63])))
            v=lp-p; d=np.linalg.norm(v)+1e-6; a=a+np.array(cl)*(max(0,np.dot(n,v/d))*.7+.3)/(1+(d/1.5)**2); ao=1.
            for q in(p[0],s.lx-p[0],p[2],p[1]):
                if q>.02: ao*=.80+.20*min(1,q/.55)
            if p[1]<.02 and n[1]>.5:
                for x0,z0,x1,z1 in s.obst: e=math.hypot(max(x0-p[0],0,p[0]-x1),max(z0-p[2],0,p[2]-z1)); ao*=.70+.30*min(1,e/.45)
            return tuple(min(1,float(x)) for x in np.array(c)*a*ao*force)
        return f
