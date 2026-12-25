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
