"""Simulation de l'alimentation 48 V -> 12 V du 001 (03.12.2026), remplace sim_alim.py et sim_defauts.py.

Decks ngspice par bloc, générés en Python et lancés en parallèle (2 processus, 60 s max par deck) :
  S3a appel de courant au branchement de J10 sur C14 (batterie 54,6 / 55,25 V, R et L de source balayées)
  S3b inversion de polarité sur J10 (D2 bloque)
  S3c surtension de source contre la TVS D3 (hypothèse : freinage régénératif batterie débranchée)
  S5  branchement à chaud d'un module sur VBUS (câble RJ12 AWG 26/28, 0,3 à 4 m)
Lancement : python sim_alim_48V.py  (ngspice dans le PATH). Résultats : decks_48V/resultats_spice.json.
Remarque : les modèles de D3 ont été écrits pour la SMCJ58A (1500 W) ; la SMDJ58A montée depuis le 03.12
a le même VBR et le même VC à 32,1 A au lieu de 16,1 A (RS divisée par 2) : les crêtes S3c sont donc un majorant.
"""
import subprocess, re, json, itertools, os
from concurrent.futures import ProcessPoolExecutor
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'decks_48V')
os.makedirs(OUT, exist_ok=True)
os.chdir(OUT)
# --- modèles (valeurs relues dans les fiches ; voir rapport)
D2 = '.model DSTPS D(IS=3.8e-8 N=1.2 RS=0.03 CJO=150p BV=100 IBV=3.5u)'          # VF 0,73 V @ 5 A, 25 °C (fiche ST)
def tvs(name, vbr, vc, ipp):
    rs = (vc - vbr) / ipp
    return '.model %s D(IS=1e-12 N=1 RS=%.4f BV=%.2f IBV=1m CJO=1n)' % (name, rs, vbr), rs
def run(job):
    name, deck = job
    open(name + '.cir', 'w').write(deck)
    r = subprocess.run(['timeout', '60', 'ngspice', '-b', '-o', name + '.log', name + '.cir'], capture_output=True, text=True)
    log = open(name + '.log').read()
    meas = {m.group(1).lower(): float(m.group(2)) for m in re.finditer(r'^\s*(\w+)\s*=\s*([-+0-9.eE]+)', log, re.M)}
    return name, r.returncode, meas
jobs = []
# ---------- S3 : branchement de J10 sur C14 (appel de courant), batterie 54,6 et 55,25 V
TVS58, rs58 = tvs('DSMCJ58A', 71.2, 93.6, 16.1)     # VBR max -> crête la plus haute
for vb, rsrc, ls in itertools.product((54.6, 55.25), (0.02, 0.05, 0.1, 0.3), (0.5e-6, 1e-6, 3e-6)):
    n = 's3_inrush_%g_%g_%g' % (vb, rsrc, ls*1e6)
    jobs.append((n, f"""* S3 appel de courant J10 -> F3 -> D2 -> C14 // D3 // TEN60 (P constante)
{D2}
{TVS58}
VB bat 0 {vb}
S1 bat n1 ctl 0 SW1
.model SW1 SW(RON=1m ROFF=1e9 VT=0.5 VH=0.1)
Vctl ctl 0 PWL(0 0 1u 0 1.001u 1)
RS n1 n2 {rsrc}
LS n2 in48 {ls}
RF3 in48 f48 0.011
D2 f48 p48 DSTPS
C14 p48 c14a 220u IC=0
R14 c14a c14b 0.048
L14 c14b 0 15n
D3 0 p48 DSMCJ58A
CTEN p48 0 2.2u IC=0
BTEN p48 0 I = (V(p48) > 16) ? 65.2/max(V(p48),18) * min(1, max(0,(time-1u)/2m)) : 0
.tran 50n 600u 0 50n UIC
.meas tran vpk MAX V(p48)
.meas tran ipk MAX I(VB)
.meas tran imin MIN I(VB)
.meas tran i2t INTEG par('I(VB)*I(VB)') FROM=0 TO=600u
.meas tran vend FIND V(p48) AT=600u
.end
"""))
# ---------- S3b : inversion de polarité
jobs.append(('s3_inversion', f"""* S3b inversion de polarité sur J10
{D2}
{TVS58}
VB bat 0 -55.25
RS bat in48 0.05
RF3 in48 f48 0.011
D2 f48 p48 DSTPS
C14 p48 0 220u
D3 0 p48 DSMCJ58A
RTEN p48 0 1k
.control
op
let vp48 = v(p48)
let ifuite = -i(vb)
let vd2 = v(f48) - v(p48)
print vp48 ifuite vd2
.endc
.end
"""))
# ---------- S3c : surtension de source (régénération batterie déconnectée : hypothèse) 0,5 ms
for vs, rsrc in itertools.product((80, 100, 120, 150), (0.5, 1.0, 2.0)):
    n = 's3_surtension_%g_%g' % (vs, rsrc)
    jobs.append((n, f"""* S3c surtension de source vs SMCJ58A (VBR max 71,2 V, RS {rs58:.3f} ohm)
{D2}
{TVS58}
VB bat 0 PWL(0 54.6 10u 54.6 60u {vs} 560u {vs} 610u 54.6)
RS bat in48 {rsrc}
RF3 in48 f48 0.011
D2 f48 p48 DSTPS
C14 p48 c14a 220u
R14 c14a 0 0.048
VI3 p48 d3k 0
D3 0 d3k DSMCJ58A
BTEN p48 0 I = 65.2/max(V(p48),18)
.ic V(p48)=54.0
.tran 100n 1m 0 100n
.meas tran vpk MAX V(p48)
.meas tran itvs MAX I(VI3)
.end
"""))
# ---------- S5 : branchement à chaud d'un module sur VBUS (câble RJ12), un autre module M1 déjà branché
TVS15, rs15 = tvs('DSMBJ15A', 18.5, 24.4, 24.6)    # VBR max 18,5 V (VBR 16,7-18,5 V)
for lm, awg, esr, rf2 in itertools.product((0.3, 1, 2, 4), (28, 26), (0.005, 0.3), (0.05, 0.15)):
    rpm = {28: 0.2129, 26: 0.1339}[awg]          # ohm/m (rho = 0,017241 ohm.mm2/m, IEC 60028)
    rline = rpm * lm / 2                          # 2 conducteurs en parallèle (broches 1+6 / 2+5)
    lline = 0.35e-6 * lm                          # 0,35 uH/m par sens (hypothèse câble plat)
    n = 's5_hotplug_%gm_awg%d_esr%g_rf%g' % (lm, awg, esr, rf2)
    jobs.append((n, f"""* S5 branchement à chaud d'un module (22 uF + SMBJ15A) au bout de {lm} m AWG{awg}
{TVS15}
VT ten 0 12
RT ten n12 0.02
CT n12 0 10u
RF2 n12 vb {rf2}
* module M1 déjà branché : 1 m AWG{awg}, 22 uF, 0,3 A
RA1 vb a1 {rpm/2:.4f}
LA1 a1 m1 0.35u
CA m1 cab 22u IC=12
RCA cab 0 0.005
IA m1 0 0.3
* nouveau module branché à t = 1 us
S1 vb c1 ctl 0 SW1
.model SW1 SW(RON=10m ROFF=1e9 VT=0.5 VH=0.1)
Vctl ctl 0 PWL(0 0 1u 0 1.001u 1)
RL1 c1 c2 {rline}
LL1 c2 m12 {lline}
CM m12 cma 22u IC=0
RCM cma 0 {esr}
DT 0 m12 DSMBJ15A
RG m12 0 1k
.ic V(vb)=11.9 V(n12)=11.99 V(m1)=11.85
.tran 2n 200u 0 2n UIC
.meas tran vpk MAX V(m12)
.meas tran vpk_m1 MAX V(m1)
.meas tran vmin_m1 MIN V(m1) FROM=1u TO=200u
.meas tran vmin_bus MIN V(vb) FROM=1u TO=200u
"""+".end\n"))
if __name__ == '__main__':
    with ProcessPoolExecutor(max_workers=2) as ex:
        res = list(ex.map(run, jobs))
    bad = [(n, rc) for n, rc, m in res if rc != 0 or not m]
    out = {n: m for n, rc, m in res}
    json.dump(out, open('resultats_spice.json', 'w'), indent=1)
    print('decks', len(res), 'echecs', bad)
