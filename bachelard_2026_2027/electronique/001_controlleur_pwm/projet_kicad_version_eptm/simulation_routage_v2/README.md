# Simulation du PCB re-routé (routage prudent) — 001_Controlleur_PWM, 2 déc. 2026

Les parasites viennent du routage réel : longueurs mesurées dans le `.kicad_pcb`. L et C par unité de longueur sont calculés par un solveur de champ 2D : piste de 0,3 mm sur du FR4 de 1,53 mm (εr 4,5), au-dessus du plan GND TOP.

| Grandeur | Valeur |
|---|---|
| C, piste seule | 44,3 pF/m |
| L, piste seule | 694 nH/m |
| Z0, piste seule | 125 Ω (formule de Hammerstad : 129 Ω) |
| Paire de pistes à 0,5 mm (écart minimal du nouveau routage) : C mutuelle | 14,7 pF/m |
| Paire de pistes à 0,5 mm : M mutuelle | 266 nH/m |

Pour relancer : `ngspice -b <fichier>.cir`. Les modèles des circuits intégrés sont comportementaux et utilisent des valeurs typiques ; ces hypothèses sont indiquées dans chaque `.cir`.

## Résultats

| # | Cas simulé | Résultat | Critère | Verdict |
|---|---|---|---|---|
| 1a | Voie THR : 47,7 mm d'entrée, 74HCT541, 1 k/100 pF, 17,3 mm + 2 vias jusqu'au PIC | Retard 197,7 ns (montée) et 204,9 ns (descente), dont 3,0 ns dus au PCB. Erreur de largeur : 7,16 ns, dont 0,06 ns due au PCB | Tick du timer : 200 ns | OK |
| 1b | Voie STR : 35,5 mm + 1 via en entrée, 18,6 mm + 4 vias jusqu'au PIC | Retard 199,2 ns / 206,3 ns, dont 4,5 ns dus au PCB. Erreur de largeur : 7,12 ns, dont 0,02 ns due au PCB | 200 ns | OK |
| 2 | Diaphonie, borne supérieure : le plus long parallèle du routage (3,4 mm à 0,5 mm) appliqué entre deux entrées récepteur, voie victime débranchée | ±0,023 V (fronts de 10 ns), ±0,027 V (fronts de 2 ns). Premier routage : ±0,28 V | VIL max du 74HCT541 = 0,8 V | OK : marge de 0,77 V |
| 3 | Diaphonie de DB0 (PGD) vers /MCLR : 1,1 mm à 0,5 mm, ICSP débranché | /MCLR entre 4,994 V et 5,006 V (±6 mV) | VIL = 1,0 V | OK |
| 4 | RS-485, câble de 5 m à 120 Ω, deux terminaisons, 115,2 kbit/s et 1 Mbit/s | +2,26 V / −1,84 V en bout de câble | Seuil du récepteur : ±0,2 V | OK |
| 4b | RS-485, une seule terminaison | +3,10 V / −2,53 V ; 1,94 V au plus bas pendant les réflexions | ±0,2 V | OK |
| 5 | Bus RS-485 au repos (polarisation R3/R4/R5) | 0,53 V avec 1 terminaison, 0,31 V avec 2 | ≥ 0,2 V | OK |

Note : dans le premier rapport, /MCLR à 4,76 V au minimum comprenait un artefact de démarrage de la simulation. Ce cas est maintenant mesuré après la stabilisation du circuit.

## Calculs (calculs.json)

**Courant et échauffement :**
- VBUS à 1 A, de J10 à J9 : chute de 22,8 mV dans le cuivre.
- VDD à 100 mA, de J10 au point le plus éloigné : chute de 9,2 mV.
- Une piste de 1,0 mm à 1 A chauffe de 1,4 °C ; elle supporte 2,39 A pour +10 °C (IPC-2221).
- La résistance des fusibles n'est pas comptée ; elle se trouve dans leur fiche technique.

**Découplage du PIC :**

| Liaison | Longueur |
|---|---|
| U3-28 → C4 (VDD) | 3,2 mm |
| U3-29 → C4 (GND) | 8,0 mm |
| U3-7 → C3 (VDD) | 8,7 mm |
| U3-6 → C3 (GND) | 4,1 mm |

Aucun via sur ces liaisons.

**Quartz :** pistes de 13,0 mm (OSC1) et 6,6 mm (OSC2), sans via. Capacité de charge vue par Y1 : 13,9 pF, en supposant 5 pF par broche du PIC. Si Y1 est spécifié pour CL = 18 ou 20 pF, la fréquence est décalée de +87 à +119 ppm : sans effet sur l'UART ni sur la mesure PWM.
