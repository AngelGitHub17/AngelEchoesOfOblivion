"""La photographie de Paul : les personnages du jeu, posés devant la boulangerie et dessinés ici par un petit moteur de rendu."""
from personnages import *
from PIL import ImageFont
W,Hh=768,512; K=2
def corps(p,taille,x,z,a,pose):
    """même assemblage que source/perso.c"""
    o=M(); D_=lambda n,m: o.add(MOD[p+n],m)
    b=mat(x,0,z,a,taille); h=b@mat(0,.92,0); t=h@mat(0,0,0,pose.get("ty",0),1,pose.get("tx",.02),pose.get("tz",0)); D_("torse",t); D_("tete",t@mat(0,.58,0,pose.get("hy",0),1,pose.get("hx",-.05),pose.get("hz",0))); D_("pan",h)
    for i,s in((0,1),(1,-1)):
        m=h@mat(s*.095,0,0); D_("cuisse",m); D_("tibia",m@mat(0,-.44,0))
        m=t@mat(s*(.21 if p!="p_" else .25),.49,0,0,1,-pose["ap"][i],s*pose["ar"][i]); D_("bras",m); D_("avant",m@mat(0,-.28,0,0,1,-pose["ae"][i]))
    return o
def rendu(tris,oeil,cible,ang,fond):
    w,h=W*K,Hh*K; im=np.array(fond.resize((w,h)).convert("RGB")).astype(np.float32)/255; zb=np.full((h,w),1e9,np.float32); e=np.array(oeil,float); f=np.array(cible,float)-e; f/=np.linalg.norm(f); r=np.cross(f,(0,1,0)); r/=np.linalg.norm(r); u=np.cross(r,f); g=(h/2)/math.tan(math.radians(ang)/2); so=np.array([-.45,.72,.53]); so/=np.linalg.norm(so)
    for tx,(a,b,c,n,col) in tris:
        P=np.array([a[0],b[0],c[0]])-e; X,Y,Z=P@r,P@u,P@f
        if Z.min()<.1: continue
        x=w/2+g*X/Z; y=h/2-g*Y/Z; ar=(x[1]-x[0])*(y[2]-y[0])-(x[2]-x[0])*(y[1]-y[0])
        if ar>=-1e-6: continue
        x0,x1=max(0,int(x.min())),min(w-1,int(x.max())+1); y0,y1=max(0,int(y.min())),min(h-1,int(y.max())+1)
        if x0>x1 or y0>y1: continue
        yy,xx=np.mgrid[y0:y1+1,x0:x1+1]; xx=xx+.5; yy=yy+.5
        w1=((xx-x[0])*(y[2]-y[0])-(x[2]-x[0])*(yy-y[0]))/ar; w2=((x[1]-x[0])*(yy-y[0])-(xx-x[0])*(y[1]-y[0]))/ar; w0=1-w1-w2; iz=w0/Z[0]+w1/Z[1]+w2/Z[2]; d=1/np.maximum(iz,1e-9); s=zb[y0:y1+1,x0:x1+1]; ok=(w0>=0)&(w1>=0)&(w2>=0)&(d<s)
        if not ok.any(): continue
        U=[(w0*a[1][i]/Z[0]+w1*b[1][i]/Z[1]+w2*c[1][i]/Z[2])*d for i in(0,1)]; q=tx[np.clip(((1-U[1])*tx.shape[0]).astype(int),0,tx.shape[0]-1),np.clip((U[0]*tx.shape[1]).astype(int),0,tx.shape[1]-1)]
        l=.62+.44*max(0,float(np.dot(n,so))); C=np.clip(q*np.array(col)*l*np.array([1.04,1,.94]),0,1); s[ok]=d[ok]; im[y0:y1+1,x0:x1+1][ok]=C[ok]
    return Image.fromarray((im*255).astype('uint8')).resize((W,Hh),Image.LANCZOS)
A_=np.array(atlas.convert("RGB")).astype(np.float32)/255; sc=M()
# la façade : 12, rue des Tilleuls
PIER=(.80,.72,.64); VER=(.22,.40,.36); VER2=(.17,.32,.29)
sc.quad((-6,0,4),(6,0,4),(6,0,0),(-6,0,0),"faience",(.70,.66,.62)); sc.quad((-6,0,0),(6,0,0),(6,5,0),(-6,5,0),"papier",PIER)
boite(-2.75,0,.0,2.75,.62,.12,"panneau",VER,sc,.62); boite(-2.75,2.35,0,2.75,2.95,.16,"bois",VER,sc); boite(-2.80,2.95,0,2.80,3.05,.28,"bois",VER2,sc)
for x in(-2.75,-.62,.52,2.60): boite(x,0,0,x+.15,2.40,.15,"bois",VER2,sc)
boite(-2.6,.60,.02,-.62,.66,.24,"bois",(.66,.44,.30),sc); boite(.67,.60,.02,2.6,.66,.24,"bois",(.66,.44,.30),sc)
for x0,x1 in((-2.6,-.62),(.67,2.6)): sc.quad((x0,.62,.03),(x1,.62,.03),(x1,2.35,.03),(x0,2.35,.03),"blanc",(.40,.34,.30)); boite(x0,1.42,.02,x1,1.45,.16,"bois",(.66,.44,.30),sc)
rr=random.Random(4)
for y in(.66,1.45):
    for i in range(9):
        for x0 in(-2.5,.78): x=x0+i*.20; q=M(); L_=rr.choice([.09,.12,.15]); loft([(0,L_*.8,.05,0,0),(.05,L_,.07,0,0),(.10,L_*.7,.045,0,0)],.6,"tissu",rr.choice([(.86,.60,.32),(.78,.50,.26),(.92,.70,.42)]),m=q); sc.add(q,mat(x,y,.13))
sc.quad((-.47,0,.04),(.52,0,.04),(.52,2.35,.04),(-.47,2.35,.04),"blanc",(.30,.24,.22)); boite(-.47,0,.03,-.37,2.3,.09,"bois",(.60,.36,.28),sc); boite(.42,0,.03,.52,2.3,.09,"bois",(.60,.36,.28),sc); boite(-.47,.02,.03,.52,.7,.08,"panneau",(.60,.36,.28),sc)
boite(-2.9,3.35,0,-1.7,4.7,.05,"panneau",(.46,.54,.60),sc); boite(1.7,3.35,0,2.9,4.7,.05,"panneau",(.46,.54,.60),sc)
f=lambda n,s: ImageFont.truetype(f"{R}/gfx/{n}.ttf",s); en=Image.new("RGB",(1024,112),(56,102,92)); d=ImageDraw.Draw(en); d.rectangle((8,8,1015,103),outline=(226,190,116),width=4); d.text((512,58),"BOULANGERIE MARCHAL",font=f("cinzel",66),fill=(250,226,160),anchor="mm")
nu=Image.new("RGB",(128,128),(38,60,120)); d=ImageDraw.Draw(nu); d.rectangle((6,6,121,121),outline=(245,245,245),width=5); d.text((64,66),"12",font=f("cinzel",78),fill=(250,250,250),anchor="mm")
pl=[]
def plaque(im,x0,y0,x1,y1,z):
    q=M(); a,b,c,e=(x0,y0,z),(x1,y0,z),(x1,y1,z),(x0,y1,z); q.tri(a,b,c,(0,0),(1,0),(1,1),(1,1,1)); q.tri(a,c,e,(0,0),(1,1),(0,1),(1,1,1)); t=np.array(im).astype(np.float32)/255; pl.extend((t,x) for x in q.t)
plaque(en,-2.55,2.38,2.55,2.92,.165); plaque(nu,.62,2.02,.90,2.30,.165)
# la mère au milieu, Hélène à gauche, Paul à droite. Le soir, sa place est vide.
import sys; SOIR="soir" in sys.argv
sc.add(corps("g_",.80,.02,.95,0,dict(ap=(.50,.45),ar=(.16,.16),ae=(1.35,1.40),hz=.02))); sc.add(corps("h_",.86,-.74,1.00,.22,dict(ap=(.10,.05),ar=(.62,.14),ae=(.35,.25),hz=-.10,hy=-.1))); SOIR or sc.add(corps("p_",.93,.82,.98,-.20,dict(ap=(.05,.12),ar=(.12,.58),ae=(.25,.35),hz=.08,hy=.1)))
ciel=Image.new("RGB",(8,8),(180,206,226)); im=rendu([(A_,x) for x in sc.t]+pl,(.05,1.62,6.1),(.04,1.42,0),34,ciel)
# tirage : bord blanc, couleurs un peu passées, grain
a=np.array(im).astype(np.float32); yy,xx=np.mgrid[0:Hh,0:W]; v=1-.22*np.clip(np.hypot((xx-W/2)/(W/2),(yy-Hh/2)/(Hh/2))-.55,0,1); a=(a*.90+np.array([26,18,10]))*v[...,None]+np.random.RandomState(3).normal(0,2.4,(Hh,W,1)); im=Image.fromarray(np.clip(a,0,255).astype('uint8')); o=Image.new("RGB",(W,Hh),(246,241,230)); o.paste(im.resize((W-44,Hh-52),Image.LANCZOS),(22,20)); o.save(R+("/gfx/photo_soir.png" if SOIR else "/gfx/photo.png")); print("photo dessinée")
