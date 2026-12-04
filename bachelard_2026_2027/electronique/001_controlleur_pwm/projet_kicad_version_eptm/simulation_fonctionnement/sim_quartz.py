"""SIM C : oscillateur Pierce 20 MHz (Y1 HC49-SD, C1 = C2 = 22 pF).
Modèle BVD du quartz (hypothèses typiques HC49 20 MHz) : R1 = 40 ohms (max courant), Cm = 18 fF, C0 = 5 pF.
Charge de chaque broche : C externe + 5 pF (broche PIC + pistes, cohérent avec CL_eff = 13,9 pF extrait).
Amplificateur HS-HP : transconductance gm saturée (tanh), Ro = 10 kohms, Rf interne 1 Mohm.
1) Résistance négative vue par le quartz (analyse AC) en fonction de gm.
2) Démarrage en transitoire pour quelques gm.
"""
import subprocess, re, json, math
f0 = 20e6; w = 2*math.pi*f0
Cm = 18e-15; Lm = 1/(w*w*Cm); R1 = 40.0; C0 = 5e-12
res = {'hypotheses': dict(R1=R1, Cm=Cm, Lm=Lm, C0=C0, Cpar_par_broche=5e-12)}
# 1) résistance négative par AC : on remplace le quartz par une source de courant de test
# Source de courant AC 1 A entre OSC2 et OSC1 : Re(V(osc1)-V(osc2)) = résistance vue par le quartz.
ac = """* -R vue entre OSC1 et OSC2 (quartz retiré)
Iin osc2 osc1 AC 1
C0 osc1 osc2 5p
Ca osc1 0 {CA}
Cb osc2 0 {CB}
Rf osc1 osc2 1meg
Gm osc2 0 osc1 0 {GM}
Ro osc2 0 10k
.ac lin 1 20meg 20meg
.control
run
let zr = real(v(osc1)-v(osc2))
print zr
.endc
.end
"""
tab = []
for cext in (22e-12, 15e-12):
    for gm in (0.5e-3, 1e-3, 2e-3, 3e-3, 5e-3, 10e-3, 20e-3):
        net = ac.format(CA=cext+5e-12, CB=cext+5e-12, GM=gm)
        open('simC_ac.cir','w').write(net)
        out = subprocess.run(['ngspice','-b','simC_ac.cir'],capture_output=True,text=True).stdout
        zr = float(re.search(r'zr\s+=\s+([-\d.e+]+)', out).group(1))
        tab.append(dict(C_ext_pF=cext*1e12, gm_mA_V=gm*1e3, R_neg_ohm=round(zr,1),
                        marge_R1_40=round(-zr/40,2), marge_R1_60=round(-zr/60,2)))
res['resistance_negative'] = tab
# gm minimal pour une marge de 5 (règle AN943/AN949) avec R1 = 40 et 60 ohms (formule Ro infini)
for cext in (22e-12, 15e-12):
    ca = cext+5e-12
    res[f'gm_min_marge5_sansC0_{int(cext*1e12)}pF'] = {f'R1_{r}': round(5*r*w*w*ca*ca*1e3,2) for r in (40,60)}
# 2) transitoire : démarrage
tr = """* démarrage Pierce
Lm osc1 n1 {LM}
Cmo n1 n2 {CM}
Rm n2 osc2 {R1}
C0 osc1 osc2 {C0}
Ca osc1 0 {CA}
Cb osc2 0 {CB}
Rf osc1 osc2 1meg
Bg osc2 0 I=1.5m*tanh({GM}*(v(osc1)-2.5)/1.5m)
Ro osc2 vb 10k
Vb vb 0 2.5
Vk osc1 0 DC 0 PULSE(2.5 2.5 0 1n 1n 1 2)
.ic v(osc1)=2.51 v(osc2)=2.5
.options method=trap reltol=1e-5 abstol=1e-15 vntol=1e-9
.tran 0.5n 1m 0 0.5n uic
.meas tran a50 PP v(osc2) from=20u to=25u
.meas tran a550 PP v(osc2) from=995u to=1000u
.end
"""
trans = []
for gm in (1e-3, 3e-3, 10e-3):
    net = tr.format(LM=Lm, CM=Cm, R1=R1, C0=C0, CA=27e-12, CB=27e-12, GM=gm).replace('Vk osc1 0 DC 0 PULSE(2.5 2.5 0 1n 1n 1 2)\n','')
    open('simC_tr.cir','w').write(net)
    out = subprocess.run(['ngspice','-b','simC_tr.cir'],capture_output=True,text=True).stdout
    m = {k: float(v) for k, v in re.findall(r'^(\w+)\s+=\s+([-\d.e+]+)', out, re.M)}
    trans.append(dict(gm_mA_V=gm*1e3, Vpp_25us=round(m.get('a50',float('nan')),4), Vpp_1ms=round(m.get('a550',float('nan')),4)))
res['demarrage_22pF_R1_40'] = trans
# 3) fréquence : écart dû à la charge (formule de pulling) pour un quartz spécifié CL = 18 et 20 pF
def ppm(CLreal, CLspec):
    return Cm/2*(1/(C0+CLreal) - 1/(C0+CLspec))*1e6
CLreal = 13.9e-12
res['ecart_frequence_ppm'] = {f'CL_spec_{int(c*1e12)}pF': round(ppm(CLreal, c),1) for c in (12e-12, 16e-12, 18e-12, 20e-12)}
res['tolerance_UART_115200'] = 'erreur de baud admissible ~2 % = 20 000 ppm'
json.dump(res, open('simC_resultats.json','w'), indent=1, ensure_ascii=False)
print(json.dumps(res, indent=1, ensure_ascii=False))
