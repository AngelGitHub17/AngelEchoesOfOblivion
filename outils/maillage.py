"""Atlas de textures et maillages. Repris du moteur d'Angel and the Freezing Memory (DidiKaria)."""
import math, random, struct, os
import numpy as np
from PIL import Image, ImageDraw
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AT,CA=512,64                      # atlas 512x512, cases de 64
T={}; atlas=Image.new("RGBA",(AT,AT),(255,255,255,255))
def case(nom,img):
    i=len(T); x,y=(i%8)*CA,(i//8)*CA; assert i<64; atlas.paste(img.resize((CA,CA),Image.LANCZOS) if img.size!=(CA,CA) else img,(x,y)); T[nom]=(x,y)
def uv(t,u,v):
    x,y=T[t]; return ((x+1+u*(CA-2))/AT, 1-(y+1+(1-v)*(CA-2))/AT)
class M:
    def __init__(s): s.t=[]            # triangles : [(p,uv)*3, normale, couleur]
    def tri(s,a,b,c,ua,ub,uc,col,n=None):
        a,b,c=(np.array(q,float) for q in(a,b,c))
        if n is None:
            n=np.cross(b-a,c-a); l=np.linalg.norm(n)
            if l<1e-9: return
            n=n/l
        s.t.append([(a,ua),(b,ub),(c,uc),n,col])
    def quad(s,a,b,c,d,tex="blanc",col=(1,1,1),r=(0,0,1,1)):   # a bas-g, b bas-d, c haut-d, d haut-g
        x0,y0,x1,y1=r; ua,ub,uc,ud=uv(tex,x0,y0),uv(tex,x1,y0),uv(tex,x1,y1),uv(tex,x0,y1)
        s.tri(a,b,c,ua,ub,uc,col); s.tri(a,c,d,ua,uc,ud,col)
    def add(s,o,m=None,teinte=None):
        for a,b,c,n,col in o.t:
            if teinte: col=tuple(col[i]*teinte[i] for i in range(3))
            if m is None: s.t.append([a,b,c,n,col])
            else:
                f=lambda p:(m[:3,:3]@p[0]+m[:3,3],p[1]); A,B,C=f(a),f(b),f(c)
                s.tri(A[0],B[0],C[0],a[1],b[1],c[1],col)
        return s
    def contour(s,e=.018,col=(.09,.03,.06)):
        acc={}
        for a,b,c,n,_ in s.t:
            for p,_u in(a,b,c):
                k=tuple(np.round(p,4)); L=acc.setdefault(k,[])
                if not any(np.dot(n,q)>.98 for q in L): L.append(n)
        def dep(p):
            v=sum(acc[tuple(np.round(p,4))]); l=np.linalg.norm(v); return p+(v/l*e if l>1e-6 else 0)
        u=uv("blanc",.5,.5)
        for a,b,c,n,_ in list(s.t): s.t.append([(dep(a[0]),u),(dep(c[0]),u),(dep(b[0]),u),np.array([0.,1,0]),col])
        return s
def loft(anneaux,ch=.3,tex="blanc",col=(1,1,1),face=None,bas=True,haut=True,m=None):
    """anneaux : (y, demi-largeur, demi-profondeur, cx, cz[, couleur]) — section carrée aux coins coupés"""
    m=m or M(); P=[]
    for a in anneaux:
        y,w,d,cx,cz=a[:5]; k=min(w,d)*ch
        P.append([(cx-w+k,y,cz+d),(cx+w-k,y,cz+d),(cx+w,y,cz+d-k),(cx+w,y,cz-d+k),(cx+w-k,y,cz-d),(cx-w+k,y,cz-d),(cx-w,y,cz-d+k),(cx-w,y,cz+d-k)])
    for i in range(len(P)-1):
        c=anneaux[i][5] if len(anneaux[i])>5 else col; v0=i/(len(P)-1); v1=(i+1)/(len(P)-1)
        for j in range(8):
            a,b=P[i][j],P[i][(j+1)%8]; c2,d2=P[i+1][(j+1)%8],P[i+1][j]
            if face and j in(7,0,1):
                H=anneaux[-1][0]-anneaux[0][0]; mw=max(q[1] for q in anneaux); U=lambda p:uv(face,.5+(p[0]-anneaux[0][3])/(2*mw)*.98,min(1,max(0,(p[1]-anneaux[0][0])/H)))
                m.tri(a,b,c2,U(a),U(b),U(c2),(1,1,1)); m.tri(a,c2,d2,U(a),U(c2),U(d2),(1,1,1)); continue
            m.quad(a,b,c2,d2,tex,c,(0,v0,1 if j%2==0 else .3,v1))
    cb=anneaux[0][5] if len(anneaux[0])>5 else col; ct=anneaux[-1][5] if len(anneaux[-1])>5 else col; z=uv("blanc",.5,.5)
    if bas:
        for j in range(1,7): m.tri(P[0][0],P[0][j+1],P[0][j],z,z,z,cb)
    if haut:
        for j in range(1,7): m.tri(P[-1][0],P[-1][j],P[-1][j+1],z,z,z,ct)
    return m
def cone(n,r,y0,y1,tex,col,cx=0,cz=0,rot=0,r1=0,m=None,base=True,haut=False):
    m=m or M(); p=[(cx+r*math.sin(rot+2*math.pi*i/n),y0,cz+r*math.cos(rot+2*math.pi*i/n)) for i in range(n)]
    q=[(cx+r1*math.sin(rot+2*math.pi*i/n),y1,cz+r1*math.cos(rot+2*math.pi*i/n)) for i in range(n)]
    for i in range(n):
        k=(i+1)%n
        if r1>0: m.quad(p[i],p[k],q[k],q[i],tex,col)
        else: m.tri(p[i],p[k],(cx,y1,cz),uv(tex,0,0),uv(tex,1,0),uv(tex,.5,1),col)
    for i in range(1,n-1):
        if base: m.tri(p[0],p[i+1],p[i],*[uv("blanc",.5,.5)]*3,col)
        if haut and r1>0: m.tri(q[0],q[i],q[i+1],*[uv("blanc",.5,.5)]*3,col)
    return m
def pointe(m,base,dirv,larg,col,tex="cheveux"):
    b=np.array(base,float); d=np.array(dirv,float); u=np.cross(d,(0,1,0))
    if np.linalg.norm(u)<1e-3: u=np.array([1.,0,0])
    u=u/np.linalg.norm(u)*larg; v=np.cross(u,d); v=v/np.linalg.norm(v)*larg*.7; t=b+d; P=[b+u,b+v,b-u,b-v]
    for i in range(4):
        A,B=P[i],P[(i+1)%4]; n=np.cross(B-A,t-A)
        if np.dot(n,(A+B)/2-b)<0: A,B=B,A
        m.tri(A,B,t,uv(tex,0,0),uv(tex,1,0),uv(tex,.5,1),col)
def boite(x0,y0,z0,x1,y1,z1,tex="blanc",col=(1,1,1),m=None,rep=0,texs=None,bas=False):
    m=m or M(); tx=lambda k:(texs or {}).get(k,tex)
    def face(o,ux,vy,L_,H,t):
        nx=max(1,round(L_/rep)) if rep else 1; ny=max(1,round(H/rep)) if rep else 1; o,ux,vy=(np.array(q,float) for q in(o,ux,vy))
        for i in range(nx):
            for j in range(ny): a=o+ux*(i/nx)+vy*(j/ny); m.quad(a,a+ux/nx,a+ux/nx+vy/ny,a+vy/ny,t,col)
    X,Y,Z=x1-x0,y1-y0,z1-z0
    face((x0,y0,z1),(X,0,0),(0,Y,0.),X,Y,tx("av")); face((x1,y0,z0),(-X,0,0),(0,Y,0.),X,Y,tx("ar"))
    face((x1,y0,z1),(0,0,-Z),(0,Y,0.),Z,Y,tx("d")); face((x0,y0,z0),(0,0,Z),(0,Y,0.),Z,Y,tx("g")); face((x0,y1,z1),(X,0,0),(0,0,-Z),X,Z,tx("h"))
    if bas: face((x0,y0,z0),(X,0,0),(0,0,Z),X,Z,tx("b"))
    return m
def mat(x=0,y=0,z=0,ry=0,s=1,rx=0,rz=0):
    c,k=math.cos(ry),math.sin(ry); A=np.eye(4); A[:3,:3]=np.array([[c,0,k],[0,1,0],[-k,0,c]])
    c,k=math.cos(rx),math.sin(rx); A[:3,:3]=A[:3,:3]@np.array([[1,0,0],[0,c,-k],[0,k,c]])
    c,k=math.cos(rz),math.sin(rz); A[:3,:3]=A[:3,:3]@np.array([[c,-k,0],[k,c,0],[0,0,1]])*s; A[:3,3]=(x,y,z); return A
class Fichier:
    """tampon de sommets de 36 octets : position, texture, normale, couleur"""
    def __init__(s): s.b=bytearray(); s.n=0; s.tab=[]
    def som(s,p,u,n,c,a=1): s.n+=1; s.b.extend(struct.pack("<8f4B",*map(float,p),*map(float,u),*map(float,n),*[max(0,min(255,int(x*255))) for x in c],int(a*255)))
    def modele(s,nom,m,lum=None):
        d=s.n
        for t in m.t:
            for p,u in t[:3]: s.som(p,u,t[3],t[4] if lum is None else lum(p,t[3],t[4]))
        s.tab.append((nom,d,s.n-d))
    def ecrit(s,chemin):
        with open(chemin,"wb") as f:
            f.write(struct.pack("<II",len(s.tab),s.n))
            for n,d,k in s.tab: assert len(n)<16,n; f.write(struct.pack("<16sII",n.encode(),d,k))
            f.write(s.b)
def decoupe(m,L_):
    """coupe les grands triangles pour que la lumière calculée par sommet soit douce"""
    o=M(); pile=list(m.t)
    while pile:
        a,b,c,n,col=pile.pop(); e=[np.linalg.norm(a[0]-b[0]),np.linalg.norm(b[0]-c[0]),np.linalg.norm(c[0]-a[0])]; k=int(np.argmax(e))
        if e[k]<=L_: o.t.append([a,b,c,n,col]); continue
        q=[a,b,c]; A,B,C=q[k],q[(k+1)%3],q[(k+2)%3]; I=((A[0]+B[0])/2,tuple((A[1][i]+B[1][i])/2 for i in(0,1))); pile+= [[A,I,C,n,col],[I,B,C,n,col]]
    return o
