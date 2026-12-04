# Simulation de fonctionnement — 001_Controlleur_PWM (2 décembre 2026, alimentation refaite le 3 décembre 2026)

Objectif : vérifier, bloc par bloc et au pire cas, que la carte routée **fonctionne** électriquement et que le PIC peut faire son travail avec le brochage choisi.
Les simulations du routage (diaphonie, retards, RS-485 sur câble) sont dans `..\simulation_routage_v2\`.

## Résumé

| Bloc | Résultat | Verdict |
|---|---|---|
| Alimentation 48 V : branchement de J10 sur C14 (S3a, 24 cas) | crête 65,9 V maxi (< 100 V) ; I²t ≤ 3,03 A²s = 9 % de F3 T3,15 A (33,7 A²s) | ✅ |
| Inversion de polarité sur J10 (S3b) | D2 bloque 55,25 V, fuite 38 nA, +48V reste à 0 V | ✅ |
| Surtension de source contre D3 (S3c, 12 cas) | < 100 V tant que I(D3) ≤ 20,7 A (SMCJ58A) ; ≤ 41 A avec la SMDJ58A montée | ⚠️ dépend d'un freinage régénératif (hypothèse) |
| TEN 60-4812WIN (S4, calcul) | 1,19 A à 54,6 V, 2,0 A à 32,5 V (60 W) ; 18–75 V couvre 32,5–54,6 V | ✅ |
| Bus 12 V, branchement à chaud d'un module (S5, 32 cas) | crête 13,5 V (< 28,8 V) ; module voisin ≥ 6,85 V pendant quelques µs | ✅ |
| 5 V local (S6, calcul) | 60 mA côté 12 V = 5 % de F1 T1,25 A ; 128 mA = 6,4 % du TSR 2 | ✅ |
| Entrées PWM (récepteur 3,0–5,0 V, VDD 4,17–5,25 V) | marge ≥ 1,0 V sur le 74HCT541, ≥ 0,83 V sur le PIC ; décalage de largeur constant de 0,54 à 0,72 µs | ✅ |
| Quartz 20 MHz, C1 = C2 = 22 pF | démarre si gm ≥ 3 mA/V ; marge ×5 si gm ≥ 5 mA/V (contre 3,2 mA/V avec 15 pF) | ⚠️ gm non publié ; à choisir au montage |
| PIC : capture STR/THR (CCP1/CCP2) | 0 pas d'erreur (pas de 0,2 µs) | ✅ |
| PIC : AUX1/AUX2/AUX4 sur INT2/INT1/INT0 | 0 µs si les voies sont décalées ; −10,8 µs au pire si les fronts montants sont simultanés (1,08 % de la course) | ✅ pour des voies tout-ou-rien |
| EUSART1 115 200 Bd + DIR | 11 octets sur 11 identiques en bouclage | ✅ |

## A et B — Alimentation 48 V → 12 V → 5 V (`sim_alim_48V.py`, résultats dans `decks_48V\`)

**Remplacent** les anciens blocs A (topologie J10 → F1 → VDD sans régulateur) et B (protection P-MOS) du 2 décembre : `sim_alim.py`, `sim_defauts.py`, `simA_*` et `simB_*` décrivent une carte qui n'existe plus. Ils sont gardés pour l'historique.

**Chaîne actuelle :** J10 → F3 T3,15 A → D2 STPS5H100B → `+48V` (C14 220 µF / 100 V, D3 SMDJ58A) → U5 TEN 60-4812WIN → `+12V` → F2 T1,6 A → `VBUS` (J9) et F1 T1,25 A → U6 TSR 2-2450 → `VDD`.

**Modèles :**
- D2 : Schottky, VF 0,73 V à 5 A (fiche ST).
- D3 : diode avec BV = VBR max 71,2 V et RS = (VC − VBR) / Ipp ; modèle écrit pour la SMCJ58A (1,39 Ω), la SMDJ58A montée a 0,70 Ω : les crêtes de surtension sont un majorant.
- TEN 60 : charge à puissance constante 60 W / 0,92 = 65,2 W, coupure sous 16 V (UVLO typ. de la fiche).
- Batterie : 54,6 V (4,2 V/cellule) et 55,25 V (4,25 V/cellule), résistance de source 20–300 mΩ, inductance 0,5–3 µH.

**Résultats :**
- Appel de courant : pic de 383 A au pire (20 mΩ), I²t ≤ 3,03 A²s, crête sur `+48V` ≤ 65,9 V.
- Inversion : D2 tient 55,25 V en inverse (VRRM 100 V, marge 44,75 V).
- Surtension : 120 V / 0,5 Ω donne 105,5 V avec la SMCJ58A ; 100 V atteints seulement à 41 A avec la SMDJ58A.
- Bus 12 V : aucun écrêtage de la SMBJ15A des modules n'est nécessaire (crête 13,5 V), la résistance de F2 amortit le circuit LC.

**Non simulé :** découplage réel du TEN 60, freinage régénératif réel du BAC-0501, thermique de D2 et du TEN 60.

## C — Quartz 20 MHz (`sim_quartz.py`, `simC_resultats.json`)

**Hypothèses du modèle :**
- Modèle BVD : R1 = 40 Ω, Cm = 18 fF, C0 = 5 pF.
- 5 pF par broche.
- Amplificateur : gm saturé, Ro = 10 kΩ, Rf = 1 MΩ.

**Résistance négative avec 22 pF :**
- gm = 1 mA/V → −41 Ω. Le quartz ne démarre pas en transitoire.
- gm = 3 mA/V → −131 Ω. Il démarre en < 1 ms.
- gm = 5 mA/V → −216 Ω.

**Avec 15 pF :** gm = 3 mA/V → −193 Ω.

Microchip a testé ses PIC18 à 20 MHz avec 15 pF (tableau de choix des condensateurs). C1 et C2 sont des 0805 : la valeur se choisit au montage et ne change rien au PCB.

**Fréquence :** CL effectif 13,9 pF, soit +85 ppm avec un quartz spécifié à 18 pF. L'UART tolère environ 20 000 ppm.

## D — Entrées PWM (`sim_entrees.py`, `simD_resultats.json`)

Chaîne : récepteur (fronts de 500 ns) → pull-down 10 kΩ → 74HCT541 → 1 kΩ → 100 pF + 5 pF → entrée trigger de Schmitt du PIC (0,8·VDD / 0,2·VDD).

**Résultat (12 combinaisons) :**
- La largeur est toujours bien lue.
- Le décalage dépend seulement de l'amplitude : +0,54 µs à 3,0 V, +0,72 µs à 5,0 V. Il est constant et se compense par étalonnage.
- À VDD = 4,17 V, le HCT541 est hors datasheet (4,5 V minimum), même si le modèle fonctionne encore.

## E — PIC avec firmware de test (`fw\`, `simE_resultats.json`)

**Firmware :** `fw\test_pwm.asm` (gpasm). Il assemble sans erreur pour le PIC18F45K22 (`-D__18F45K22`, DIR sur RD5) et pour le PIC18F26K22.

**Simulation :** gpsim 0.32 ne connaît pas le 45K22. La simulation tourne donc sur le PIC18F26K22, de la même famille K22 : mêmes CCP, Timer1, EUSART et INT. Il lui manque le PORTD, donc AUX3 (RD1/CCP4) et DIR (RD5) ne sont pas simulés. DIR est remplacé par RA0.

**Configuration du firmware :**
- Timer1 à Fosc/4 = 5 MHz, soit un pas de 0,2 µs.
- Capture sur les deux fronts pour CCP1/CCP2.
- Changement de front + lecture de TMR1 pour INT0/1/2.
- Trame 0xA5 + 5 × 16 bits envoyée par EUSART1 avec DIR, en bouclage TX→RX.

| Cas | STR (CCP1) | THR (CCP2) | AUX1 (INT2) | AUX2 (INT1) | AUX4 (INT0) | UART |
|---|---|---|---|---|---|---|
| A : fronts montants simultanés | 0 | 0 | −10,8 µs | −7,8 µs | −4,8 µs | 11/11 |
| B : voies décalées | 0 | 0 | 0 | 0 | 0 | 11/11 |
| C : tout simultané (1500 µs) | 0 | 0 | +3,2 µs | +2,4 µs | +1,6 µs | 11/11 |

**Conclusion :** les voies proportionnelles doivent être branchées sur STR (CCP1), THR (CCP2) ou AUX3 (CCP4). Les voies tout-ou-rien (arrêt d'urgence, avant/arrière, phares) peuvent aller sur AUX1/AUX2/AUX4 : 11 µs d'erreur ne comptent pas face à un seuil de ±250 µs.

**Limite :** gpsim ne modélise pas les registres ANSEL. Dans le vrai PIC, les broches sont analogiques au reset : le firmware doit mettre ANSELB et ANSELC à 0 (déjà fait dans `test_pwm.asm`) et régler `PBADEN = OFF`.

## Ce que la simulation ne couvre pas

- Les empreintes contre les vraies pièces : RJ12, porte-fusibles, J10, HC49-SD, électrolytique.
- L'orientation du connecteur ICSP RJ12 par rapport au câble de l'ICD3.
- Le courant réel du récepteur, ses niveaux de sortie et la tension du 5 V du kart en charge.
- Le gm réel de l'oscillateur HS-HP du PIC.
- L'ERC et le DRC dans KiCad 10 (à lancer dans KiCad).

## Fichiers

- `sim_alim_48V.py` : alimentation actuelle (blocs A et B), relancer avec `python sim_alim_48V.py` (ngspice requis, 69 decks, environ 6 s).
- `sim_quartz.py`, `sim_entrees.py` : relancer avec `python sim_xxx.py` (ngspice requis). Relancés le 03.12 : résultats identiques.
- `sim_alim.py`, `sim_defauts.py` : périmés (ancienne alimentation), gardés pour l'historique.
- `fw\test_pwm.asm`, `fw\stim.py`, `fw\run_all.py` : relancer avec `python run_all.py` (gputils et gpsim requis).
- `*_resultats.json` : résultats bruts.
