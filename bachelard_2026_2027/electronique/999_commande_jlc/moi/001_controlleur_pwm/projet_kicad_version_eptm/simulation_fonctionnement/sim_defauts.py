"""SIM B : inversion de polarité sur J10.
Diodes de substrat VSS->VDD des CI modélisées (0,7 V à 10 mA, Rs 0,5 ohm chacune).
F1 = résistance froide Littelfuse 0218.160 (3,7 ohms, I2t de fusion 0,144 A2s).
Variantes : (a) carte actuelle ; (b) + TVS SMBJ6.0A sur VDD ; (c) + P-MOS AO3401A en entrée.
"""
import subprocess, re, json
DIODE = ".model DSUB D(IS=1.75e-14 N=1 RS=0.5)\n.model DTVSF D(IS=1e-9 N=1.6 RS=0.03)\n"
def op(net):
    open('simB.cir','w').write(net)
    out = subprocess.run(['ngspice','-b','simB.cir'],capture_output=True,text=True).stdout
    return {k: float(v) for k, v in re.findall(r'^(\w+)\s+=\s+([-\d.e+]+)', out, re.M)}
base = """* inversion : + de la source sur GND carte, - sur J10.2
Vs gnd j10 DC 5
RF1 j10 vdd {RF}
Vpic gnd p1 0
Dpic p1 vdd DSUB
Vmax gnd m1 0
Dmax m1 vdd DSUB
Vhct gnd h1 0
Dhct h1 vdd DSUB
Rg gnd 0 1e-6
{EXTRA}
{MODELS}
.op
.control
op
print -i(Vs) i(Vpic) i(Vmax) i(Vhct)
print v(vdd)
.endc
.end
"""
def run(extra, rf=3.7):
    net = base.format(RF=rf, EXTRA=extra, MODELS=DIODE)
    open('simB.cir','w').write(net)
    out = subprocess.run(['ngspice','-b','simB.cir'],capture_output=True,text=True).stdout
    vals = dict(re.findall(r'^(\S+)\s+=\s+([-\d.e+]+)', out, re.M))
    return {k: float(v) for k, v in vals.items()}
res = {}
for nom, extra, rf in [('a_actuelle_T160', '', 3.7),
                      ('a_actuelle_T630', '', 0.275),
                      ('b_TVS_SMBJ6.0A_T630', 'Vtv gnd t1 0\nDtvs t1 vdd DTVSF', 0.275)]:
    r = run(extra, rf)
    itot = r['-i(vs)']
    res[nom] = dict(I_total_A=round(itot,3), I_PIC_mA=round(r['i(vpic)']*1e3,1),
                    I_MAX485_mA=round(r['i(vmax)']*1e3,1), I_HCT_mA=round(r['i(vhct)']*1e3,1),
                    V_inverse_V=round(-r['v(vdd)'],3))
# temps de fusion (approximation adiabatique t = I2t / I2)
i2t = {'a_actuelle_T160': 0.144}
for k, v in res.items():
    if k in i2t:
        v['t_fusion_s'] = round(i2t[k]/v['I_total_A']**2, 3)
# (c) P-MOS : en inversion VGS = +5 V -> bloqué ; seule la diode interne est en inverse
res['c_PMOS_AO3401A'] = dict(I_total_A=1e-6, note='IDSS max 1 uA a VDS=-30 V : rien ne conduit')
# chute en fonctionnement normal du P-MOS : RDS(on) max 60 mOhm a VGS=-4,5 V
res['c_PMOS_AO3401A']['chute_normale_mV_a_1.13A'] = round(0.060*1.13*1e3,1)
json.dump(res, open('simB_resultats.json','w'), indent=1)
for k,v in res.items(): print(k, v)
