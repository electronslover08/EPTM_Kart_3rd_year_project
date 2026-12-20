import subprocess, re, json, stim
W = {'STR':1500,'THR':1000,'AUX1':2000,'AUX2':1234.4,'AUX4':1750}
cas = {
 'A_fronts_montants_simultanes': (W, None),
 'B_voies_decalees_sequentielles': (W, {'STR':0,'THR':2100,'AUX1':4200,'AUX2':6300,'AUX4':8400}),
 'C_tout_simultane_1500us': ({k:1500 for k in W}, None),
}
addr = {'STR':0x20,'THR':0x22,'AUX1':0x24,'AUX2':0x26,'AUX4':0x28}
mod = {'STR':'CCP1 (RC2)','THR':'CCP2 (RC1)','AUX1':'INT2 (RB2)','AUX2':'INT1 (RB1)','AUX4':'INT0 (RB0)'}
res = {}
for nom, (w, off) in cas.items():
    stim.script(w, f'{nom}.stc', off)
    out = subprocess.run(['timeout','120','gpsim','-i','-c',f'{nom}.stc'],stdin=subprocess.DEVNULL,capture_output=True,text=True).stdout
    mem = {int(a,16): int(v,16) for a, v in re.findall(r'\[(0x[0-9a-f]+)\] = (0x[0-9a-f]+)', out)}
    nf = int(re.search(r'nframes = (0x[0-9a-f]+)', out).group(1), 16)
    r = {'trames_envoyees': nf}
    for k, a in addr.items():
        ticks = mem[a] | mem[a+1] << 8
        attendu = round(w[k]*5)
        r[k] = dict(module=mod[k], attendu_pas=attendu, mesure_pas=ticks,
                    erreur_us=round((ticks-attendu)*0.2, 1),
                    erreur_pct_course_1000us=round((ticks-attendu)*0.2/1000*100, 2))
    rx = [mem[a] for a in range(0x30, 0x3B)]
    tx = [0xA5] + [mem[a] for a in range(0x20, 0x2A)]
    r['UART_bouclage_identique'] = rx == tx
    res[nom] = r
json.dump(res, open('../simE_resultats.json','w'), indent=1, ensure_ascii=False)
print(json.dumps(res, indent=1, ensure_ascii=False))
