# Carte 001 - Vérification indépendante n° 2 du routage V2 (après reprise n° 2) - 17.12.2026

Vérificateur : Sonnet (high), SANS MCP, lecture seule. Travail dans `COORD\001\routage_v2\verif_2\` (copies ; scripts `v2_*.py` : py_compile 0, pyflakes = imports inutilisés seulement, exécutés pour de vrai). Aucun fichier du projet modifié, aucun `*.lck` dans la carte 001 (les `.lck` trouvés sont ceux de 005, 999 et une copie de 004).

**VERDICT : criteres_ok = FALSE.** Le routage (critères 1, 3, 4, 7, 8 pour la partie routage) est conforme. Le critère 2 est conforme au plan mais avec une réserve forte (boucles J7/J8). Le critère 6 (sérigraphie) n'est pas rempli : le double « 48V » de TP6 est toujours là, et trois des nouvelles légendes de la reprise 2 sont posées sur des pistes. Aucun de ces défauts n'est électrique.

Fichier contrôlé : `001_Controlleur_PWM.kicad_pcb`, SHA-256 `908B4A83B8C326D7D06F79A4FC91D986242D2ED25EF64EE397A90B79A9037A6C` (1 069 876 o), identique avant et après tous mes contrôles et rendus, identique à la fin annoncée par la reprise 2. `.kicad_pro` `C4CEE5C1…17F4`, `.kicad_sch` `5F15980C…EB70`, `.kicad_dru` `B4D1774F…AE83`, `fp-lib-table`, `sym-lib-table` : identiques (SHA) à `_sauvegarde_2026-12-16_avant_routage_v2` et à `_sauvegarde_2026-12-16_avant_reprise_v2_2`.

## FAITS (mesurés par moi)

### (1) Angles, coudes, segments courts : OK
- `angles_pistes.py` sur le fichier du projet, tolérance 0,5 deg puis 0,01 deg : 422 segments, 0 hors 45 deg, 0 coude aigu, 0 coude hors 45 deg, 0 arc, 13 segments < 0,3 mm.
- Segments < 0,5 mm (mon script `v2_courts.py`, `courts.txt`) : 20. 17 ont au moins une extrémité dans une pastille ou un via (un seul coude réel). 3 sont entre deux coudes, tous de 0,283 mm : DB1 (166,8 ; 93,2), AUX1 (163,2 ; 87,2), THR (153,0 ; 97,4), chacun à la sortie d'une pastille fine du TQFP U3 (exception admise). Aucun segment < 0,5 mm entre deux coudes ailleurs.
- Coudes à 90 deg visibles : DIR et VDD seulement (justifiés dans le plan), vérifiés au rendu.

### (2) Détours : conforme au plan, réserve forte
- Chaînes (script `v2_detours.py`, `detours.txt`) : après V2 184 chaînes, 1339,0 mm (avant V2 : 1368,2 mm). Aucune chaîne n'est plus longue qu'avant. 6 chaînes dépassent 1,3 avec un excès > 2 mm, les mêmes 6 qu'avant V2 (J7 2,87 ; J8 2,16 ; RS485_A 1,51 ; J5 F.Cu 1,32 ; GND 1,49 ; VDD 1,41), toutes conservées de la topologie d'origine et raccourcies ou égales.
- Mon propre A* octilinéaire sur grille 0,25 mm (`v2_astar*.py`, `astar*.txt`, obstacles = cuivre des autres nets avec 0,2 puis 0,3 mm d'isolation, bord à 0,5 mm) : le plan justifie les boucles J7/J8 par un plus court chemin de 49,2 et 36,3 mm, valable seulement en B.Cu. Mesure : J7.1 -> via existant (131,485 ; 103,965) en F.Cu seule, sans nouveau via : 26,6 mm (26,9 à 0,3 mm) pour 14,9 mm à vol d'oiseau ; J8.1 -> via existant (130,3 ; 103,5) : 28,7 mm (28,9). Longueur routée actuelle : J7 62,5 mm (59,1 en B.Cu + 3,4 en F.Cu), J8 48,0 mm. Les boucles de Nathanaël (boucle autour de la colonne des embases) sont donc un détour d'un facteur 1,7 à 2,2 par rapport à un chemin F.Cu libre qui réutiliserait les vias déjà posés. Elles respectent la règle « même couche que la piste remplacée ».
- HYPOTHESE : mon A* ignore le plan de masse et la CEM ; il prouve qu'un chemin libre existe, pas qu'il est préférable. C'est une décision de topologie (Nathanaël : « la conception est pas mal, attentif aux angles » mais aussi « pas de contournements super longs »). Aucune retouche n'est demandée par ce rapport ; question posée en recommandation.

### (3) Netlist, ERC, DRC : OK
- `netcompare.py` : 0 différence (72 composants, 229 pastilles, 71 nets).
- `drc_copie.py` règles du projet (canari OUI 117/117, refill, parité) : 17 avertissements (16 `silk_over_copper` : 15 traits d'empreintes F1/F2/F3/D3/C6/U1 + le 2e « * » de U2 ; 1 `lib_footprint_mismatch` U4), **0 erreur, 0 non connecté, parité 0**. ERC : 0 erreur, 1 avertissement (`lib_symbol_mismatch` #FLG01). Aucun texte de carte dans les avertissements.
- `drc_copie.py` avec `audit_JLC.kicad_dru` : 65 (6 `courtyards_overlap` J2-J8 = D-001-08, 42 `silk_overlap` tous entre traits de J2-J8 = D-001-09, 16 `silk_over_copper`, 1 `lib_footprint_mismatch`), 0 non connecté, **0 violation cuivre / perçage**. Aucun des 42 `silk_overlap` ne concerne un texte de la reprise 2.
- `pcbcheck.py --card 001` : 24 violations ; `pcbcheck_derog.py` : 24 couvertes, **0 non couverte**, code 0. 8 TP présents, TP requis (GND, VDD, +12V/VBUS, A, B, +48V) présents. Isolation 48 V : aucune erreur DRC (U11 0,60 mm).

### (4) Corrections du 16.12 conservées : OK
- `diff_pcb` reprise_v2_2 -> projet : +18 `gr_text`, -1 `gr_text`, rien d'autre. avant_routage_v2 -> projet : segments 534 -> 422, vias 118 -> 117 (+6 -7), 2 empreintes modifiées (TP3, TP8 déplacés), +19 textes (reprise 2 + J10). Contre la sauvegarde générale : +3 TP, +4 arcs +4 lignes de contour concentriques aux M3, +146 polygones (logo, E2/E3), largeurs, vias, textes du 16.12 : tout est là.
- Largeurs : `v2_largeurs.py` : 0 net dont le jeu de largeurs diffère de l'avant-V2 ; contre l'origine 39 nets élargis (0,3 -> 0,508 / 0,381 ; 1,0 -> 1,27), aucun plus fin. Histogramme 0,508 : 373 / 0,381 : 9 / 1,27 : 39 / 1,0 : 1 (D-001-04). Vias 0,7/0,3 : 105 ; 0,8/0,4 : 10 ; 1,0/0,5 : 2.
- `diff_sch` contre l'origine : seulement +3 TP (6-8), +3 labels, +3 notes, valeur de U3, rectangle ; `.kicad_sch` identique à la sauvegarde avant V2 (aucun symbole retiré). Board Setup (`.kicad_pro`) identique. 0 goutte (0 zone teardrop, comme l'origine). Aucune empreinte JP sur la carte. BACNAT et V1 inchangés (position, taille), fusibles et schéma de puissance inchangés, quartz OSC1/OSC2 corrigés seulement là où l'origine violait la règle (vérification 1).

### (7) Fichier = enregistré, remplissage à jour : OK
- SHA du projet 908B4A83… avant et après tous mes contrôles. `kicad-cli pcb drc --refill-zones --save-board` sur une COPIE (`verif_2\refill\`) : fichier résultant octet pour octet identique (SHA 908B4A83…) : remplissage à jour, rien à recopier. 0 `*.lck` dans la carte 001. (Le DRC de cette copie sans `fp-lib-table` remonte 14 `lib_footprint_issues` : artefact de ma copie, pas du projet.)

### (8) Visuel : routage OK, sérigraphie à corriger
Rendus `verif_2\photos\001_v2v2_vue_PCB_dessus/dessous.png` et `001_v2v2_3D_dessus/dessous.png`, zooms `photos\zooms\` (T_ICSP, T_J9, T_J2J8, T_J10, T_TP6, B_U3, B_U1, B_gauche, B_haut), tous regardés. Face B : routage propre et esthétique partout (faisceaux U3 en éventail à 45 deg, sorties U1 / U2 nettes, boucles J7/J8 en rails parallèles réguliers autour de la colonne des embases, quartz symétrique, aucun angle aigu, aucun zigzag). Face F : routage propre ; la gêne vient des textes (voir 6).

### (5) Borniers : OK avec réserves
- **J10** (seul bornier à vis) : titre « BATTERIE 48 V » (1,5/0,25), « VIS GAUCHE : 0V (-) » et « VIS DROITE : +48V (+) » (1,2/0,2), à droite du corps, hors pastilles, visibles après montage (rendu 3D). Exact au schéma et au PCB : pastille 1 carrée à gauche = GND_BAT, pastille 2 à droite = +48V_IN ; note du schéma « J10 : 2 = +48 V batterie, 1 = GND_BAT ». Réserves : le libellé est à 14-30 mm des vis, « gauche / droite » suppose la carte lue dans le sens du dessin (rien ne le dit sur la carte) ; « VIS DROITE » a 3 vias GND sous son texte (le tracé de « (+) » est touché par un point de via au rendu) et ne laisse que ~1,1 mm au bord de la carte (estimé).
- **J2-J8** : titre « RECEPTEUR J2-J8 », légende de colonnes « GND 5V SIG » au-dessus des embases (cohérente : pastille carrée = SIG = net AUXn/STR/THR, milieu = VDD, gauche = GND ; J2 : broche 1 non connectée), noms de rangée (valeurs d'empreintes) à gauche, fonctions dans une table séparée (STR:VOLANT, THR:ACCEL., AUX1:PHARES, AUX2:AV/AR, AUX3:AILERON, AUX4:URGENCE, BATT/PROG:5V) fidèle à la note du schéma (« AUX2 : avant / arrière », « AUX4 : INT0 : arrêt d'urgence »...). Réserve : la table est à 10-30 mm des embases ; la colonne de droite de la table (x 145-155) est traversée à gauche par une piste VDD verticale.
- **J1 (ICSP)** : « 1=RESET 2=5V 3=GND 4=PGD 5=PGC » : exact (pastilles : 1 RESET, 2 VDD, 3 GND, 4 DB0, 5 DB1 ; broche 6 non connectée, non écrite). **J9 (RJ12)** : « 1,6=12V 2,5=GND 3=A 4=B » : exact (1 et 6 VBUS, 2 et 5 GND, 3 RS485_A, 4 RS485_B ; VBUS = 12 V d'après la note du schéma). Tailles 1,0/0,15, aucun texte sur une pastille (DRC et mon calcul). Mais voir (6) : ces deux légendes sont posées sur des pistes.

### (6) Sérigraphie : NON REMPLI
- **TP6 « 48V » double (D-R9-1)** : toujours deux textes collés, l'un cuivre (136,5 ; 130,0), l'autre sérigraphie (135,0 ; 132,1) qui mord le disque de C14 ; visible sur les rendus 2D et 3D (T_TP6.png). Non corrigé : le MCP ne sait pas le faire (à la main : 2 minutes, voir `A_FAIRE_A_LA_MAIN.md`).
- **Légendes posées sur des pistes ou des vias** (mon script `v2_texte_pistes.py`, `texte_pistes.txt`, confirmé aux zooms) : « ICSP:1=RESET 2=5V / 3=GND 4=PGD 5=PGC » (x 139,8-154,2 ; y 79,5-82,0) : sous le texte passent 5 segments (VDD, RS485_B) et 3 vias (VDD 140,6 ; 80,3, RS485_B 144,0 ; 80,1, GND 153,3 ; 80,7) : « P:1=R » est barré par un via et un tracé ; « J9 1,6=12V / 2,5=GND / 3=A 4=B » : traversé par les pistes VBUS, RS485_A et VDD (6 segments) et un via GND, « 5=GND » et « 12V » sont coupés par une diagonale ; « AUX3:AILERON / AUX4:URGENCE / BATT/PROG:5V » : leur début est traversé par une piste VDD verticale et un via GND (154,4 ; 101,8). Ils restent déchiffrables mais ne sont pas « propres ». Marge de lisibilité à rétablir en les déplaçant dans un vide de cuivre ou en les ajoutant sur la face libre.
- Tête de vis M3 haut-droit (184 ; 75), rayon 3,5 mm : le « 1 » de « 001_Contrôleur_PWM V1 » entre dans le disque (distance bord du texte - centre 2,4 mm) : texte à ne pas déplacer, SIGNALE. Marges faibles non modifiées : « VDD » de TP3 (0,3 mm) et « BUS RS-485 » (0,3 mm) ; « ICSP » 0,7 mm. Les 18 textes de la reprise 2 sont tous hors des disques M3.
- Aucun texte de carte sur une pastille, aucun recouvrement texte-texte, hauteurs >= 1,0 / traits >= 0,15 partout.

## ECARTS (à corriger pour passer à TRUE)
1. **TP6** : retirer le 2e « 48V » (sérigraphie 135,0 ; 132,1) ou le superposer au texte cuivre (136,5 ; 130,0) ; à la main (pas faisable par le MCP, voir MCP_CAPACITES). Puis remplir, enregistrer, `drc_copie.py`.
2. **Légendes ICSP, J9 et colonne droite de la table J2-J8** : les déplacer hors des pistes et des vias (vides de cuivre : par ex. sous « RECEPTEUR J2-J8 » à gauche de x 144, ou à droite de J9 entre x 178-188 y 99-103 à vérifier au DRC), ou les poser en F.SilkS sur du cuivre plein sans trait de piste. Faisable par le MCP (`add_board_text` / déplacement de texte de carte), avec rendu + DRC `silk_overlap` / `silk_over_copper` avant de valider.
3. Réserve (2) : décision de Nathanaël sur les boucles J7/J8 (voir recommandations).

## HYPOTHESES / LIMITES
- Largeur de texte estimée à 0,85 x hauteur par caractère (calibrée sur les rendus) : intersections texte-piste à ±0,3 mm près, confirmées visuellement aux zooms.
- Mon A* : grille 0,25 mm, bord à 0,5 mm sans prise en compte des coins arrondis, pastilles en rectangles ou cercles, plan de masse ignoré, vias à 0,1 mm de marge supplémentaire : il montre l'existence d'un chemin libre, pas sa qualité.
- « 5V » = net VDD : la note du schéma dit « alim 5V » pour BATT/PROG ; tension non mesurée.
- ERC et DRC lancés par `kicad-cli` 10.0.8 (le MCP n'est pas utilisé).

## RECOMMANDATIONS
1. Corriger TP6 à la main (2 min), puis relancer remplissage et DRC.
2. Une reprise courte de sérigraphie (MCP) pour déplacer les 3 légendes sur des pistes (item 2), avec contrôle par rendu.
3. Question à Nathanaël : accepter les boucles J7/J8 (62,5 et 48,0 mm) ou autoriser un chemin en F.Cu de ~27-29 mm réutilisant les vias existants (31 et 20 mm de cuivre gagnés) ? Ce n'est pas un défaut de la V2 tant que la règle « même couche » prime.
4. Ne pas refaire de passe de routage : critères 1, 3, 4, 7 satisfaits.

Fichiers : `verif_2\angles.json`, `netcompare.json`, `pcbcheck.json/.txt`, `pcbcheck_derog.json`, `drc_projet\`, `drc_jlc\`, `refill\`, `diff_pcb_vs_avantV2/reprise2/origine.json/.txt`, `diff_sch_vs_origine.json`, `detours.txt`, `astar*.txt/.json`, `courts.txt`, `texte_pistes.txt`, `m3_textes.txt`, `textes.txt`, `photos\` et `photos\zooms\`.
