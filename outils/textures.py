"""Textures de l'atlas : visages, bois, papier peint... Tout est dessiné de zéro."""
from maillage import *
from PIL import ImageFilter
rnd=random.Random(1983)
def bruit(base,amp,g=1,seed=0):
    r=np.random.RandomState(seed); a=np.repeat(np.repeat(r.randint(-amp,amp+1,(64//g,64//g)),g,0),g,1)+base
    return Image.fromarray(np.dstack([np.clip(a,0,255)]*3+[np.full_like(a,255)]).astype('uint8'),"RGBA")
def D(im): return ImageDraw.Draw(im)
case("blanc",Image.new("RGBA",(64,64),(255,)*4))
im=bruit(238,5,1,1); d=D(im)                                    # parquet : 4 lames
for j in range(4):
    x=j*16; t=(0,-10,5,-16)[j]; d.rectangle((x,0,x+15,63),fill=(236+t,)*3+(255,))
    for k in range(5): u=x+2+rnd.randint(0,11); y=rnd.randint(0,44); d.line((u,y,u+rnd.randint(-1,1),y+rnd.randint(8,19)),fill=(214+t,)*3+(255,))
    d.line((x,0,x,63),fill=(150,)*3+(255,)); y=(14,46,30,60)[j]; d.line((x,y,x+15,y),fill=(150,)*3+(255,))
case("parquet",im)
im=bruit(244,3,1,2); d=D(im)                                    # papier peint : rayures et petites feuilles
for x in range(0,64,16): d.rectangle((x,0,x+7,63),fill=(234,234,234,255))
for x,y in((12,10),(28,42),(44,10),(60,42)):
    d.ellipse((x-3,y-1,x,y+4),fill=(214,214,214,255)); d.ellipse((x,y-1,x+3,y+4),fill=(214,214,214,255)); d.line((x,y,x,y+8),fill=(206,206,206,255))
case("papier",im)
im=bruit(228,5,1,3); d=D(im)                                    # bois verni
for i in range(13): y=rnd.randint(0,63); d.line((0,y,63,y+rnd.randint(-2,2)),fill=(206,)*3+(255,))
case("bois",im)
im=bruit(226,5,1,4); d=D(im); d.rectangle((3,3,60,60),outline=(150,)*3+(255,),width=2); d.rectangle((7,7,56,56),outline=(250,)*3+(255,)); case("panneau",im)
im=bruit(236,6,1,5); d=D(im)
for i in range(-64,64,6): d.line((i,63,i+63,0),fill=(222,)*3+(255,))
case("tissu",im)
im=bruit(240,4,1,6); d=D(im)
for x in range(1,64,5): d.line((x,0,x+rnd.randint(-2,2),63),fill=(206,206,210,255))
case("cheveux",im)
im=Image.new("RGBA",(64,64),(58,34,34,255)); d=D(im); x=1       # dos de livres
CL=[(150,34,48),(196,150,74),(70,50,96),(44,84,84),(206,190,164),(96,40,60),(56,66,104),(170,92,56)]
while x<62:
    w=rnd.randint(4,8); h=rnd.randint(0,12); c=rnd.choice(CL); d.rectangle((x,4+h,min(62,x+w-1),63),fill=c+(255,)); d.line((x,4+h,x,63),fill=tuple(int(v*.7) for v in c)+(255,))
    d.line((x+1,10+h,x+w-2,10+h),fill=(226,196,120,255)); d.line((x+1,54,x+w-2,54),fill=(226,196,120,255)); x+=w
case("livres",im)
im=Image.new("RGBA",(64,64),(246,238,220,255)); d=D(im)         # page écrite / page presque blanche
for y in range(8,60,5): d.line((7,y,rnd.randint(40,57),y),fill=(120,104,110,255))
case("page",im)
im=Image.new("RGBA",(64,64),(248,241,226,255)); d=D(im); d.line((18,9,45,9),fill=(90,70,84,255),width=2); case("page12",im)
def halo(p): 
    yy,xx=np.mgrid[0:64,0:64]; r=np.hypot(xx-31.5,yy-31.5)/31.5; a=(255*np.clip(1-r,0,1)**p).astype('uint8'); f=np.full((64,64),255,'uint8'); return Image.fromarray(np.dstack([f,f,f,a]),"RGBA")
case("halo",halo(1.3)); im=Image.new("RGBA",(256,256),(255,255,255,0)); D(im).ellipse((40,40,215,215),fill=(255,)*4); case("rond",im)
im=Image.new("RGBA",(256,256),(255,255,255,0)); d=D(im); d.ellipse((10,10,245,245),outline=(255,)*4,width=9); d.ellipse((36,36,219,219),outline=(255,255,255,150),width=4)
for i in range(12): a=i*math.pi/6; d.line((128+92*math.sin(a),128+92*math.cos(a),128+112*math.sin(a),128+112*math.cos(a)),fill=(255,)*4,width=5)
P=[(128+92*math.sin(k*2*math.pi/6),128+92*math.cos(k*2*math.pi/6)) for k in range(6)]; d.line([P[0],P[2],P[4],P[0]],fill=(255,255,255,210),width=4); d.line([P[1],P[3],P[5],P[1]],fill=(255,255,255,210),width=4); case("cercle",im)
im=Image.new("RGBA",(256,256)); d=D(im)                         # matin sur les toits
for y in range(256): k=y/255; d.line((0,y,255,y),fill=tuple(int(a+(b-a)*k) for a,b in zip((150,186,224),(255,222,170)))+(255,))
x=0
while x<256: w=rnd.randint(26,52); h=rnd.randint(150,205); d.rectangle((x,h,x+w,255),fill=(196,140,132,255)); d.polygon([(x-4,h),(x+w/2,h-20),(x+w+4,h)],fill=(160,96,104,255)); d.rectangle((x+w*.6,h-26,x+w*.6+7,h),fill=(150,92,96,255)); x+=w
for i in range(26): X,Y=rnd.randint(0,250),rnd.randint(212,250); d.rectangle((X,Y,X+5,Y+8),fill=(255,236,190,255))
case("dehors",im)
im=bruit(236,3,1,9); d=D(im)
for a in(0,32): 
    for b in(0,32): d.rectangle((a,b,a+31,b+31),outline=(196,)*3+(255,)); d.rectangle((a+2,b+2,a+29,b+5),fill=(252,)*3+(255,))
case("faience",im)
im=Image.new("RGBA",(256,256),(150,34,50,255)); d=D(im); d.rectangle((14,14,241,241),outline=(226,178,96,255),width=8); d.rectangle((34,34,221,221),outline=(104,20,40,255),width=5)
d.polygon([(128,62),(194,128),(128,194),(62,128)],outline=(226,178,96,255),width=6); d.ellipse((100,100,156,156),fill=(104,20,40,255),outline=(226,178,96,255),width=5); case("tapis",im)
im=Image.new("RGBA",(256,256),(250,244,232,255)); d=D(im); d.ellipse((8,8,247,247),fill=(250,244,232,255),outline=(90,50,54,255),width=12)
for i in range(12): a=i*math.pi/6; d.line((128+88*math.sin(a),128-88*math.cos(a),128+104*math.sin(a),128-104*math.cos(a)),fill=(70,40,48,255),width=8 if i%3==0 else 4)
d.line((128,128,128-52,128-22),fill=(60,30,40,255),width=11); d.line((128,128,128+66,128+38),fill=(60,30,40,255),width=7); case("horloge",im)      # 8 h 20
# ------------------------------------------------ visages (dessinés en 256, réduits en 64)
PEAU=(255,224,208,255)
def visage(yeux,sourcil,frange,barbe=None,lunettes=False,mark2=False,cils=False,ferme=False,sourire=True,joues=False):
    im=Image.new("RGBA",(256,256),PEAU); d=D(im); d.rectangle((0,0,255,30),fill=frange+(255,))
    if barbe: d.polygon([(0,150),(26,176),(70,200),(108,190),(148,190),(186,200),(230,176),(255,150),(255,255),(0,255)],fill=barbe+(255,)); d.rounded_rectangle((104,200,152,232),12,fill=(226,176,158,255))
    if joues:
        for x in(44,212): d.ellipse((x-22,176,x+22,196),fill=(252,200,190,255))
    for k,s in((0,-1),(1,1)):
        c=128+s*56; iris=yeux[k]; som=tuple(int(v*.42) for v in iris); cla=tuple(min(255,int(v*1.15+40)) for v in iris)
        if ferme:
            d.arc((c-34,126,c+34,170),18,162,fill=(66,30,42,255),width=9)
            if cils: d.line((c+s*28,160,c+s*40,168),fill=(66,30,42,255),width=6)
        else:
            d.ellipse((c-34,104,c+34,178),fill=(255,252,250,255)); d.ellipse((c-24,104,c+24,176),fill=som+(255,)); d.ellipse((c-20,122,c+20,174),fill=iris+(255,)); d.ellipse((c-14,146,c+14,172),fill=cla+(255,))
            d.ellipse((c-10,126,c+10,154),fill=(34,12,20,255)); d.ellipse((c-17,110,c-2,128),fill=(255,)*4); d.ellipse((c+5,156,c+13,164),fill=(255,255,255,220))
            if mark2 and s>0:             # œil gauche Mark 2, dissimulé : même couleur, un anneau fin et un point de lumière
                d.ellipse((c-21,118,c+21,172),outline=(255,236,196,255),width=3); d.ellipse((c-5,140,c+5,150),fill=(240,253,255,255))
            d.arc((c-37,98,c+37,176),196,344,fill=(48,20,32,255),width=11)
            if cils: d.line((c+s*32,116,c+s*46,104),fill=(48,20,32,255),width=7); d.line((c+s*34,126,c+s*46,120),fill=(48,20,32,255),width=5)
        d.line((c-s*22,82,c+s*8,74,c+s*32,82),fill=sourcil+(255,),width=8,joint="curve")
        if lunettes: d.rounded_rectangle((c-46,92,c+46,186),16,outline=(66,58,78,255),width=6)
    if lunettes: d.line((118,128,138,128),fill=(66,58,78,255),width=6)
    d.line((130,190,126,197),fill=(226,168,152,255),width=5)
    if sourire: d.arc((106,196,150,222),25,155,fill=(164,72,76,255),width=6)
    else: d.line((112,216,144,215),fill=(150,74,74,255),width=6)
    return im
RC=(196,36,52); ORANGE=((246,140,30),)*2; ROUGE_Y=((224,30,30),)*2; ELI=((242,212,40),(60,190,96))
for f in(0,1):
    x="_f" if f else ""
    case("v_angel_f"+x,visage(ORANGE,(150,28,46),RC,None,True,True,True,f,True,True)); case("v_angel_m"+x,visage(ROUGE_Y,(130,20,40),RC,None,True,True,False,f,False))
    case("v_elior"+x,visage(ELI,(104,118,108),(132,146,136),ferme=f))
# --- version 0.2 (toujours ajouter à la fin : les cases déjà utilisées ne doivent pas bouger)
BRUN=((112,74,42),)*2; VERT=((86,120,78),)*2; CH=(110,68,44)
for f in(0,1):
    x="_f" if f else ""
    case("v_helene"+x,visage(VERT,(84,50,34),CH,cils=True,ferme=f,sourire=False,joues=True)); case("v_paul"+x,visage(BRUN,(76,46,32),CH,barbe=(118,74,50),ferme=f,sourire=False)); case("v_mere"+x,visage(VERT,(150,140,136),(188,182,180),cils=True,ferme=f,joues=True))
im=Image.new("RGBA",(256,256),(247,240,224,255)); d=D(im); d.rectangle((14,14,241,241),outline=(190,140,80,255),width=6)      # diplôme
d.line((60,60,196,60),fill=(90,40,50,255),width=9)
for y in range(92,176,16): d.line((46,y,210,y),fill=(150,134,130,255),width=4)
d.ellipse((168,176,212,220),fill=(176,36,52,255)); d.line((52,204,120,196),fill=(60,50,90,255),width=4); case("diplome",im)
# --- version 0.3 : la rue des Tilleuls
from PIL import ImageFont
def ecrit_(d,x,y,t,h,c): fo=ImageFont.truetype(R+"/gfx/pixel.ttf",h); d.text((x,y),t,font=fo,fill=c,anchor="mm")
im=bruit(214,8,1,21); d=D(im)                                   # briques
for j in range(8):
    y=j*8
    for i in range(-1,4):
        x=i*16+(8 if j%2 else 0); t=rnd.randint(-26,10); d.rectangle((x,y,x+14,y+6),fill=(236+t,232+t,230+t,255))
    d.line((0,y+7,63,y+7),fill=(172,166,160,255))
    for i in range(5): x=i*16-1+(8 if j%2 else 0); d.line((x,y,x,y+7),fill=(172,166,160,255))
case("brique",im)
im=bruit(150,5,1,22); d=D(im)                                   # pavés
for j in range(4):
    for i in range(-1,4):
        x=i*16+(8 if j%2 else 0); t=rnd.randint(-22,12); d.rounded_rectangle((x+1,j*16+1,x+14,j*16+14),3,fill=(228+t,)*3+(255,)); d.line((x+3,j*16+3,x+11,j*16+3),fill=(244+min(t,8),)*3+(255,))
case("pave",im)
im=bruit(236,5,1,23); d=D(im)                                   # dalles du trottoir
for a in(0,32):
    d.line((0,a,63,a),fill=(186,)*3+(255,)); d.line((a+(16 if a else 0),a,a+(16 if a else 0),a+31),fill=(186,)*3+(255,)); d.line((min(63,a+32+(16 if a else 0)),a,min(63,a+32+(16 if a else 0)),a+31),fill=(186,)*3+(255,))
case("dalle",im)
im=bruit(240,6,1,24); d=D(im)                                   # enduit
for i in range(26): x,y=rnd.randint(0,60),rnd.randint(0,60); d.line((x,y,x+rnd.randint(2,7),y+rnd.randint(-1,1)),fill=(rnd.choice((226,250)),)*3+(255,))
case("enduit",im)
im=Image.new("RGBA",(256,256),(246,240,228,255)); d=D(im)       # fenêtre à six carreaux, rideaux
for a in(0,1):
    for b in(0,1,2):
        x,y=18+a*114,16+b*78; d.rectangle((x,y,x+106,y+68),fill=(96+b*8,130+b*10,150+b*8,255)); d.polygon([(x+10,y+68),(x+56,y),(x+82,y),(x+36,y+68)],fill=(140,176,190,255))
for q in(0,1):
    x=18 if q==0 else 238; g=1 if q==0 else -1; d.polygon([(x,16),(x+g*70,16),(x+g*44,120),(x+g*20,240),(x,240)],fill=(250,244,236,235)); d.line((x+g*30,20,x+g*18,200),fill=(220,206,200,255),width=5)
for x in(124,):d.rectangle((x,0,x+8,255),fill=(246,240,228,255))
case("fen",im)
im=bruit(236,4,1,25); d=D(im); d.rectangle((0,0,63,63),outline=(170,)*3+(255,),width=3)       # volet
for y in range(6,60,5): d.line((6,y,57,y),fill=(184,)*3+(255,)); d.line((6,y+1,57,y+1),fill=(252,)*3+(255,))
case("volet",im)
im=bruit(232,4,1,26); d=D(im); d.rectangle((0,0,63,63),outline=(160,)*3+(255,),width=2)       # porte d'entrée
d.rectangle((10,5,53,24),fill=(120,150,166,255),outline=(150,)*3+(255,),width=2); d.line((31,5,31,24),fill=(236,)*3+(255,),width=2)
for x0 in(9,35): d.rectangle((x0,30,x0+20,58),outline=(168,)*3+(255,),width=2); d.rectangle((x0+3,33,x0+17,55),outline=(250,)*3+(255,))
d.ellipse((29,38,34,43),fill=(230,180,80,255)); case("portev",im)
im=bruit(214,8,1,27); d=D(im)                                   # tuiles
for j in range(4):
    for i in range(-1,5): x=i*13+(6 if j%2 else 0); t=rnd.randint(-22,16); d.rounded_rectangle((x,j*16-4,x+12,j*16+14),4,fill=(226+t,)*3+(255,),outline=(170,)*3+(255,))
case("tuile",im)
im=bruit(190,14,2,28); d=D(im)                                  # feuillage
for i in range(150): x,y=rnd.randint(-2,62),rnd.randint(-2,62); t=rnd.choice((168,196,224,250)); d.ellipse((x,y,x+5,y+4),fill=(t,)*3+(255,))
for i in range(12): x,y=rnd.randint(2,60),rnd.randint(2,60); d.rectangle((x,y,x+1,y+1),fill=(255,250,170,255))
case("feuilles",im)
im=Image.new("RGBA",(64,64),(255,)*4); d=D(im)                  # store rayé
for x in range(0,64,16): d.rectangle((x,0,x+7,63),fill=(150,)*3+(255,))
d.line((0,56,63,56),fill=(120,)*3+(255,)); case("store",im)
im=Image.new("RGBA",(256,256),(70,48,52,255)); d=D(im); d.rectangle((10,10,245,200),fill=(92,120,132,255)); d.rectangle((10,140,245,200),fill=(70,84,92,255))      # vitrine
for x,h,c in((40,60,(220,150,90)),(84,40,(190,80,90)),(130,70,(236,214,160)),(176,46,(120,150,110)),(214,60,(200,170,190))): d.ellipse((x-20,196-h,x+20,206),fill=c+(255,))
d.polygon([(40,10),(96,10),(30,130),(10,130),(10,70)],fill=(150,180,188,150)); d.line((128,10,128,200),fill=(70,48,52,255),width=9); d.rectangle((24,212,232,244),outline=(120,86,80,255),width=5); case("vitrine",im)
im=Image.new("RGBA",(256,256),(34,52,116,255)); d=D(im)         # numéros : deux colonnes, quatre lignes
for i,n in enumerate(("8","10","14","16","9","11","13","15")): x,y=(i%2)*128,(i//2)*64; d.rectangle((x+3,y+3,x+124,y+60),outline=(240,240,248,255),width=5); ecrit_(d,x+64,y+31,n,52,(250,250,255,255))
case("numeros",im)
im=Image.new("RGBA",(256,256),(34,52,116,255)); d=D(im); d.rectangle((3,3,252,124),outline=(240,240,248,255),width=5); ecrit_(d,128,36,"RUE DES",46,(250,250,255,255)); ecrit_(d,128,88,"TILLEULS",50,(250,250,255,255))
d.rectangle((0,128,255,255),fill=(250,244,230,255)); d.rectangle((4,132,251,251),outline=(92,140,96,255),width=8); ecrit_(d,128,190,"FLEURS",66,(70,110,76,255)); case("plaque",im)
im=bruit(110,8,2,29); d=D(im)                                   # cageots de légumes, fruits
for i in range(60): x,y=rnd.randint(-2,58),rnd.randint(-2,58); t=rnd.randint(-20,20); d.ellipse((x,y,x+10,y+10),fill=(226+t,)*3+(255,),outline=(140,)*3+(255,)); d.ellipse((x+2,y+2,x+4,y+4),fill=(255,)*4)
case("fruits",im)
NOIS=((96,70,46),)*2; BLEU=((78,112,150),)*2; GRI=((104,120,124),)*2
for f in(0,1):
    x="_f" if f else ""
    case("v_fleur"+x,visage(NOIS,(120,112,104),(140,130,120),barbe=(158,148,138),ferme=f,sourire=False)); case("v_fact"+x,visage(BLEU,(120,78,40),(168,112,60),ferme=f))
    case("v_fille"+x,visage(NOIS,(60,38,30),(76,48,36),cils=True,ferme=f,joues=True)); case("v_dame"+x,visage(GRI,(176,170,170),(214,210,212),lunettes=True,ferme=f,joues=True)); case("v_march"+x,visage(NOIS,(50,34,30),(196,96,70),cils=True,ferme=f,joues=True))
# --- version 0.4 : la boulangerie
im=bruit(226,8,2,41); d=D(im)                                   # croûte du pain, incisée
for i in range(5): x=4+i*13; d.line((x,54,x+12,8),fill=(255,250,226,255),width=4); d.line((x+4,54,x+16,8),fill=(176,150,128,255),width=2)
case("croute",im)
im=bruit(240,4,1,42); d=D(im)                                   # carrelage noir et blanc
for i in(0,1):
    for j in(0,1):
        if (i+j)%2: d.rectangle((i*32,j*32,i*32+31,j*32+31),fill=(150,132,132,255))
        d.rectangle((i*32,j*32,i*32+31,j*32+31),outline=(196,)*3+(255,))
case("carreau",im)
def ardoise(brule):
    im=Image.new("RGBA",(256,256),(40,50,48,255) if not brule else (26,22,24,255)); d=D(im); c=(240,240,226,255) if not brule else (120,104,98,255)
    ecrit_(d,128,34,"PAINS",44,c); d.line((40,62,216,62),fill=c,width=3)
    for i in range(3): y=88+i*36; d.line((24,y,120+i*14,y),fill=c,width=6); d.line((186,y,228,y),fill=c,width=6)
    d.line((24,206,76,206),fill=c,width=6); d.line((88,206,128,206),fill=c,width=6); d.line((140,206,214,206),fill=c,width=6); d.ellipse((222,196,240,214),outline=c,width=4)
    if brule:
        for i in range(60): x,y=rnd.randint(-10,250),rnd.randint(-10,250); r_=rnd.randint(6,34); d.ellipse((x,y,x+r_,y+r_),fill=(26,22,24,255))
    return im
case("ardoise",ardoise(0)); case("ardoise_b",ardoise(1))
im=bruit(190,26,2,43); d=D(im)                                  # bois et plâtre brûlés, craquelés
for i in range(9):
    x,y=rnd.randint(0,63),rnd.randint(0,63)
    for k in range(5): X,Y=x+rnd.randint(-9,9),y+rnd.randint(3,12); d.line((x,y,X,Y),fill=(96,90,92,255),width=1); x,y=X,Y
case("suie",im)
# le masque de la limite de suie, dans une image à part : alpha = ce qui reste de la boutique propre, couleur = la suie qui la gagne
def limite():
    n=128; a=np.zeros((n,n,4),np.uint8); q=random.Random(44); h=[(q.uniform(0,6.28),k,1/k**.7) for k in(1,2,3,5,8,13,21)]; h=[(p_,k,v/2.6) for p_,k,v in h]
    for j in range(n):
        e=sum(v*math.sin(2*math.pi*k*j/n+p_) for p_,k,v in h)*.075
        for i in range(n):
            t=.5+e-(i+.5)/n; f=min(1,max(0,t/.20)); f=f*f*(3-2*f); a[j,i]=(int(66+189*f),int(48+207*f),int(44+211*f),int(255*min(1,max(0,.5+t*64))))
    return Image.fromarray(a)
limite().save(R+"/gfx/suie.png")
# --- version 0.5 : Nox (fiche du jeu DS : peau très pâle, yeux violet presque noirs, sourire élégant)
PEAU=(242,228,232,255); YN=((74,30,96),)*2
case("v_nox",visage(YN,(168,166,184),(222,222,234))); case("v_nox_n",visage(YN,(168,166,184),(222,222,234),sourire=False)); case("v_nox_f",visage(YN,(168,166,184),(222,222,234),ferme=1))
PEAU=(255,224,208,255)
# --- version 1.1 : la plaque du cabinet
im=Image.new("RGBA",(256,256),(206,164,92,255)); d=D(im); d.rectangle((6,6,249,249),outline=(120,84,42,255),width=7); ecrit_(d,128,78,"ANGEL",62,(70,40,24,255)); d.line((60,122,196,122),fill=(120,84,42,255),width=5); ecrit_(d,128,176,"CABINET",40,(70,40,24,255)); case("plaque_c",im)
atlas.save(R+"/gfx/atlas.png")
