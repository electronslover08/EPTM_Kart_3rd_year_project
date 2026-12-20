# Simulation du PCB routé — 001_Controlleur_PWM (2 déc. 2026)

Les parasites viennent du routage réel : longueurs mesurées dans le `.kicad_pcb`. L et C par unité de longueur sont calculés par un solveur de champ 2D : piste de 0,3 mm sur du FR4 de 1,53 mm (εr 4,5), au-dessus du plan GND TOP.

**Validation du solveur :** pour une piste seule, il donne Z0 = 125 Ω, contre 129 Ω avec la formule de Hammerstad, soit 3 % d'écart.

| Grandeur | Valeur |
|---|---|
| C, piste seule | 44,3 pF/m |
| L, piste seule | 694 nH/m |
| Paire de pistes à 0,2 mm : C mutuelle | 24,3 pF/m |
| Paire de pistes à 0,2 mm : M mutuelle | 364 nH/m |

Pour relancer : `ngspice -b <fichier>.cir`. Les modèles des circuits intégrés sont comportementaux et utilisent des valeurs typiques ; ces hypothèses sont indiquées dans chaque `.cir`.

## Résultats

| # | Cas simulé | Résultat | Critère | Verdict |
|---|---|---|---|---|
| 1 | Voie THR complète : 44,9 mm d'entrée, 74HCT541, 1 k/100 pF, 26,6 mm + 2 vias jusqu'au PIC | Retard 198,5 ns (montée) et 205,6 ns (descente). Le PCB ajoute 3,8 ns par rapport au même circuit sans pistes. Erreur de largeur d'impulsion : 7,09 ns, dont 0,01 ns due au PCB | Résolution du timer à Fosc/4 = 200 ns | OK : le PCB est négligeable |
| 2 | Diaphonie de J4 vers J5 : 21,9 mm en parallèle à 0,2 mm, voie J5 débranchée (pire cas) | ±0,25 V avec des fronts de 10 ns ; ±0,28 V avec des fronts de 2 ns | VIL max du 74HCT541 = 0,8 V | OK : 0,52 V de marge |
| 3 | Diaphonie de DB0 (PGD) vers RESET puis /MCLR : 27 mm à 0,2 mm, ICSP débranché | /MCLR descend au minimum à 4,76 V | VIL de /MCLR = 0,2 × VDD = 1,0 V | OK : pas de reset parasite |
| 4 | RS-485, câble de 5 m à 120 Ω, deux terminaisons, 115,2 kbit/s et 1 Mbit/s | Tension différentielle en bout de câble : +2,26 V / −1,84 V | Seuil du récepteur : ±0,2 V | OK : marge de 9× |
| 4b | RS-485, une seule terminaison (celle de la carte) | +3,10 V / −2,53 V ; 1,94 V au plus bas pendant les réflexions | ±0,2 V | OK |
| 5 | Bus RS-485 au repos, R3/R4 de 390 Ω, R5 de 120 Ω, 31 charges unitaires | 0,53 V avec 1 terminaison ; 0,31 V avec 2 terminaisons | ≥ 0,2 V (repos sûr) | OK |

## Calculs (calculs.json)

**Échauffement des pistes (IPC-2221, couche externe, 35 µm) :**
- 1,0 mm à 1 A : +1,4 °C. Une piste de 1,0 mm supporte 2,39 A pour +10 °C.
- VDD à 100 mA : +0,02 °C en 0,5 mm, +0,05 °C en 0,3 mm (près des broches du PIC).

**Chutes de tension dans le cuivre :**
- VBUS à 1 A, de J10 à J9 : 25,7 mV.
- VDD à 100 mA, de J10 à U2 (le plus long chemin) : 7,2 mV.
- La résistance des fusibles n'est pas comptée. Elle se trouve dans leur fiche technique.

**Quartz :**
- Capacité des pistes : 0,93 pF sur OSC1, 0,48 pF sur OSC2.
- Capacité de charge vue par Y1 : 13,9 pF, en supposant 5 pF par broche OSC du PIC.
- Si Y1 est spécifié pour CL = 18 pF ou 20 pF, la fréquence est décalée de +87 à +119 ppm. C'est sans effet sur l'UART (tolérance ±2 %) et sur la mesure PWM : 0,13 à 0,18 µs sur 1,5 ms.
- La valeur de CL de Y1 est à vérifier dans sa fiche technique.
