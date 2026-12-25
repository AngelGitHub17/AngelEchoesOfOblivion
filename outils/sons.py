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
