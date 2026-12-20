# Plan de corrections — 2026-12-16

## 0. Statut et ordre d'application

- **Statut au 16.12.2026 : aucune correction appliquée.** Le serveur MCP KiCad n'était pas chargé dans cette session (il a été ajouté à Claude Code à 11:15 : `MCP_KICAD_NON_CHARGE.md`). Toutes les corrections A sont « NON CORRIGÉ — à appliquer en phase CORRECTION ».
- Ordre des cartes : **004, 003, 002, 001**, comme le conseille la consigne. Les mesures le confirment : le 004 a 10 points MAJEURS de modifications locales ; le 001 est le plus sensible (48 V, double face) et attend la décision Q1.
- Dans chaque carte : règles (`.kicad_dru`, `.kicad_pro`) → schéma (JP2, TP, valeurs) → PCB (vias, pistes, TP, textes, sérigraphie) → easter eggs → DRC final → Gerbers JLC, implantation, BOM.
- Préalables : **KiCad fermé** (le 16.12, l'audit 001 a vu le PCB 001 ré-enregistré à 13:47, zones seules, KiCad ouvert ; `005_Contrôleur_LEDS` était ouvert à 16:07) ; aucun `.lck` ; sauvegarde locale `_sauvegarde_AAAA-MM-JJ_avant_<sujet>\`. Ne pas faire écrire Claude Desktop dans la même carte en même temps.

## 1. Cohérence entre cartes (FAITS des 4 audits)

| Point | 001 | 002 | 003 | 004 | Conclusion |
|---|---|---|---|---|---|
| Brochage RJ12 bus (1/6 = 12 V, 2/5 = GND, 3 = A, 4 = B) | ✓ (VBUS, RS485_A/B) | ✓ | ✓ | ✓ | identique ; seul le nom des nets du 001 diffère |
| RJ12 programmation J1 (RESET, VDD, GND, DB0, DB1, NC) | ✓ | ✓ | ✓ | ✓ | identique |
| Terminaison | maître : R5 120 Ω permanente + polarisation R3/R4 390 Ω (A−B = +0,667 V) | JP2 SolderJumper ✓ | JP2 SolderJumper ✓ | **R5 permanente** | ajouter JP2 sur le 004, même empreinte et même symbole (`Jumper:SolderJumper_2_Open`) |
| Empreinte de TP `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` | présente | **absente** | **absente** | **absente** | copier `lib_TestPoint` du 001 dans les 3 projets (`${KIPRJMOD}`) et l'ajouter au `fp-lib-table` |
| TP « 12 V du bus » | `+12V` (TP7) | `BUS_12V_F` | `BUS_12V_F` | `BUS_12V_F` | toujours après le fusible F2 |
| Valeur du PIC | à vérifier | `PIC18F45K22-IP` ✗ | ✗ | ✗ | corriger en `PIC18F45K22-I/PT` (TQFP-44, DS40001412G p. 537) |
| Règles plus fines que JLC (trou–cuivre, trou–trou, texte, sérigraphie) | ✗ | ✗ | ✗ | ✗ (+ pas de `.kicad_dru`) | même `.kicad_dru` unifié sur les 4 cartes (§ 2) |
| Trou–cuivre minimal mesuré | 0,5485 | 0,477 | ≥ 0,35 | 0,400 (avec vias 0,7) | **0 violation à 0,35 → R11 passe à 0,35 mm** (arbitrage A8) |

## 2. Arbitrages du chef de projet

1. **`.kicad_dru` unifié** (les 4 cartes ; texte, LF, sauvegarde avant) : base `scripts\audit_UNIFIE.kicad_dru`, avec quatre changements trouvés par les audits :
   - **U04 trou–cuivre = 0,35 mm** (0 violation sur les 4 cartes) ;
   - **U12/U13 réécrites** : `intersectsCourtyard('U3')` ne filtre pas la face et exempte des pistes entières loin du TQFP (FAIT 001 et 004). Pastilles : `A.memberOfFootprint('U3')` ; pistes : `A.intersectsFrontCourtyard('U3')` (ou `Back` sur le 001 si U3 est en B.Cu) ;
   - **001** : règles J01/J02 (courtyard −1,1 mm, sérigraphie −1,0 mm) limitées aux paires J2–J8 (embases au pas de 2,54 mm, voulu) ; fichier testé : `001\audit_travail\dru\001_PROPOSE.kicad_dru` ;
   - **exception RJ12** : la piste B entre les deux rangées de broches RJ12 donne 0,256 mm sur le 004. Recommandé : réduire ces 5 segments à 0,40 mm, ce qui rend 0,30 mm (décision Q). Vérifier le même passage sur 002 et 003.
2. **`.kicad_pro`** (Board Setup, par le MCP si possible, sinon `A_FAIRE_A_LA_MAIN.md`) : `min_hole_clearance` 0,35, `min_hole_to_hole` 0,50, texte 1,0/0,15, `min_silk_clearance` 0,15, trait de sérigraphie par défaut 0,15, classe Default 0,508/0,30 et via 0,7/0,3 (sauf 001 tant que Q1 est ouverte).
3. **Largeurs du 001 (Q1)** : la recommandation reste la **dérogation** (courants ≤ 162 mA sur des pistes de 0,30 mm qui admettent 1,0 A ; JLC fabrique 0,10 mm). Si Nathanaël la refuse, l'audit 001 a chiffré l'élargissement sur place : 341/341 segments à 0,381 mm, dont 331 à 0,508.
4. **R06 (vias à < 1,0 mm d'une pastille)** : déplacer ce qui se déplace sans re-routage, et proposer une dérogation nommée pour le reste. Restent : 001 C02 (2 vias), 002 OSC1/SPI1_SCK (re-routage), 003 selon l'audit.
5. **003, vias 1,0/0,5 (A9 corrigé)** : `IN_OUT` et `CMD_MES` sont des nets de bornier ; `CMD_IN` (× 2) est la **boucle d'urgence** K6.5–K7.3. On garde les 4 vias en 1,0/0,5 (courant de la boucle non chiffré, question posée).
6. **Points de test** : jeu minimal partout. 002 : 11 points requis + 5 optionnels, que Nathanaël choisit. 003 : 7 points. 004 : 5 points. 001 : TP6 `+48V` et TP7 `+12V` (coordonnées dans `001\audit.md`).
7. **Textes** : 004 → `004_Contrôleur_Direction V1` + `BACNAT - JJ.MM.AAAA` ; date proposée : celle de la version corrigée (Q). 003 : nouveau nom après le renommage (étape 4). 001 et 002 : inchangés.
8. **Notes de schéma** : 002, gardées (refus de Nathanaël). 003, mêmes notes et « F1 : 150 mA » fausse (F1 = 250 mA) : question, car le refus du 11.12 ne visait que le 002.
9. **Sérigraphie de bibliothèque à 0,12 mm** (1 486 traits) : classe C ; option JLC « haute précision » à chiffrer, ou acceptation écrite (Q).
10. **Farnell** : ch.farnell.com a refusé l'accès automatisé (HTTP 403 et délais dépassés, 3 essais par carte). **Les 30 codes sont « NON VÉRIFIÉ »** ; seul `2793057` (D3 du 001) est classé FAUX, car il contredit le schéma et `bon_commande.xlsx` (2763057). À vérifier à la main avant la commande.

## 3. Décisions à reconsidérer (§ 6 de la consigne), classement final

| N° | Carte | Classement | Conclusion chiffrée (source : `NNN\audit.md`) |
|---|---|---|---|
| 6.1 | 003 | **MAJEUR** | Hors pilotage (bus 12 V perdu avec JP1 en 2-3, PIC en reset, carte non alimentée), K6/K7 restent au repos : **la boucle d'urgence reste fermée**, moteur autorisé. C8 ne tient qu'environ 1,0 ms. |
| 6.2 | 002 | INFO, NON VÉRIFIÉ | Manuel BAC-0501 introuvable (le PDF local est celui des BAC-0281/0282/0283). Faire un essai d'inversion roues levées avant tout essai en roulant. |
| 6.3 | 001 | INFO | Consommation estimée des 3 esclaves ≈ 233 mA sur le 12 V, soit 14,6 % de F2 T1,6 A. « 5 × 500 mA » est une somme de calibres de fusibles. |
| 6.4 | 001 | INFO, risque réel | Brochage symétrique : un câble plat serti pareil des deux côtés **permute A et B** (bus muet, sans dégât). Schéma de sertissage et test de continuité dans `001\audit.md`. RJ12 Amphenol 54601 signalé obsolète chez les distributeurs (indice web). |
| 6.5 | 004 | **MAJEUR** | Seul ALM remonte au PIC. Manuel CL86T p. 10 : une erreur de suivi met le driver en défaut, **l'arbre devient libre**, et le défaut ne s'efface qu'en coupant l'alimentation du driver. La prise d'origine « en butée » perd donc l'asservissement : essai au banc indispensable. |
| 6.6 | 003 | INFO, MAJEUR si 48 V | G6S-2F : 2 A sous 30 VDC, environ 1,25 A sous 48 V (lecture de courbe). Si la boucle est à 48 V, l'isolation IN_IN–IN_OUT de 0,55 mm est sous 0,60. |
| 6.7 | 003 | INFO | RB2 = entrée TTL, INT2 = entrée ST (DS40001412G p. 20, 134, 428). Le filtre de 10 ms suffit si le firmware utilise INT2IF. |


## 4. Liste A finale par carte (ordre d'application)

### Carte 004 — 004_Contrôleur_Direction (0 BLOQUANT · 10 MAJEUR · 10 MINEUR · 3 INFO)

Détail (opérations, coordonnées, critère de vérification) : `004\audit.md` § 7, même référence.

| Ordre | ID | Gravité | Où | Correction | Statut |
|---|---|---|---|---|---|
| 1 | 004-A01 | MINEUR | Schéma : #PWR01 (50,80 ; 24,13) VDD/+5V et #PWR02 (50,80 ; 41,91) GND | Ajouter #FLG01 power:PWR_FLAG sur le fil VDD a8d2b5d6 en (30,48 ; 152,40) et #FLG02 sur GND (broche de #PWR025, (49,53 ; 181,61)). Critère : ERC 0 erreur, netcompare 0. | NON CORRIGÉ |
| 2 | 004-A02 | MAJEUR | Schéma : marqueur NC uuid f563926a-e526-47c0-a6f7-b409c6a62039 en (105,41 ; 113,03), U3.5 | Supprimer ce seul marqueur et garder celui en (105,41 ; 118,11). La netlist ne change pas. | NON CORRIGÉ |
| 3 | 004-A05 | MINEUR | Schéma/BOM : U3 | Valeur → PIC18F45K22-I/PT, puis mise à jour du PCB. | NON CORRIGÉ |
| 4 | 004-A03 | MAJEUR | Schéma : R5 (177,80 ; 83,82, rotation 180°), fil 57f1cedb (177,80 ; 87,63→88,90) | Supprimer le fil 57f1cedb ; poser un label local TERM_B sur R5.1 (177,80 ; 87,63) ; ajouter JP2 Jumper:SolderJumper_2_Open (empreinte Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm) en (182,88 ; 93,98), broche 1 sur TERM_B et broche 2 sur le label global B. Nets : R5.1 = JP2.1 = /TERM_B, R5.2 = A, JP2.2 = B, comme sur le 002. | NON CORRIGÉ |
| 5 | 004-A04 | MAJEUR | Schéma : zone libre (184–192 ; 89–102) | Ajouter 5 TP (empreinte du 001), valeurs GND, VDD, 12V (net BUS_12V_F, après F2 500 mA), A et B. Aucun TP sur OSC1/OSC2. | NON CORRIGÉ |
| 6 | 004-A06 | MAJEUR | Projet : 004_Contrôleur_Direction.kicad_dru (absent) | Copier COORD\scripts\audit_UNIFIE.kicad_dru sans modification (LF), fichier déjà validé sur une copie du 004 ; U04 = 0,35 si l'arbitrage A8 est retenu (0 violation sur le 004). | NON CORRIGÉ |
| 7 | 004-A08 | MAJEUR | PCB : 45 vias (table au § 7 de l'audit, audit_travail\table_vias.md) | Passer les 45 vias à 0,7/0,3 et en déplacer 13, de 0,05 à 0,269 mm. Exemples : GND f18bcab2 (150,9 ; 81,4)→(150,8 ; 81,35) ; A 2e5ce9e7 →(151,15 ; 80,4) ; A 8a52ad19 →(154,7 ; 81,3) ; DIR df2f680e →(154,7 ; 84,0). Les pistes posées sur chaque via suivent (iso_paires_vias07_drc.json). Après correction : trou-cuivre min 0,400 mm, R06 = 0. | NON CORRIGÉ |
| 8 | 004-A07 | MAJEUR | PCB : R5 (156,0 ; 78,5) → (167,8 ; 80,2) ; JP2 en (164,3 ; 78,9) à 90° ; segments 7dbe48dd, 8f23662c, d4268d69 | 7dbe48dd → (154,5 ; 78,5)–(153,6 ; 78,5) ; supprimer 8f23662c ; d4268d69 → (156,8 ; 79,2)–(154,7 ; 81,3) ; déplacer R5 (R5.1 = /TERM_B, R5.2 = A) ; ajouter JP2 (JP2.2 = B, JP2.1 = /TERM_B). Pistes 0,508 : B.Cu B (161,9 ; 71,5→77,6) + via 0,7/0,3 en (161,9 ; 77,6) + F.Cu B jusqu'à (167,6 ; 77,6) + talon vers JP2.2 ; /TERM_B (164,3 ; 79,55)→(164,95 ; 80,2)→(166,8 ; 80,2) ; B.Cu A (163,2 ; 79,2)→(164,2 ; 80,2)→(171,3 ; 80,2) ; F.Cu A (168,8→171,3 ; 80,2). Plan vérifié en mémoire : 0 défaut. | NON CORRIGÉ |
| 9 | 004-A09 | MINEUR | PCB : segments B abff9094, b95213d6 (sous J9/J11) et DB0 9809010e, 20dc8720, f6ba2df5 (sous J1) | Passer ces 5 segments à 0,40 mm (B 0,310, DB0 0,340), avec une dérogation R01/R02 à décider (Q2). Alternative : garder 0,508 et ajouter une règle .kicad_dru RJ12 à 0,25 mm. | NON CORRIGÉ |
| 10 | 004-A10 | MINEUR | PCB : TX1 dd06f6b3/cec91b20/via 674cdb99 ; DIRECTION 6021bebf/0acecdbb/960c5d24 ; PULSE- 2412f028/f2b0bb43 ; RX1 0c16e5e3/b8609ded/3247c1ea ; GND 529254cc/33b19d2b | Décalages sur la même droite : TX1 y 82,00→82,05 ; DIRECTION y 88,70→88,75 ; PULSE- y 89,50→89,60 avec départ en (140,5 ; 89,6) ; RX1 y 76,70→76,65 ; coin GND (125,8 ; 87,7)→(125,85 ; 87,7). Isolations obtenues de 0,321 à 0,348 mm. | NON CORRIGÉ |
| 11 | 004-A11 | MAJEUR | PCB : TP_B (167,6 ; 77,6), TP_A (171,3 ; 80,2), TP_GND (171,0 ; 83,6), TP_12V (176,5 ; 87,0), TP_VDD (148,2 ; 104,0) | Poser les 5 TP, étiquettes ${VALUE} à +3,9 mm en F.Cu + F.SilkS. TP_12V est relié à F2.2 par une piste F.Cu BUS_12V_F de 1,27 mm (171,0→176,5 ; 87,0) ; TP_GND par la zone ; TP_VDD sur la piste VDD 2314c940. TP_12V est à 8,6 mm de TP_A. Positions vérifiées en mémoire. | NON CORRIGÉ |
| 12 | 004-A12 | MAJEUR | PCB : textes B.Cu + B.SilkS e434a957 « DIRECTION », bf13c115 « V1.0 NATBAC », 86bfed0d « 11.12.2026 » | « DIRECTION » → « 004_Contrôleur_Direction V1 » en (175,4 ; 106,5), zone libre à 0,96 mm ; « V1.0 NATBAC » → « BACNAT - JJ.MM.AAAA » en (176,0 ; 109,9), zone libre à 5,3 mm ; supprimer « 11.12.2026 ». Miroir, h 1,5, trait 0,30, ou 1,2/0,25 si la largeur dépasse. Date proposée : celle de la version corrigée (Q1). | NON CORRIGÉ |
| 13 | 004-A13 | MINEUR | PCB F.SilkS : ALARM (132,78 ; 73,4), PEND, PWR, CCW, PUL, CW (x ≈ 133) | Hauteur 0,9 → 1,0 mm, trait 0,15 inchangé. | NON CORRIGÉ |
| 14 | 004-A16 | INFO | PCB B.SilkS : zone (101,5–117,0 ; 87,0–97,2) | E1 « 1 pas = 0,36° » en (109,25 ; 88,1), E2 « JP2 = fin de bus » en (109,25 ; 92,1), E3 « Tout droit ! » en (109,25 ; 96,1). h 1,2, trait 0,20, miroir ; cuivre B à ≥ 3,8 mm. À poser en dernier, avec DRC et netcompare avant et après. | NON CORRIGÉ |
| 15 | 004-A15 | MAJEUR | Fabrication : Documents\Gerber_JLC\DATE\ | Après les corrections : zones re-remplies, DRC unifié et JLC à 0 erreur, export Gerber et perçage selon [K9]. Trous attendus : 46 vias + 45 PTH + 10 NPTH = 101. | NON CORRIGÉ |
| 16 | 004-A14 | MAJEUR | BOM : Documents\BOM\004_Liste_Composants.xlsx (absente) | Créer la BOM depuis le § 6 de l'audit, revérifier les codes 2848984, 2518832, 9695915, 7277733 et 3515970, et confirmer le stock (Q3). F1 = stock école. | NON CORRIGÉ |

### Carte 003 — 003_Contrôleur_Phares_Aileron (0 BLOQUANT · 6 MAJEUR · 8 MINEUR · 8 INFO)

Détail (opérations, coordonnées, critère de vérification) : `003\audit.md` § 7, même référence.

| Ordre | ID | Gravité | Où | Correction | Statut |
|---|---|---|---|---|---|
| 1 | 003-A01 | MINEUR | Projet : .kicad_pro (net_settings, rules), .kicad_dru | Default 0,3→0,508 ; GND et Alim_5V 0,5→0,508 ; min_track_width 0,2→0,381 ; min_hole_clearance 0,25→0,35 (0 violation à 0,35, mutation à 0,60 = 43) ; min_hole_to_hole 0,25→0,50 ; min_text_height 0,8→1,0 ; min_text_thickness 0,08→0,15 ; min_silk_clearance 0→0,15 ; silk_line_width 0,10→0,15. Dans le .kicad_dru (sauvegarde, LF) : Trou-cuivre 0,25→0,35, ajouter track_width min 0,381 avec l'exemption du pied TQFP (U01/U02 de audit_UNIFIE.kicad_dru), mentions Eurocircuits→JLC. Critère : le DRC charge sans erreur et signale 64 track_width avant A03, 0 après. | NON CORRIGÉ |
| 2 | 003-A02 | MINEUR | PCB : 14 vias (uuid dans audit.md §2.3 / plan_3.json), pied de U3, U1, R10/R13/R14/R15/D9 | Déplacements de plan_3, de 0,10 à 2,21 mm (≈ 6,4 mm au total), par glissement des extrémités. Deux tronçons sont redessinés : DB1 5aea7293 (123,1;91,2)→(122,5;90,75) et GND 95bd29c2 (130,8;98,9)→(130,6;99,4). À faire avant A03. Vérifié par script : 0 écart R06, 0 violation à 0,30 et à 0,35. Critère : pcbcheck à 0 couple R06, DRC unifié à 0 erreur. | NON CORRIGÉ |
| 3 | 003-A03 | MAJEUR | PCB : 64 segments (10 nets), dont 7 au pied de U3 | 54 segments → 0,508 (305,8 mm) et 10 → 0,381 (27,5 mm) : B n°21, DAC_CS n°22/26/27/29, OSC1 n°47, SPI1_SCK n°58/60 et VDD n°63/64. Extrémités VDD c6ce949a et d618a545 : x 134,70→134,75. Vérifié par script : 0 piste < 0,381, 0 violation. Critère : pcbcheck à 0, DRC unifié à 0 erreur track_width. | NON CORRIGÉ |
| 4 | 003-A04 | MAJEUR | Schéma (7 symboles TestPoint) + PCB ; fp-lib-table (TestPoint_EPTM en ${KIPRJMOD}) | 7 TP TP_Boucle_D2.2mm_Drill1.0mm : B (175,004;85) rot 90, A (181,007;90,2) rot 270, 12V=BUS_12V_F (170,967;97) rot 90, VDD (159;88,3), GND (169;76), GND (103;130) rot 90 (à 7,01 mm de V_IN), DAC=PCB_ADC (144;106) avec une piste B.Cu de 0,508 (137,9;106,046)→(144;106). Couper les pistes au centre des TP. Les ajouter au schéma d'abord. Critère : netcompare 0, DRC 0 non connecté. | NON CORRIGÉ |
| 5 | 003-A05 | MINEUR | PCB F.SilkS : « <- ICSP » (114,5;91,8) 0b3e158b, « BUS RS-485 » (155,5;95,5) f07dd4a1, « D9: K7 ACTIF » (186,2;109,8) ff95d547 | Hauteur 0,8→1,0 mm, trait →0,15 mm, en vérifiant la place (+25 % de longueur). Option plus simple : sérigraphie haute précision chez JLC. Critère : DRC JLC à 0 text_height. | NON CORRIGÉ |
| 6 | 003-A06 | MINEUR | PCB F.SilkS : textes « ENTRÉE » (112,815;138,15) c9c4d7ea, (138,095;138,15) a958acf1, (168,455;138,15) 36d4a47c | Descendre chaque texte d'environ 0,8 mm (y 138,15→138,95) ou le raccourcir en « IN ». Critère : DRC à 0 silk_overlap. | NON CORRIGÉ |
| 7 | 003-A07 | MINEUR | Schéma racine : U3, propriété Value (l. 10190) | Value → PIC18F45K22-I/PT, puis mise à jour du PCB. Critère : netcompare 0. | NON CORRIGÉ |
| 8 | 003-A08 | MAJEUR | BOM : Documents\BOM\003_Liste_Composants.xlsx (absent) | Créer la BOM du §6, vérifier chaque code sur ch.farnell.com (désignation, stock CH), choisir les codes de FDN337N, 1N4148W, MPSA-22E08, RJ12, borniers, passifs et TP. U3 en stock école si c'est confirmé. | NON CORRIGÉ |
| 9 | 003-A09 | MAJEUR | Documents\Gerber_JLC\DATE\ + Implantation\ | Les produire après A01-A07 (et A10), selon REGLES §5. Critère : 139 trous au perçage (132 + 7 TP), contour 104,3 × 82, PNG par couche. | NON CORRIGÉ |
| 10 | 003-A10 | MAJEUR | Projet (5 fichiers renommés), 120 instances (52 + 68), PCB : textes 6fa76200 (F.Cu) et d4515c2e (F.SilkS) en (150;71,9), cartouche des 2 feuilles | Procédure du §4.3 : copier le dossier, renommer .kicad_pro, .kicad_sch racine, .kicad_pcb (casse unifiée), .kicad_prl et .kicad_dru (pas Relais.kicad_sch), puis netcompare/ERC/DRC avant d'enregistrer. Enregistrer sans annoter et vérifier 120 instances au nouveau nom, puis mettre à jour le PCB (32 sheetfile). Texte : « …_Urgence V1 » en h 1,4. Archiver l'ancien dossier en dernier. Le test kicad-cli sur une copie renommée conserve les références (0 « ? », 0 différence). | NON CORRIGÉ |
| 11 | 003-A11 | INFO | PCB B.SilkS / F.SilkS (zones mesurées du §8) | EE1 « KART EPTM 2026 » en B.SilkS, centre (182,5;75,75), h 1,6 et trait 0,20. EE2 « GO KART GO » en F.SilkS, centre (185,75;75,75), h 1,5. EE3 damier 6×4 cases de 1 mm en B.SilkS, (171;102)-(177;106). À appliquer en dernier ; netcompare et DRC identiques avant et après. | NON CORRIGÉ |

### Carte 002 — 002_Contrôleur_MOTEUR (1 BLOQUANT · 3 MAJEUR · 6 MINEUR · 10 INFO)

Détail (opérations, coordonnées, critère de vérification) : `002\audit.md` § 7, même référence.

| Ordre | ID | Gravité | Où | Correction | Statut |
|---|---|---|---|---|---|
| 1 | 002-A01 | BLOQUANT | Règles : 002_Contrôleur_MOTEUR.kicad_pro (design_settings) et .kicad_dru | Remplacer le .kicad_dru par scripts\audit_UNIFIE.kicad_dru avec U04 = 0,35 mm (A8 : 0 violation à 0,35 sur le 002, minimum mesuré 0,477). Dans le .kicad_pro : min_hole_clearance 0,25→0,35, min_hole_to_hole 0,25→0,50, min_text_height 0,8→1,0, min_text_thickness 0,08→0,15, min_silk_clearance 0→0,15, silk_line_width et silk_text_thickness 0,10→0,15. Le .kicad_dru se modifie en texte (LF), le .kicad_pro par le MCP ou à la main. Critère : le DRC charge le fichier sans erreur et donne exactement les 11 avertissements connus. | NON CORRIGÉ |
| 2 | 002-A02 | MINEUR | Règles : .kicad_pro classe Default ; .kicad_dru | Default : piste 0,30→0,508 (isolation 0,30 inchangée) et règle U02 track_width min 0,381. Critère : 0 nouvelle violation au DRC (les 316 segments font déjà 0,508). | NON CORRIGÉ |
| 3 | 002-A04 | MINEUR | PCB : 25 vias dans les zones U3/U1/U2/K4. Le pire est le via OSC1 95e8b700 en (125,10 ; 96,90), à 0,627 mm de U3.22/U3.23. | Déplacer 23 vias de 0,05 à 0,57 mm (6,40 mm en tout, +2,91 mm de piste) et prolonger leurs segments ; coordonnées par uuid dans audit.md §7. Re-router localement OSC1 95e8b700 et SPI1_SCK 95c043fb (pas de position dans un rayon de 3 mm). Option plus simple : dérogation pour les 9 vias du courtyard de U3. Critère : pcbcheck = 0 (ou les dérogations nommées), DRC unifié = 11 avertissements, netcompare = 0. | NON CORRIGÉ |
| 4 | 002-A03 | MAJEUR | Schéma racine + PCB + fp-lib-table (bibliothèque TestPoint_EPTM à copier depuis le 001) | 16 points de test TP_Boucle_D2.2mm_Drill1.0mm (variante _GND pour les masses) aux positions mesurées : GND (156,25;100) et (112;120,5), VDD (114,5;96), BUS_12V_F (160;122), A (156,25;81,75), B (160;78,25), PCB_ADC (151;123), CMD_MES (151;128,25), CTRL_MES (151;136,75), LOC_5V (115,75;116,75), CMD_REL_MAN_RC (119,5;100,75), CMD_REL_DIR_MAN_RC (132,75;82,5), BUS_5V (160,25;110,75), BUS_12V (163,75;74,75), DIR (150,75;97,5), RX1 (146,75;81,25). Liaisons détaillées dans audit.md §7. Les placer après 002-A04 : la liaison de RE1 vise le via cc641cec déplacé. Compromis : 4 liaisons longues en B.Cu et 3 marges < 0,10 mm. Option : seulement les 11 points requis. Critère : netcompare = 0, pcbcheck sans TP manquant, DRC sans nouvel avertissement, aucun TP sur OSC1/OSC2. | NON CORRIGÉ |
| 5 | 002-A05 | MINEUR | PCB F.SilkS : '<- ICSP' (114,5 ; 91,8) et 'BUS RS-485' (155,5 ; 95,5) | Passer la taille de 0,8 à 1,0 mm et le trait à 0,15 mm. Si 'BUS RS-485' déborde, le remplacer par 'RS-485'. Critère : DRC text_height = 0, sans nouveau silk_overlap. | NON CORRIGÉ |
| 6 | 002-A06 | MINEUR | Schéma + PCB : U3, champ Value | Remplacer 'PIC18F45K22-IP' par 'PIC18F45K22-I/PT' au schéma, puis mettre à jour le PCB. Critère : netcompare = 0. | NON CORRIGÉ |
| 7 | 002-A08 | MAJEUR | BOM : Documents\BOM\002_Liste_Composants.xlsx (à créer) | Créer le xlsx depuis le §6 d'audit.md. Vérifier chaque code sur ch.farnell.com dans un navigateur. Trouver les codes de FDN337N, 1N4148W, 10 µF, R 100/47k/10k/100k, bornier 3P, barrette et cavalier. Confirmer le stock école. | NON CORRIGÉ |
| 8 | 002-A09 | MAJEUR | Documents\Gerber_JLC\DATE\ et Documents\Implantation\ | Faire l'étape 5 depuis le fichier final, après le DRC final. Perçage PTH et NPTH séparés : 132 trous + 16 trous de TP = 148. LISEZMOI : 74 × 82 mm, 2 couches, 1,6 mm, 35 µm. | NON CORRIGÉ |
| 9 | 002-A10 | INFO | PCB F.SilkS : zones libres mesurées (149,25;73,25), (107,25;124,5), (110,25;132) | EE1 '1,165 V - 3,245 V' (h 1,0, trait 0,18) ; EE2 '4096 pas' (h 1,2, trait 0,20) ; EE3 pictogramme de kart (trait 0,20, à la main si le MCP ne sait pas tracer). Critère : netcompare et DRC identiques avant et après. | NON CORRIGÉ |

### Carte 001 — 001_Controlleur_PWM (1 BLOQUANT · 4 MAJEUR · 10 MINEUR · 7 INFO)

Détail (opérations, coordonnées, critère de vérification) : `001\audit.md` § 7, même référence.

| Ordre | ID | Gravité | Où | Correction | Statut |
|---|---|---|---|---|---|
| 1 | 001-A01 | BLOQUANT | Règles : .kicad_dru du projet | Remplacer le fichier par audit_travail\dru\001_PROPOSE.kicad_dru (U04 0,35 mm d'après A8, U12 limitée à B.Cu, U13 par memberOfFootprint, J01/J02 pour J2–J8, U02 à 0,30 tant que Q1 est ouverte). Sauvegarder l'ancien, garder les fins de ligne LF. Critère : DRC sans erreur de syntaxe, 0 erreur et 61 avertissements (testé sur une sous-copie). | NON CORRIGÉ |
| 2 | 001-A02 | MINEUR | PCB J2–J8 (x 126,64 ; y 87,38 à 102,62) | Règles J01 courtyard_clearance min −1,1 mm et J02 silk_clearance min −1,0 mm, limitées aux paires J2–J8 (comprises dans A01). Essai : 6 → 0 erreur et 51 → 15 silk_overlap. Option : 42 exclusions DRC à la main. | NON CORRIGÉ |
| 3 | 001-A04 | MAJEUR | Schéma + PCB : nouveau TP6 | TP6 TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm, valeur +48V, net +48V, centre (132,60 ; 130,00) sur la piste F.Cu 1,00 mm cff5e279 (raccord 0 mm). Étiquette ${VALUE} F.Cu + F.SilkS centrée en (131,15 ; 125,20), 1,4/0,381. Mesures : cuivre nu GND_BAT à 4,63 mm (≥ 2,5), cuivre d'un autre net à 2,09 mm (≥ 0,6), TP GND le plus proche à 38,8 mm. Critère : netcompare 0, DRC 0 clearance. | NON CORRIGÉ |
| 4 | 001-A05 | MAJEUR | Schéma + PCB : nouveau TP7 | TP7, même empreinte, valeur +12V, net +12V, centre (177,50 ; 119,25), raccord B.Cu 1,00 mm de 3,10 mm vers (174,40 ; 119,25) sur la piste +12V. Étiquette en (178,45 ; 115,90). Mesures : cuivre nu à 5,07 mm, cuivre d'un autre net à 3,05 mm, courtyard U5 à 0,88 mm. Option : TP sur VBUS (B01). | NON CORRIGÉ |
| 5 | 001-A06 | MINEUR | PCB : 19 vias (liste au §2.8) | Déplacer chaque via de 0,05 à 1,70 mm (médiane 0,20) jusqu'à la nouvelle position calculée (vias_R06.json) et re-tendre 1 à 2 segments par via. Option : dérogation pour les 9 vias à ≥ 0,90 mm. Critère : pcbcheck 25 → 3 paires, sans nouvelle clearance. | NON CORRIGÉ |
| 6 | 001-A03 | MINEUR | PCB : 531 segments | Recommandé : dérogation, car les courants restent ≤ 162 mA sur une piste qui admet 1,0 A et ≤ 0,5 mA sur Net-(J3..J8-Pin_1). Si Q1 = refus : élargir sur place 341/341 segments à 0,381, puis 331 à 0,508 ; 133/133 à 0,508 ; 56/57 à 1,27 (le segment +48V cff5e279 reste bloqué, il manque 0,035 mm). À faire après A06/C02. | NON CORRIGÉ |
| 7 | 001-A07 | MAJEUR | PCB sérigraphie : 20 textes (C1, C4, C5, C7, C8, C12, R3, R4, R8, R11–R14, R16, R17, R19, Y1, 2 × « * » de U2, J1, J9) | Déplacer chaque texte à la position « après » du §2.3 (uuid dans silk.json) et supprimer l'un des deux « * » superposés de U2. Critère : silk_over_copper 24 → 2 et silk_overlap 51 → 36 (puis 15 → 0 avec A02). | NON CORRIGÉ |
| 8 | 001-A08 | MINEUR | PCB sérigraphie : réf. U1, « BUS RS-485 », valeur de J2 | U1 : (138,00 ; 111,95) → (138,30 ; 114,70). « BUS RS-485 » : (181,50 ; 101,30) → (180,05 ; 107,90), 90°, 1,0/0,15. Valeur de J2 : trait 0,125 → 0,15. | NON CORRIGÉ |
| 9 | 001-A09 | MINEUR | BOM Documents\Liste_Composants.xlsx ligne 12 | Nouvelle version Documents\BOM\001_Liste_Composants.xlsx (l'ancienne est conservée) avec D3 = 2763057, 7 boucles de TP, colonnes fabricant / stock CH / stock école, et codes à vérifier sur ch.farnell.com. | NON CORRIGÉ |
| 10 | 001-A10 | MAJEUR | Documents\Gerber_JLC, Implantation, rapport | Après le DRC final : Gerbers + perçage selon REGLES §5, LISEZMOI.txt, plans d'implantation F et B, contrôles (75 × 88 mm, 191 trous + les nouveaux TP). | NON CORRIGÉ |
| 11 | 001-A11 | INFO | PCB : F.SilkS (164,0 ; 151,6), B.SilkS (164,0 ; 151,6), F.SilkS x 169,25–177,25 / y 81,25–84,25 | E1 « PLEIN GAZ = 2,0 ms » 1,5/0,20 ; E2 « KART A L'ENVERS ? » en miroir ; E3 drapeau à damier de 8 × 3 carrés de 1 mm. Tous à ≥ 3 mm du 48 V et dans des zones libres mesurées ; DRC et netcompare identiques avant/après. | NON CORRIGÉ |

## 5. Propositions B (non appliquées)

- **001-B01** (INFO) — VBUS (après F2) n'a pas de point de test → Raccord F.Cu de 2,32 mm vers (174,80 ; 90,30) ; montre un F2 fondu ; cuivre nu GND à 2,70 mm.
- **001-B02** (INFO) — 36 traits voisins se chevauchent → Remplacer les 7 cadres par un seul rectangle autour du bloc.
- **001-B03** (INFO) — Ces 10 segments ne peuvent pas passer à 0,508 sur place (il manque 0,004 à 0,056 mm) → Re-routage local, seulement si la règle 0,508 est imposée.
- **001-B04** (INFO) — L'architecture demande idees.md → Convertir en idées\idees.md (ARCHITECTURE n° 9).
- **001-B05** (INFO) — Référence listée obsolète par les distributeurs (indice web) → Prévoir un équivalent pour les futures cartes ; stock école aujourd'hui.
- **002-B01** (INFO) — Le quartz est routé sur 2 couches avec 4 vias, dont le via OSC1 à 0,627 mm qui ne se corrige pas par simple déplacement. → Proposition non appliquée : router Y1 → U3.30/31 entièrement en F.Cu. Cela supprimerait 2 cas R06 et raccourcirait les boucles du quartz. Coût non chiffré.
- **003-B01** (INFO) — Avertissement ERC missing_unit : les contacts 8-9-10 de K7 ne sont pas placés, et leurs pastilles PCB n'ont pas de net. → Placer K7C avec 3 croix NC (comme K2C). Non appliqué.
- **003-B02** (INFO) — Avertissement ERC multiple_net_names : deux noms pour le même net. → Utiliser un seul nom (VDD). Non appliqué.
- **003-B03** (INFO) — La note « F1 : 150 mA » est fausse (F1 = 250 mA) ; note « QUAND TU CONTINUE LIS LE IDEE.MD ». → Corriger ou garder selon Nathanaël, qui a refusé la même correction sur le 002 (question Q5).
- **003-B04** (MINEUR) — Après A03, 6 segments restent à 0,381 mm hors du pied du TQFP (20,7 mm) faute de place (largeur max 0,397-0,500 mm). → Re-router DAC_CS en B.Cu, ou accorder une dérogation nommée (le §5 de la consigne est respecté).
- **003-B05** (INFO) — Le texte du 03.12 est périmé : K4 y est sur U3.27 au lieu de CMD_REL_MAN_RC/U3.25, et le bloc d'urgence K6/K7 manque. → Mettre le texte à jour.
- **004-B01** (MINEUR) — 4 segments de 0,508 mm arrivent sur des borniers (R03), alors que ce sont des signaux de quelques mA (ALM 100 mA max). → Élargissement à 1,27 mm non appliqué (arbitrage A4).
- **004-B02** (INFO) — Lecture stricte de R08 : 5 vias de plus à 0,296 mm, aujourd'hui exemptées parce que la règle U12 intersectsCourtyard exempte toute la piste. → Déplacements de 0,05 à 0,2 mm (iso_paires_vias07_strict.json) ; la via GND (125,1 ; 71,7) demande un re-routage local.
- **004-B03** (INFO) — Arbitrage A8 : le trou–cuivre à 0,35 mm donne 0 violation sur le 004 (min 0,400 après vias 0,7). → Possible de passer R11 à 0,35 pour le 004.
