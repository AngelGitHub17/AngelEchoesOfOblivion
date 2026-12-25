"""Personnages articulés du prologue. Angel n'a qu'une identité et deux corps : f_ (1,64 m) et m_ (1,95 m)."""
from textures import *
SK=(1,.88,.81); ROUGE=(.78,.13,.20); ROUGE2=(.66,.09,.17); VIOLET=(.56,.25,.76); OR=(.92,.70,.28)
BLANC=(.94,.92,.95); CEINT=(.55,.25,.73); PANT=(.60,.48,.76); CHAUS=(.36,.28,.44)
MOD={}
def perso(p,haut_,manche,main,pant,botte,garde,tete,ferme,larg=1.,e=.016,st=1.16):
    MOD[p+"torse"]=haut_.contour(e); MOD[p+"tete"]=M().add(tete,mat(s=st)).contour(e); MOD[p+"tete_f"]=M().add(ferme,mat(s=st)).contour(e)
    MOD[p+"bras"]=loft([(-.29,.062*larg,.068*larg,0,0),(0,.085*larg,.09*larg,0,0),(.05,.06*larg,.07*larg,0,0)],.5,"tissu",manche).contour(e)
    a=loft([(-.24,.072*larg,.078*larg,0,0,garde),(-.19,.075*larg,.08*larg,0,0,manche),(.02,.062*larg,.066*larg,0,0)],.5,"tissu",manche)
    loft([(-.37,.035*larg,.045*larg,0,.01),(-.31,.052*larg,.058*larg,0,.01),(-.23,.042*larg,.05*larg,0,0)],.5,"blanc",main,m=a); MOD[p+"avant"]=a.contour(e)
    MOD[p+"cuisse"]=loft([(-.45,.078*larg,.085*larg,0,0),(0,.105*larg,.115*larg,0,0),(.05,.08*larg,.09*larg,0,0)],.45,"tissu",pant).contour(e)
    a=loft([(-.40,.075*larg,.08*larg,0,0),(-.12,.080*larg,.084*larg,0,0),(.03,.075*larg,.082*larg,0,0)],.45,"tissu",pant)
    loft([(-.47,.078*larg,.15*larg,0,.05),(-.40,.074*larg,.125*larg,0,.035),(-.34,.07*larg,.08*larg,0,0)],.4,"blanc",botte,m=a); MOD[p+"tibia"]=a.contour(e)
def crane(face):
    h=loft([(0,.115,.105,0,.0),(.06,.165,.15,0,.01),(.24,.19,.175,0,0),(.40,.185,.17,0,0)],.5,"blanc",SK,face=face)
    return loft([(-.06,.055,.055,0,-.01),(.03,.055,.055,0,-.01)],.5,"blanc",SK,m=h,bas=False,haut=False)
def casque(h,c): return loft([(.08,.186,.10,0,-.09),(.17,.208,.135,0,-.062),(.27,.216,.165,0,-.036),(.36,.218,.20,0,-.012),(.44,.18,.17,0,-.01),(.49,.09,.09,0,-.01)],.55,"cheveux",c,m=h)
# --- Angel, forme féminine : cheveux très longs, mèche violette du côté gauche
def tete_f(face):
    h=casque(crane(face),ROUGE); r=random.Random(9)
    loft([(-.74,.11,.030,0,-.185),(-.55,.185,.045,0,-.185),(-.28,.215,.055,0,-.172),(-.02,.215,.06,0,-.150),(.20,.210,.09,0,-.10)],.5,"cheveux",ROUGE,m=h)
    for i in range(8): x=-.17+i*.049; pointe(h,(x,-.62+.02*(i%2),-.19),(x*.15,-.19-.06*((i*3)%4)/3,-.012),.045,VIOLET if i>=6 else ROUGE2 if i%3==1 else ROUGE)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.42,.155),(r.uniform(-.03,.03),-.125-(i%2)*.035,.04),.043,VIOLET if i==5 else ROUGE)
    for s in(-1,1):
        c=VIOLET if s>0 else ROUGE; loft([(-.42,.020,.040,s*.188,.075),(-.14,.030,.060,s*.206,.06),(.32,.036,.078,s*.196,.05)],.4,"cheveux",c,m=h); pointe(h,(s*.188,-.41,.075),(0,-.15,0),.034,c)
    for i in range(7): a=r.uniform(-2.6,2.6)+math.pi; pointe(h,(.15*math.sin(a),.43,.14*math.cos(a)),(.03*math.sin(a),.035,.03*math.cos(a)-.03),.045,ROUGE)
    return h
t=loft([(-.08,.158,.112,0,0),(.12,.130,.096,0,0),(.31,.168,.130,0,.012),(.41,.180,.126,0,.006),(.52,.166,.10,0,0),(.58,.075,.07,0,0)],.5,"tissu",BLANC)
loft([(.07,.142,.106,0,0),(.13,.139,.104,0,0)],.5,"blanc",CEINT,m=t); loft([(.545,.115,.088,0,0),(.585,.085,.078,0,0)],.5,"blanc",CEINT,m=t)
boite(-.028,.075,.09,.028,.125,.118,"blanc",OR,t)
perso("f_",t,BLANC,SK,PANT,CHAUS,CEINT,tete_f("v_angel_f"),tete_f("v_angel_f_f"),.84,st=1.24)
c=loft([(-.16,.205,.158,0,0),(0,.160,.118,0,0)],.45,"tissu",BLANC,bas=False); loft([(-.165,.208,.161,0,0),(-.135,.202,.155,0,0)],.45,"blanc",CEINT,bas=False,m=c); MOD["f_pan"]=c.contour(.014)
# --- Angel, forme masculine : la même tenue d'intérieur, cheveux courts, yeux rouges
def tete_m(face):
    h=casque(crane(face),ROUGE); r2=random.Random(5)
    for i in range(30):
        a=r2.uniform(0,2*math.pi); el=r2.uniform(.02,.98); y=.30+.17*el; rr=.20*(1-.45*el)
        if math.cos(a)>.35 and y<.40: continue
        pointe(h,(rr*math.sin(a),y,rr*.9*math.cos(a)-.01),(math.sin(a)*.10,.03+.09*el,math.cos(a)*.09-.03),.055,VIOLET if math.sin(a)>.25 and r2.random()<.8 else ROUGE)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.42,.155),(r2.uniform(-.03,.03),-.115-(i%2)*.035,.04),.04,VIOLET if i>=4 else ROUGE)
    for q_ in(-1,1):
        for z_,l_ in((.09,.20),(.03,.17),(-.05,.15)): pointe(h,(q_*.195,.31,z_),(q_*.012,-l_,.015),.05,VIOLET if q_>0 and z_>0 else ROUGE)
    for i in range(7): x=-.16+i*.053; pointe(h,(x,.17,-.16),(x*.2,-.13,-.02),.045,VIOLET if i>=5 else ROUGE2)
    return h
t=loft([(-.06,.17,.115,0,0),(.14,.158,.106,0,0),(.38,.215,.13,0,0),(.52,.20,.11,0,0),(.58,.08,.07,0,0)],.45,"tissu",BLANC)
loft([(-.035,.18,.122,0,0),(.025,.176,.12,0,0)],.45,"blanc",CEINT,m=t); boite(-.03,-.03,.11,.03,.02,.135,"blanc",OR,t); loft([(.54,.115,.09,0,0),(.585,.09,.082,0,0)],.5,"blanc",CEINT,m=t)
boite(-.012,.05,.10,.012,.52,.138,"blanc",(.80,.76,.84),t)
perso("m_",t,BLANC,SK,PANT,CHAUS,CEINT,tete_m("v_angel_m"),tete_m("v_angel_m_f"))
MOD["m_pan"]=loft([(-.13,.198,.142,0,0),(0,.178,.122,0,0)],.45,"tissu",BLANC,bas=False).contour(.014)
# --- Elior : veste sombre, cheveux gris-vert, boucles d'oreilles, pierre verte (modèle de Freezing Memory)
GV,GV2=(.60,.66,.61),(.53,.65,.56); VS=(.21,.21,.26)
def tete_e(face):
    h=casque(crane(face),GV); r=random.Random(12)
    for i in range(16):
        a=r.uniform(0,2*math.pi); el=r.uniform(.3,.98); y=.30+.17*el; rr=.20*(1-.45*el)
        if math.cos(a)>.35 and y<.42: continue
        pointe(h,(rr*math.sin(a),y,rr*.9*math.cos(a)-.01),(math.sin(a)*.03+.02,(.02+.07*el)*.35,math.cos(a)*.03-.04),.05,GV2 if r.random()<.35 else GV)
    for i in range(6): x=-.15+i*.06; pointe(h,(x,.42,.155),(r.uniform(-.05,.05),-.13-(i%2)*.04,.04),.042,GV2 if i in(1,4) else GV)
    loft([(-.10,.17,.030,0,-.150),(-.02,.195,.05,0,-.140),(.20,.205,.09,0,-.10)],.5,"cheveux",GV,m=h)
    for i in range(7): x=-.165+i*.055; pointe(h,(x,-.07,-.150),(x*.12,-.15-.05*((i*3)%4)/3,-.012),.045,GV2 if i in(1,4) else GV)
    for s in(-1,1):
        loft([(-.17,.020,.045,s*.198,.05),(.05,.030,.065,s*.206,.05),(.32,.034,.075,s*.196,.05)],.4,"cheveux",GV2 if s>0 else GV,m=h)
        pointe(h,(s*.198,-.16,.05),(0,-.09,0),.035,GV); boite(s*.205-.010,.055,.118,s*.205+.010,.105,.135,"blanc",(.85,.87,.92),h)
    return h
t=loft([(-.06,.17,.115,0,0),(.14,.16,.108,0,0),(.38,.212,.13,0,0),(.52,.195,.11,0,0),(.58,.08,.07,0,0)],.45,"tissu",VS)
boite(-.07,-.03,.10,.07,.52,.136,"tissu",(.52,.52,.56),t); boite(-.035,-.02,.12,.035,.44,.142,"tissu",(.36,.37,.41),t)
for s in(-1,1): boite(min(s*.07,s*.115),.28,.10,max(s*.07,s*.115),.54,.146,"tissu",(.30,.30,.36),t)
loft([(.50,.115,.10,0,-.01),(.60,.12,.11,0,-.015)],.5,"tissu",(.30,.30,.36),m=t,haut=False)
boite(-.075,.50,.136,.075,.512,.152,"blanc",(.80,.82,.86),t); boite(-.022,.43,.138,.022,.495,.166,"blanc",(.18,.82,.44),t)
perso("e_",t,VS,SK,(.33,.33,.39),(.16,.14,.17),(.30,.30,.36),tete_e("v_elior"),tete_e("v_elior_f"))
MOD["e_pan"]=loft([(-.17,.205,.150,0,0),(0,.178,.125,0,0)],.45,"tissu",VS,bas=False).contour(.016)
