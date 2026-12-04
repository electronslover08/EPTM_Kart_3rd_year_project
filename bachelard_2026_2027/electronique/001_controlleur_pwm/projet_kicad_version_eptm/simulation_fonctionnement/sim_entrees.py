"""SIM D : chaîne d'entrée PWM au pire cas.
Récepteur (amplitude Vrx, fronts 500 ns) -> 10k pull-down (R9..R14) -> 74HCT541 (VCC = VDD)
-> 1k (R16..R21) -> 100 pF (C8..C13) -> entrée trigger de Schmitt du PIC (VIH = 0,8 VDD, VIL = 0,2 VDD).
Mesure : largeur vue par le PIC pour une impulsion de 1500,000 us, et marges de niveau.
"""
import subprocess, re, json, itertools
HCT = """
* 74HCT541 (comportemental) : seuil d'entrée 1,4 V (VIH 2,0 / VIL 0,8 V), tpd 12 ns, sortie 50 ohms
.subckt HCTBUF in out vcc
Cin in 0 3.5p
Bx x 0 V = V(vcc)*(1+tanh((V(in)-1.4)*25))/2
Rx x x1 50
Tdel x1 0 x2 0 Z0=50 TD=12n
Rt x2 0 50
Ex x3 0 x2 0 2
Ro x3 out 50
.ends
"""
TM = """* SIM D VDD={VDD} Vrx={VRX}
{HCT}
Vcc vcc 0 {VDD}
Vrx rx 0 PULSE(0 {VRX} 10u 500n 500n 1500u 11m)
Rpd rx 0 10k
XU1 rx y vcc HCTBUF
R16 y pic 1k
C13 pic 0 100p
Cpin pic 0 5p
.tran 5n 1.52m 0 5n
.meas tran tr WHEN v(pic)={VIH} RISE=1
.meas tran tf WHEN v(pic)={VIL} FALL=1
.meas tran vmax MAX v(pic)
.meas tran vin MAX v(rx)
.end
"""
res = []
for vdd, vrx in itertools.product([4.17, 4.69, 5.00, 5.25], [3.0, 3.3, 5.0]):
    vih, vil = 0.8*vdd, 0.2*vdd
    open('simD.cir','w').write(TM.format(HCT=HCT, VDD=vdd, VRX=vrx, VIH=vih, VIL=vil))
    out = subprocess.run(['ngspice','-b','simD.cir'],capture_output=True,text=True).stdout
    m = {k: float(v) for k, v in re.findall(r'^(\w+)\s+=\s+([-\d.e+]+)', out, re.M)}
    w = (m['tf']-m['tr'])*1e6
    res.append(dict(VDD=vdd, Vrx=vrx, marge_VIH_HCT_V=round(vrx-2.0,2),
                    VOH_pic_V=round(m['vmax'],3), marge_VIH_PIC_V=round(m['vmax']-vih,3),
                    largeur_us=round(w,4), erreur_ns=round((w-1500)*1e3,1),
                    hors_spec_HCT=vdd<4.5))
json.dump(res, open('simD_resultats.json','w'), indent=1)
for r in res: print(r)
