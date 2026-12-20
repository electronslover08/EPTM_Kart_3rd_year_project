"""SIM A : alimentation VDD de la carte 001_Controlleur_PWM.
Topologie extraite du PCB : J10.2 -> F1 -> VDD (pas de régulateur), J10.2 -> F2 -> VBUS.
Charges VDD : PIC, MAX485 (+ réseau R3/R4/R5 et terminaison distante), 74HCT541,
LED D1 + R6, récepteur alimenté par J2..J8 (courant inconnu -> balayage).
"""
import subprocess, re, itertools, json

TMPL = """* SIM A alimentation VS={VS} RF={RF} IRX={IRX}m
Vs src 0 DC {VS}
Rw src j10 0.07            ; 2 x 0,5 m de fil 0,25 mm2
RF1 j10 vdd {RF}            ; fusible F1 (résistance)
C6 vdd c6n 10u
Rc6 c6n 0 1.0               ; ESR électrolytique 6,3x7,7 (hypothèse 1 ohm)
Cx vdd cxn 400n
Rcx cxn 0 0.02              ; C3 C4 C5 C7
Ipic vdd 0 8m               ; PIC18F45K22 HS 20 MHz (hypothèse haute)
Ihct vdd 0 2.7m             ; 74HCT541 : 6 x 0,45 mA (dICC max, entrées à 3,3 V)
Imisc vdd 0 1.1m            ; R2, R7, R8, fuites
Irx vdd 0 {IRX}m            ; récepteur SR6100AT (inconnu -> balayage)
Bled vdd 0 I=max(V(vdd)-2.1,0)/470   ; D1 verte Vf 2,1 V + R6 470
* bus RS-485 : polarisation de la carte + terminaison distante
R3 vdd a 390
R4 b 0 390
R5 a b 120
Rterm a b 120
Rcm1 a 0 12k                ; 1 charge unitaire distante
Rcm2 b 0 12k
* driver MAX485 : 40 ohms par branche, actif pendant la rafale (DE)
Vde de 0 PULSE(0 1 2m 1n 1n {TB} 11m)
Vbit bit 0 PULSE(0 1 0 20n 20n 4.34u 8.68u)
Bah ah 0 V=V(de)*V(bit)
Bal al 0 V=V(de)*(1-V(bit))
Sah vdd a ah 0 sw
Sbl b 0 ah 0 sw
Sbh vdd b al 0 sw
Sal a 0 al 0 sw
.model sw sw(vt=0.5 vh=0.1 ron=40 roff=1e9)
.tran 1u 24m 0 1u
.meas tran vdd_min MIN v(vdd) from=13m to=24m
.meas tran vdd_idle AVG v(vdd) from=8m to=12.9m
.meas tran iavg AVG i(Vs) from=13m to=24m
.meas tran ipk MIN i(Vs) from=13m to=24m
.meas tran vod_burst AVG par('abs(v(a)-v(b))') from=13.2m to={TEND}
.end
"""
TB = 1.74e-3   # 20 octets à 115 200 Bd
res = []
fuses = {'T160_typ_Schurter_2.6':2.6, 'T160_nom_Littelfuse_3.7':3.7, 'T160_max_Schurter_11.9':11.9,
         'T630_nom_Littelfuse_0.275':0.275, 'T630_max_Schurter_0.48':0.48}
for (fn, rf), vs, irx in itertools.product(fuses.items(), [4.75, 5.00, 5.25], [20, 50, 100]):
    net = TMPL.format(VS=vs, RF=rf, IRX=irx, TB=TB, TEND=13e-3+TB-0.05e-3)
    open('simA.cir','w').write(net)
    out = subprocess.run(['ngspice','-b','simA.cir'],capture_output=True,text=True).stdout
    m = {k: float(v) for k, v in re.findall(r'^(\w+)\s+=\s+([-\d.e+]+)', out, re.M)}
    r = dict(fusible=fn, R=rf, VS=vs, Irx_mA=irx, VDD_min=round(m['vdd_min'],3),
             VDD_repos=round(m['vdd_idle'],3), I_moy_mA=round(-m['iavg']*1e3,1),
             I_pic_mA=round(-m['ipk']*1e3,1), VOD=round(m['vod_burst'],3))
    res.append(r)
json.dump(res, open('simA_resultats.json','w'), indent=1)
print(f"{'fusible':28s} {'VS':>5s} {'Irx':>4s} {'VDDmin':>7s} {'VDDrep':>7s} {'Imoy':>6s} {'Ipic':>6s} {'VOD':>6s}")
for r in res:
    flag = '  <4,75' if r['VDD_min'] < 4.75 else ''
    flag += ' <4,5' if r['VDD_min'] < 4.5 else ''
    print(f"{r['fusible']:28s} {r['VS']:5.2f} {r['Irx_mA']:4d} {r['VDD_min']:7.3f} {r['VDD_repos']:7.3f} {r['I_moy_mA']:6.1f} {r['I_pic_mA']:6.1f} {r['VOD']:6.3f}{flag}")
