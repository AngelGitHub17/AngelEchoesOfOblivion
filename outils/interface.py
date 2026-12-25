#!/usr/bin/env python3
"""Logo, icône et bannière. Le titre se répète en échos de plus en plus pâles, et les dernières lettres s'effacent."""
import os,random
import numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageFilter
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def ft(s): return ImageFont.truetype(f"{R}/gfx/cinzel.ttf",s)
def masque(w,h,txt,sz,y,esp=0,k=3):
    fo=ft(sz*k); m=Image.new("L",(w*k,h*k),0); d=ImageDraw.Draw(m); L=sum(fo.getlength(c)+esp*k for c in txt)-esp*k; x=(w*k-L)/2
    for c in txt: d.text((x,y*k),c,font=fo,fill=255,anchor="ls"); x+=fo.getlength(c)+esp*k
    return m
def efface(m,x0,seed=4):                          # les lettres se défont vers la droite
    a=np.array(m).astype(float); h,w=a.shape; r=np.random.RandomState(seed); n=np.array(Image.fromarray((r.rand(h//5+1,w//5+1)*255).astype('uint8')).resize((w,h),Image.BICUBIC))/255.
    t=np.clip((np.arange(w)/w-x0)/(1-x0),0,1)[None,:]; return Image.fromarray((a*np.clip((n+1-1.0*t)*3-.75,0,1)).astype('uint8'))
def titre(w=384,h=150):
    k=3; im=Image.new("RGBA",(w*k,h*k))
    def coul(m,c0,c1,y0,y1):
        g=Image.new("RGBA",m.size); d=ImageDraw.Draw(g)
        for j in range(m.size[1]): u=min(1,max(0,(j/k-y0)/(y1-y0))); d.line((0,j,m.size[0],j),fill=tuple(int(a+(b-a)*u) for a,b in zip(c0,c1))+(255,))
        g.putalpha(m); return g
    a=masque(w,h,"Angel,",58,58,1); b=efface(masque(w,h,"Echoes of Oblivion",34,100,0),.66)
    om=Image.new("L",im.size,0); om.paste(255,mask=a); om.paste(255,mask=b); om=om.filter(ImageFilter.MaxFilter(9)).filter(ImageFilter.GaussianBlur(5)); o=Image.new("RGBA",im.size,(24,8,22,255)); o.putalpha(om); im.alpha_composite(o); im.alpha_composite(o)
    for i,al in((3,.13),(2,.24),(1,.42)):         # échos
        e=b.point(lambda v:int(v*al)); g=coul(e,(226,170,110),(190,70,90),70,130); q=Image.new("RGBA",im.size); q.paste(g,(0,i*11*k)); im.alpha_composite(q)
    im.alpha_composite(coul(a,(255,248,238),(214,54,72),20,60)); im.alpha_composite(coul(b,(255,244,230),(240,190,112),76,100))
    return im.resize((w,h),Image.LANCZOS)
t=titre(); t.save(R+"/gfx/logo.png")
def fond(w,h):
    im=Image.new("RGBA",(w,h)); d=ImageDraw.Draw(im)
    for y in range(h): u=y/h; d.line((0,y,w,y),fill=(int(40+84*u),int(16+22*u),int(38+22*u),255))
    for i in range(5): r=h*(.25+.16*i); d.ellipse((w*.5-r,h*.5-r,w*.5+r,h*.5+r),outline=(226,178,96,255) if i==0 else (150-18*i,84-10*i,84-10*i,255))
    return im
ic=fond(48,48); po=Image.open(R+"/gfx/portraits.png").crop((0,0,128,128)).resize((40,40),Image.LANCZOS); ic.paste(po,(4,4)); d=ImageDraw.Draw(ic); d.rectangle((3,3,44,44),outline=(226,178,96,255)); d.rectangle((0,0,47,47),outline=(28,13,26,255)); ic.save(R+"/gfx/icon.png")
b=fond(256,128); b.alpha_composite(t.resize((250,98),Image.LANCZOS),(3,18)); b.save(R+"/cia/banniere.png")
