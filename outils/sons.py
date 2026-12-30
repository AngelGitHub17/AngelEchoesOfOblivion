#!/usr/bin/env python3
"""Musiques et bruitages originaux, synthétisés de zéro. PCM16, 22050 Hz."""
import numpy as np, os
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); F=22050; rng=np.random.RandomState(3)
def f(n): return 440*2**((n-69)/12)
def boucle(L,evts,rev=2.6,mix=.28):
    N=int(L*F); b=np.zeros((2,N))
    for t,s,pan in evts:
        i=(int(t*F)+np.arange(len(s)))%N; np.add.at(b[0],i,s*np.sqrt(1-pan)); np.add.at(b[1],i,s*np.sqrt(pan))
    n=int(rev*F); out=[]
    for c in b:
        ir=rng.randn(n)*np.exp(-np.arange(n)/F*3.2/rev*2); ir=np.convolve(ir,np.ones(6)/6,'same'); ir/=np.sqrt((ir**2).sum())
        w=np.fft.irfft(np.fft.rfft(c)*np.fft.rfft(ir,N),N); out.append(c*(1-mix)+w*mix)
    return np.array(out)
def ecrit(nom,b,niv=.85):
    b=b/np.abs(b).max()*niv; (b.T*32767).astype('<i2').tofile(f"{R}/romfs/{nom}.raw")
def piano(n,d,v):
    d2=min(5,d+2.2); t=np.arange(int(d2*F))/F; fr=f(n); s=np.zeros_like(t)
    for k in range(1,12):
        fk=fr*k*np.sqrt(1+.0004*k*k)
        if fk>9500: break
        s+=np.sin(2*np.pi*fk*t+k)*(v**(.35*k))/k**1.15*np.exp(-t*(.55+.33*k)*(fr/220)**.45)
    e=np.minimum(1,t/.004)*np.where(t>d,np.exp(-(t-d)*3.5),1); m=int(.02*F); s[:m]+=rng.randn(m)*.03*v*np.linspace(1,0,m)
    return s*e*v
def cordes(n,d,v,att=.9):
    t=np.arange(int((d+1.2)*F))/F; s=np.zeros_like(t)
    for det in(-.12,.02,.13):
        fr=f(n+det*.5); vib=.0035*np.sin(2*np.pi*(5.1+det)*t)/5.1*fr
        for k in range(1,9):
            if fr*k>7000: break
            s+=np.sin(2*np.pi*(fr*k*t+vib*k)+k*det*9)/k**1.5
    return s*np.minimum(1,t/att)*np.where(t>d,np.maximum(0,1-(t-d)/1.2),1)*v
# --- « Onze pas » : le matin, fa majeur, piano seul puis cordes discrètes (composition originale)
def morceau(nom,bpm,prog,mel,gauche,cordes_des,oct=0,niv=.8,rev=3.0):
    q=60/bpm; ev=[]
    for m,(b,ac) in enumerate(prog):
        t0=m*4*q
        for k,n in gauche(b,ac): ev.append((t0+k*q+rng.uniform(0,.012),piano(n,q*(2.6 if k==0 else 1.0),.34 if k else .46),.36+.04*(k%3)))
        if m>=cordes_des:
            for n in [b+12]+ac: ev.append((t0,cordes(n,4*q,.016),.6 if n>58 else .4))
    t=0
    for n,d in mel:
        if n: ev.append((t*q+rng.uniform(0,.014),piano(n+oct,d*q,.60),.56))
        t+=d
    assert abs(t-4*len(prog))<1e-6,(nom,t,4*len(prog)); ecrit(nom,boucle(len(prog)*4*q,ev,rev,.30),niv)
P1=[(41,[57,60,64]),(38,[57,60,65]),(43,[58,62,65]),(36,[58,60,64]),(45,[57,60,64]),(38,[57,60,65]),(43,[58,62,65]),(36,[55,60,64])]
P2=[(46,[58,62,65]),(45,[57,60,65]),(43,[58,62,65]),(41,[57,60,65]),(46,[58,62,67]),(45,[57,61,64]),(38,[57,62,65]),(36,[58,60,64])]
M1=[(0,1),(72,1),(77,1),(76,1),(74,2.5),(72,.5),(69,1),(70,1),(74,1),(77,1),(79,1),(76,3),(0,1),
    (0,1),(72,1),(76,1),(79,1),(77,2.5),(76,.5),(74,1),(74,1),(72,1),(70,1),(69,1),(67,3),(0,1)]
M2=[(82,1.5),(81,.5),(77,1),(74,1),(81,1.5),(79,.5),(77,2),(79,1.5),(77,.5),(74,1),(70,1),(72,3),(0,1),
    (74,1),(77,1),(82,1),(81,1),(79,1.5),(76,.5),(73,2),(77,1.5),(76,.5),(74,2),(72,2),(0,2)]
g=lambda b,ac:[(0,b),(1,ac[0]),(1.5,ac[1]),(2,ac[2]),(3,ac[1])]
morceau("matin",80,P1+P2+P1,M1+M2+M1,g,8)
# --- titre : le même thème, plus lent, en ré mineur ; il s'interrompt au milieu des phrases, comme un souvenir
Q=[(38,[57,62,65]),(34,[58,62,65]),(41,[57,60,65]),(36,[55,60,64]),(43,[58,62,67]),(38,[57,62,65]),(33,[57,61,64]),(33,[55,61,64])]
N=[(0,1),(69,1),(74,1),(73,1),(70,3),(0,1),(0,1),(72,1),(77,1),(76,1),(74,3),(0,1),(0,1),(70,1),(74,1),(79,1),(77,2),(74,2),(76,4),(0,4)]
morceau("titre",62,Q+Q,N+N,lambda b,ac:[(0,b),(2,ac[0]),(2.5,ac[1]),(3,ac[2])],0,rev=3.6)
# --- bruitages (mono)
def T_(d): return np.arange(int(d*F))/F
def sfx(nom,s,v=.9): s=s/np.abs(s).max()*v; (np.append(s*np.minimum(1,np.arange(len(s))[::-1]/60),0)*32767).astype('<i2').tofile(f"{R}/romfs/{nom}.raw")
def filtre(s,a): 
    o=np.zeros_like(s); y=0.
    for i,x in enumerate(s): y+=a[i]*(x-y); o[i]=y
    return o
t=T_(.05); sfx("s_bip",np.sin(2*np.pi*520*t)*np.exp(-t*60),.3)
t=T_(.5); sfx("s_valide",sum(np.sin(2*np.pi*f(n)*t)*np.exp(-np.maximum(0,t-i*.06)*9)*(t>i*.06) for i,n in enumerate((77,84))),.5)
t=T_(.22); sfx("s_page",filtre(rng.randn(len(t)),.35+.4*np.sin(np.pi*t/.22))*np.sin(np.pi*t/.22)**1.5,.4)
t=T_(.14); sfx("s_pas",filtre(rng.randn(len(t)),.16+0*t)*np.exp(-t*34)+.8*np.sin(2*np.pi*(120*t-200*t*t))*np.exp(-t*38),.5)
t=T_(1.4); sfx("s_forme",sum(np.sin(2*np.pi*f(n)*t)*np.exp(-np.maximum(0,t-i*.07)*3.4)*(t>i*.07) for i,n in enumerate((65,69,72,77,81,84,89)))+filtre(rng.randn(len(t)),.05+.3*t/1.4)*np.sin(np.pi*t/1.4)*.9,.6)
t=T_(.3); sfx("s_tasse",sum(a*np.sin(2*np.pi*h*t)*np.exp(-t*d) for h,a,d in((2350,.7,22),(3720,.5,30),(5200,.25,40)))+np.sin(2*np.pi*180*t)*np.exp(-t*50),.5)
t=T_(.7); sfx("s_porte",np.sin(2*np.pi*(95*t-40*t*t))*np.exp(-t*14)+filtre(rng.randn(len(t)),.2+0*t)*np.exp(-t*20)+.35*np.sin(2*np.pi*(420*t+140*t*t))*np.exp(-((t-.35)/.12)**2)*np.sin(2*np.pi*31*t),.7)
# --- version 0.2. Toujours ajouter à la fin : l'ordre des tirages au hasard fixe les fichiers déjà publiés.
PAS=[7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767]
def vers_ima(nom):
    """musique 4 fois plus petite : IMA ADPCM, un octet = 4 bits à gauche + 4 bits à droite. Le .raw est retiré."""
    import os
    p=f"{R}/romfs/{nom}.raw"; a=np.fromfile(p,"<i2").reshape(-1,2); out=np.zeros(len(a),np.uint8)
    for c in(0,1):
        pr=ix=0; L=[]
        for x in a[:,c].tolist():
            s=PAS[ix]; d=x-pr; n=0
            if d<0: n=8; d=-d
            if d>=s: n|=4; d-=s
            if d>=s>>1: n|=2; d-=s>>1
            if d>=s>>2: n|=1
            e=s>>3
            if n&1: e+=s>>2
            if n&2: e+=s>>1
            if n&4: e+=s
            pr=max(-32768,min(32767,pr-e if n&8 else pr+e)); ix=max(0,min(88,ix+(-1,-1,-1,-1,2,4,6,8)[n&7])); L.append(n)
        out|=np.array(L,np.uint8)<<(4*c)
    out.tofile(f"{R}/romfs/{nom}.ima"); os.remove(p)
# « Lequel de nous deux » : ré mineur, piano et cordes graves, une question qui ne se résout jamais
Q1=[(38,[57,62,65]),(38,[57,60,65]),(34,[58,62,65]),(33,[57,61,64]),(43,[58,62,67]),(41,[57,60,65]),(40,[55,58,62]),(33,[55,61,64])]
Q2=[(34,[58,62,65]),(36,[58,60,64]),(41,[57,60,65]),(38,[57,62,65]),(43,[58,62,65]),(40,[58,60,67]),(45,[57,62,64]),(45,[55,61,64])]
O1=[(0,1),(69,.5),(70,.5),(69,2),(0,1),(65,.5),(67,.5),(65,2),(0,1),(62,.5),(65,.5),(70,2),(69,3),(0,1),(0,1),(70,.5),(72,.5),(70,2),(0,1),(69,.5),(70,.5),(69,2),(67,1.5),(65,.5),(64,2),(61,3),(0,1)]
O2=[(74,1.5),(72,.5),(70,2),(72,1.5),(70,.5),(67,2),(69,1.5),(67,.5),(65,2),(69,3),(0,1),(70,1),(69,1),(67,2),(72,1),(70,1),(67,2),(69,1.5),(65,.5),(62,2),(64,3),(0,1)]
morceau("affaire",72,Q1+Q2,O1+O2,lambda b,ac:[(0,b),(1.5,ac[0]),(2,ac[1]),(2.5,ac[2]),(3.5,ac[1])],4); vers_ima("affaire")
t=T_(1.9); sfx("s_tel",sum(np.where((t>i*.16)&(t<i*.16+.09),np.sin(2*np.pi*fa*t)+np.sin(2*np.pi*fb*t),0)*.35 for i,(fa,fb) in enumerate(((697,1209),(770,1336),(852,1477),(697,1336),(941,1336))))+np.where(t>1.05,np.sin(2*np.pi*440*t),0)*.5*np.clip((t-1.05)*30,0,1)*np.clip((1.85-t)*30,0,1),.4)

# --- version 0.3 : « Jour de marché », valse en sol majeur, piano ; deux mesures reviennent toujours, un peu différentes
def valse(nom,bpm,prog,mel,niv=.8):
    q=60/bpm; ev=[]
    for k,(b,ac) in enumerate(prog):
        t0=k*3*q; ev.append((t0+rng.uniform(0,.01),piano(b,q*1.6,.42),.34))
        for j in(1,2):
            for n in ac: ev.append((t0+j*q+rng.uniform(0,.014),piano(n,q*.6,.22),.42+.03*(n%4)))
        if k>=8 and k%2==0: ev.append((t0,cordes(b+12,6*q,.014),.6)); ev.append((t0,cordes(ac[1],6*q,.012),.4))
    t=0
    for n,d in mel:
        if n: ev.append((t*q+rng.uniform(0,.014),piano(n,d*q,.56),.58))
        t+=d
    assert abs(t-3*len(prog))<1e-6,(t,3*len(prog)); ecrit(nom,boucle(len(prog)*3*q,ev,2.4,.26),niv); vers_ima(nom)
V1=[(43,[59,62,67]),(50,[60,62,66]),(43,[59,62,67]),(48,[60,64,67]),(45,[60,64,69]),(50,[60,62,66]),(43,[59,62,67]),(50,[60,62,66])]
V2=[(48,[60,64,67]),(47,[59,62,67]),(45,[60,64,69]),(50,[60,62,66]),(52,[59,64,67]),(45,[61,64,67]),(50,[60,62,66]),(50,[60,62,66])]
W1=[(74,1),(79,1),(78,.5),(79,.5),(81,2),(78,1),(74,1),(71,1),(74,1),(76,3),(72,1),(76,1),(81,1),(78,1.5),(76,.5),(74,1),(71,2),(74,.5),(74,.5),(74,3)]
W2=[(76,1),(79,1),(84,1),(83,2),(79,1),(81,1.5),(79,.5),(76,1),(78,3),(83,1.5),(81,.5),(79,1),(76,1),(79,1),(73,1),(74,2),(72,1),(69,2),(0,1)]
valse("tilleuls",132,V1+V2+V1,W1+W2+W1)
t=T_(1.1); sfx("s_velo",sum(a*np.sin(2*np.pi*h*t)*(np.exp(-t*7)+np.where(t>.22,np.exp(-(t-.22)*5),0)) for h,a in((2093,.6),(3136,.35),(4410,.2),(5300,.1))),.4)
t=T_(1.8); sfx("s_resout",sum(np.sin(2*np.pi*f(n)*t)*np.exp(-np.maximum(0,t-i*.09)*2.6)*(t>i*.09) for i,n in enumerate((67,71,74,79,83)))+.4*filtre(rng.randn(len(t)),.04+.2*np.exp(-t*2))*np.exp(-t*2),.55)
t=T_(.12); sfx("s_corde",filtre(rng.randn(len(t)),.28+0*t)*np.sin(np.pi*np.minimum(1,t/.1))**2,.32)

# --- version 0.4 : « Le 12 », une boîte à musique qui saute une note ; puis « Chacun son tour », le combat
def boite_m(n,d,v): t=np.arange(int(2.2*F))/F; fr=f(n); return v*sum(a*np.sin(2*np.pi*fr*k*t)*np.exp(-t*(1.6+k*1.1)) for k,a in((1,1),(2.76,.30),(5.4,.12)) if fr*k<9500)*np.minimum(1,t/.002)
def fournil():
    q=60/66; ev=[]; H=[(41,[65,69,72]),(38,[65,69,74]),(43,[62,67,70]),(36,[64,67,70]),(41,[65,69,72]),(37,[64,67,73]),(38,[65,69,74]),(33,[61,64,69])]
    for m,(b,ac) in enumerate(H*2):
        t0=m*4*q; ev.append((t0,cordes(b,4*q,.030,1.6),.35)); ev.append((t0,cordes(b+(7 if m%4!=3 else 6),4*q,.014,1.8),.65))
        for i,k in enumerate((0,1,2,1,2,1)):
            if m>=8 and i==(m*5)%6: continue                                   # la note qui manque
            ev.append((t0+i*q*.5+(q if i>3 else 0)*.5,boite_m(ac[k]+12,1,.10),.35+.1*k))
    t=0
    for n,d in [(0,1),(84,1),(89,1),(88,1),(86,3),(0,1),(0,1),(82,1),(86,1),(89,1),(88,3),(0,1),(0,1),(84,1),(89,1),(88,1),(85,3),(0,1),(86,2),(81,2),(85,4)]*2:
        if n: ev.append((t*q,boite_m(n,1,.20),.55))
        t+=d
    ecrit("fournil",boucle(64*q,ev,3.4,.42),.66); vers_ima("fournil")
fournil()
def coup_(d,f0,f1,v): t=np.arange(int(d*F))/F; return v*np.sin(2*np.pi*(f1*t+(f0-f1)/18*(1-np.exp(-18*t))))*np.exp(-t*9)
def souffle_(d,v,a): t=np.arange(int(d*F))/F; s=rng.randn(len(t)); s=s-np.convolve(s,np.ones(a)/a,'same'); return v*s*np.exp(-t*26)
def cendre():
    q=60/144; ev=[]; H1=[(38,[62,65,69]),(38,[62,65,70]),(34,[62,65,70]),(36,[60,64,67]),(38,[62,65,69]),(41,[60,65,69]),(43,[62,67,70]),(45,[61,64,69])]; H2=[(46,[62,65,70]),(45,[60,65,69]),(43,[58,62,67]),(41,[60,65,69]),(40,[58,62,67]),(45,[61,64,67]),(38,[62,65,69]),(45,[61,64,67])]
    P_=H1+H2+H1
    for m,(b,ac) in enumerate(P_):
        t0=m*4*q
        for i in range(8): n=b if i%4==0 else b+12 if i%2==0 else ac[(i+m)%3]; ev.append((t0+i*q/2+rng.uniform(0,.006),piano(n,q*.42,.46 if i%4==0 else .26),.32+.05*(i%4)))
        for n in ac: ev.append((t0,cordes(n,3.6*q,.022 if m>=8 else .014,.18),.62))
        ev.append((t0,cordes(b,3.8*q,.030,.10),.42))
        for i in(0,1.5,2.5): ev.append((t0+i*q,coup_(.40,120,46,.62 if i==0 else .44),.5))
        for i in(1,3): ev.append((t0+i*q,souffle_(.20,.13,5),.56))
        for i in range(8): ev.append((t0+i*q/2,souffle_(.06,.035 if i%2 else .02,2),.7))
    A1=[(74,1.5),(77,.5),(76,1),(74,1),(70,2),(69,2),(74,1.5),(77,.5),(82,1),(81,1),(79,3),(76,1),(81,1.5),(79,.5),(77,1),(76,1),(77,2),(72,2),(74,1),(79,1),(77,1),(74,1),(73,3),(0,1)]
    A2=[(82,2),(81,1),(77,1),(81,2),(77,1),(72,1),(79,1.5),(77,.5),(74,2),(77,3),(76,1),(74,1),(79,1),(82,1),(79,1),(76,2),(73,2),(74,1),(76,1),(77,1),(81,1),(79,2),(76,1),(73,1)]
    t=0
    for n,d in A1+A2+A1:
        if n: ev.append((t*q,cordes(n,d*q*.92,.030,.07),.44)); ev.append((t*q,piano(n,d*q,.46),.58))
        t+=d
    assert t==96,t; ecrit("cendre",boucle(96*q,ev,1.6,.18),.80); vers_ima("cendre")
cendre()
t=T_(.30); sfx("s_coup",filtre(rng.randn(len(t)),.5*np.exp(-t*20)+.02)*np.exp(-t*20)*1.4+np.sin(2*np.pi*(150*t-170*t*t))*np.exp(-t*17),.75)
t=T_(1.0); sfx("s_sort",sum(np.sin(2*np.pi*(f(n)*t+30*t*t))*np.exp(-np.abs(t-.42)*6) for n in(57,64,69,76))+.8*filtre(rng.randn(len(t)),.05+.4*np.exp(-((t-.5)/.14)**2))*np.exp(-np.abs(t-.5)*6),.6)
t=T_(.9); sfx("s_barriere",sum(np.sin(2*np.pi*f(n)*t+i)*np.exp(-t*(3+i)) for i,n in enumerate((72,79,83,88,91)))*np.minimum(1,t/.02),.5)
t=T_(1.6); sfx("s_suie",filtre(rng.randn(len(t)),.03+.05*np.sin(np.pi*t/1.6))*np.sin(np.pi*t/1.6)*3+(rng.rand(len(t))>.9975)*rng.uniform(-1,1,len(t))*np.sin(np.pi*t/1.6)*1.1+.5*np.sin(2*np.pi*42*t)*np.sin(np.pi*t/1.6),.8)
t=T_(.45); sfx("s_eteint",np.sin(2*np.pi*(1900*t))*np.exp(-t*90)*.5+np.sin(2*np.pi*(180*t-150*t*t))*np.exp(-t*12)+filtre(rng.randn(len(t)),.1+0*t)*np.exp(-t*24),.7)
t=T_(2.2); sfx("s_fragment",sum(np.sin(2*np.pi*f(n)*t)*np.exp(-np.maximum(0,t-i*.17)*2.0)*(t>i*.17) for i,n in enumerate((93,92,88,81)))*(1+.25*np.sin(2*np.pi*6*t)),.42)

# --- version 0.5 : « Sans fenêtre », le couloir de Nox ; « Onze pas, le soir », le thème du matin ralenti
def couloir():
    L_=48; n_=int(L_*F); t=np.arange(n_)/F; ev=[]; w=lambda k: 2*np.pi*k/L_
    b=np.zeros(n_)
    for h,a in((27.5,.9),(41.25,.5),(55,.45),(58.27,.16),(82.5,.12)): b+=a*np.sin(2*np.pi*round(h*L_)/L_*t+1.2*np.sin(w(3)*t+h))*(.7+.3*np.sin(w(5)*t+h))
    ev.append((0,b*.20,.5))
    for i,(n,q) in enumerate(((81,.3),(80,.7),(76,.35),(77,.65),(69,.4),(68,.6))): ev.append((3+i*8+(i%2)*1.5,cordes(n,5,.020,2.6),q))
    for i,n in enumerate((45,44,45,40)): ev.append((1+i*12,piano(n,5,.42),.45))
    ecrit("couloir",boucle(L_,ev,4.5,.5),.62); vers_ima("couloir")
couloir()
def soir():
    q=60/52; ev=[]; pr=P1+P1[:7]+[(41,[57,60,65])]
    for m,(b,ac) in enumerate(pr):
        t0=m*4*q; ev.append((t0,piano(b,4*q,.40),.36)); ev.append((t0+2*q,piano(ac[0],2*q,.26),.42)); ev.append((t0+3*q,piano(ac[2],1.5*q,.24),.48))
        for n in [b+12]+ac: ev.append((t0,cordes(n,4*q,.015,1.6),.6 if n>58 else .4))
    t=0
    for n,d in M1:
        if n: ev.append((t*q+rng.uniform(0,.02),piano(n,d*q,.46),.55)); ev.append((t*q+.01,boite_m(n+12,d*q,.030),.62))
        t+=d
    assert t>=32,t; k=32
    for n,d in((0,1),(72,1),(77,1),(76,1),(74,3),(0,1),(70,1),(74,1),(77,2),(76,3),(0,1),(0,1),(72,1),(76,2),(77,3),(0,1),(70,2),(67,2),(65,4)):
        if n: ev.append((k*q,piano(n,d*q,.42),.55))
        k+=d
    assert k==64,k; ecrit("soir",boucle(64*q,ev,3.6,.36),.70); vers_ima("soir")
soir()
t=T_(.30); c_=lambda d,h,a: a*np.sin(2*np.pi*h*np.maximum(0,t-d))*np.exp(-np.maximum(0,t-d)*70)*(t>=d)
sfx("s_declic",c_(0,2300,.7)+c_(.075,1500,1)+c_(.075,320,1.1)+.5*filtre(rng.randn(len(t)),.5+0*t)*np.exp(-np.abs(t-.078)*160),.8)
t=T_(1.9); g_=((t<.75)|((t>.95)&(t<1.7)))*1.; g_=np.convolve(g_,np.ones(90)/90,'same'); sfx("s_sonne",g_*(np.sin(2*np.pi*1180*t)+.7*np.sin(2*np.pi*1490*t)+.3*np.sin(2*np.pi*2960*t))*(.55+.45*np.sign(np.sin(2*np.pi*21*t))),.42)

# --- version 1.1 : « Une place vide ». Un duo dont la seconde voix manque : le piano pose sa phrase, puis laisse la place d'une réponse qui ne vient pas
def absence():
    q=60/66; ev=[]; pr=[(38,[57,60,65]),(34,[58,62,65]),(41,[57,60,64]),(36,[55,60,64]),(38,[57,60,65]),(43,[58,62,65]),(45,[57,61,64]),(45,[55,61,64]),(34,[58,62,65]),(36,[58,60,64]),(41,[57,60,65]),(38,[57,60,65]),(43,[58,62,65]),(45,[57,61,64]),(38,[57,62,65]),(38,[57,62,65])]
    for m,(b,ac) in enumerate(pr):
        t0=m*4*q; ev.append((t0,piano(b,4*q,.42),.36))
        for i,k in enumerate((1,2,3)): ev.append((t0+k*q+rng.uniform(0,.012),piano(ac[i],1.8*q,.22),.42+.04*i))
        if m%4>1:
            for n in ac: ev.append((t0,cordes(n,4*q,.012,1.7),.62))
    def voix(k,notes):
        for n,d in notes:
            if n: ev.append((k*q+rng.uniform(0,.015),piano(n,d*q,.48),.52)); ev.append((k*q,boite_m(n+12,d*q,.022),.60))
            k+=d
    voix(0,((0,1),(69,1),(74,1),(72,1),(70,3),(65,1))); voix(16,((0,1),(69,1),(74,1),(76,1),(77,2.5),(76,.5),(74,1))); voix(32,((0,1),(74,1),(77,1),(74,1),(76,2),(72,2))); voix(48,((0,1),(70,1),(74,1),(79,1),(76,2),(73,2),(74,6)))
    ecrit("absence",boucle(64*q,ev,3.2,.34),.70); vers_ima("absence")
absence()
