# Vérification indépendante n° 1 — carte 004 (004_Contrôleur_Direction) — 16.12.2026

Vérificateur : agent indépendant, **sans MCP** (aucun outil `mcp__kicad__*`), aucun fichier de projet écrit. Travail sur des copies dans `COORD\004\correction_2026-12-16\verif_1\`. Toutes les mesures ci-dessous ont été refaites sur les fichiers **enregistrés** (début 17:53, fin 18:05 ; SHA-256 des 6 fichiers relus à 18:05 : identiques à la fin de S3, 0 `.lck`).

Chemins abrégés : PROJET = `CE\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\` ; GEN = sauvegarde générale `CE\_sauvegardes\2026-12-16_1631_avant_corrections\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\` ; V1 = `COORD\004\correction_2026-12-16\verif_1\` ; scripts = `COORD\scripts\`.

Nouveau script (py_compile 0, pyflakes 0, exécuté code 0) : `scripts\004_verif1_mesures.py` (lecture seule : vias, R06, trou–cuivre y compris remplissages de zones, comparaison des remplissages avec une copie re-remplie par kicad-cli, ancrage des gouttes, positions/nets, segments attendus, textes, easter eggs, schéma, `.kicad_pro`). Sorties : `V1\mesures.txt`, `V1\mesures.json`, `V1\mesures_refill_cli.json`.

## Verdict

**Les 9 critères de fin sont remplis** (chiffres ci-dessous). Restent **6 écarts** (1 MAJEUR, 5 MINEURS), aucun BLOQUANT ; le MAJEUR (gouttes périmées dans le fichier) ne se corrige pas par le MCP et doit être fait **à la main avant l'export Gerber (A15)**.

| # | Critère | Résultat mesuré | OK |
|---|---|---|---|
| 1 | netcompare 0 ; diff = changements prévus | 0 différence ; diff nominatif conforme au plan, écarts justifiés listés § 1 | oui |
| 2 | ERC 0 erreur | 0 erreur, 5 avertissements expliqués | oui |
| 3 | DRC projet 0 erreur / 0 non connecté / parité 0 | 0 / 0 / 0, canari OUI 46/46, 11 avertissements sérigraphie justifiés | oui |
| 4 | pcbcheck + dérogations | 15 violations, 15 couvertes, 0 non couverte, code 0, comptes exacts | oui |
| 5 | DRC JLC 0 cuivre/perçage | 0 (11 avertissements de sérigraphie seulement) | oui |
| 6 | Easter eggs | 3, sérigraphie, DRC 11 → 11 (0/0), netcompare 0 → 0, tailles ≥ 1,0/0,15 | oui |
| 7 | SHA = fin S3, 0 `.lck`, DRC avec/sans refill identiques | 6/6 SHA identiques, 0 `.lck`, 11 = 11 (0 seulement A, 0 seulement B) | oui (voir écart V1-01) |
| 8 | Statuts + mesures indépendantes | toutes les mesures demandées conformes | oui |
| 9 | Rien de supprimé, rien d'interdit | 24/24 fichiers présents (19 identiques, 5 modifiés prévus) ; 0 modification interdite | oui |

## FAITS (avec source)

### Critère 7 — fichier contrôlé (fait en premier, 17:53)
- `*.lck` dans PROJET (récursif) : **0**.
- SHA-256 (PowerShell `Get-FileHash`) = valeurs déclarées en fin de S3 (`S3\fin\sha256_fin.txt`) :
  - `.kicad_pcb` `4C2BDD0ECD3A9A4DE776A85315DE907672767E614802D263CDD8661BA75B0204` (955 905 o) ;
  - `.kicad_sch` `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` (263 326 o) ;
  - `.kicad_pro` `86449FB3…7F4E`, `.kicad_dru` `2386A195…36FB`, `fp-lib-table` `8DA330FA…0155`, `sym-lib-table` `7B128F0A…6D67` : identiques.
- `drc_copie.py` : « SHA-256 du projet d'origine inchangé : True (4 fichiers) ; PCB de la sous-copie inchangé : True ».
- DRC kicad-cli **sans** `--refill-zones` sur une copie (`V1\sans_refill_drc.json`) : 11 violations, 0 non connecté, parité 0. Avec `--refill-zones` (`V1\drc_projet\projet_drc.json`) : 11. `004_drc_compare.py` : seulement A 0, seulement B 0, description changée 0. Idem avec `--refill-zones --save-board` sur une 2e copie (`V1\refill_save\`) : 11, 0/0/0.
- Le PCB des easter eggs « après » (`S3\eggs_apres\souscopie_e1`, SHA `996C1DF8…`) → PCB final : `diff_pcb.py` = **0 objet changé** (seul le remplissage diffère, refill + save de fin S3).

### Critère 1 — netcompare et diff nominatif
- `netcompare.py --pcb … --sch … --kicad-cli …` (`V1\netcompare.json`) : **0 différence** ; 52 composants, 52 empreintes, 165 pastilles, 58 nets.
- `diff_pcb.py --avant GEN --apres PROJET` (`V1\diff_pcb_generale.txt/.json`) : footprint 46 → 52 (+6 −0 ~4) ; gr_text 27 → 28 (+7 −6 ~6) ; segment 234 → 243 (+46 −37 ~5) ; via 45 → 46 (+15 −14 ~31) ; aucun autre type ; contours des 178 zones identiques (mesuré aussi par `004_verif1_mesures.py` : `zones_contours_identiques_avant_apres = True`, 176 gouttes avant = 176 après). CRLF conservées (27 640, 0 LF seule).
- `diff_sch.py --avant GEN --apres PROJET` (`V1\diff_sch_generale.txt`) : +20 / −2 / ~2 ; PWR_FLAG 0 → 2 ; #PWR 22 → 24 ; 1 seul nom de projet (78 instances) ; 0 référence en double ; schéma passé en LF (13 247 CRLF → 0, 14 485 LF).

**Changements prévus, retrouvés (uuid, avant → après)** :
- A05 : U3 (3ac40d06) Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT` au PCB ; schéma U3 (67f684e9) idem.
- A01 : #FLG01 (79f46ba4) (24,13 ; 152,40) ; #FLG02 (d736164e) (39,37 ; 187,96).
- A03 : fil 57f1cedb supprimé ; labels TERM_B 877ebd3e (177,8 ; 87,63) et 2a26b481 (179,07 ; 93,98) ; JP2 668cacc2 `Jumper:SolderJumper_2_Open`, empreinte `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm`, (182,88 ; 93,98) ; global_label B 3ea5e0a4 (186,69 ; 93,98).
- A04 : TP1–TP5 (82fb67a3, 7f5a3127, e991f00f, cb86dfca, d981393a), global_labels B/A/BUS_12V_F, #PWR09 (+5V), #PWR019 (GND).
- A07 : R5 (0d4464b8) at (156 ; 78,5) → (167,8 ; 80,2), pad 1 B → /TERM_B ; JP2 (0ab2c9a9) (164,3 ; 78,9 ; 90°) ; 7dbe48dd → f88f3fc1 (154,5 → 153,6 ; 78,5) ; 8f23662c supprimé ; d4268d69 → e6af9468 (156,8 ; 79,2)–(154,7 ; 81,3) ; via B cdd10c88 (161,9 ; 77,6) 0,7/0,3 ; B 59c31976 (B.Cu), 046a3e80, 474ac8e4 ; /TERM_B a8f3b8af, 536d198a ; A 1e66ee78, 0c608a91 (B.Cu), 66400f4b.
- A08 : 31 vias `size 0.6 → 0.7` sur place (liste dans `diff_pcb_generale.txt`, y compris 6099285e) ; 14 vias recréés aux positions de `audit.md` § 7 : f18bcab2→4c814d5b (150,8 ; 81,35), 2e5ce9e7→6e0ba236 (151,15 ; 80,4), 8a52ad19→1a768093 (154,7 ; 81,3), df2f680e→5ef256bc (154,7 ; 84,0), 4c75f13d→3ad0e870 (125,45 ; 75,8), 86826366→ce3de840 (123,05 ; 75,3), 7dbf3fa0→8ab14d7b (132,4 ; 86,15), 6d7705c5→72e3d98e (148,65 ; 74,65), 7c003ec0→d28986a0 (158,65 ; 79,25), 3f99ddf9→70b990d3 (144,85 ; 71,05), 42c40306→12e8fd7f (144,75 ; 73,4), aaa96002→9e4243f7 (129,0 ; 69,25), f892e8a7→a1a3c2f8 (144,8 ; 75,75), 674cdb99→f89f6c28 (134,6 ; 82,05). Chaque segment retiré a son remplaçant avec la même extrémité opposée, le même net, la même couche et la même largeur (vérifié un par un, 36 paires + 2314c940 coupé en 2).
- A09 : abff9094, b95213d6 (B), 9809010e, 20dc8720, f6ba2df5 (DB0) : 0,508 → 0,40, uuid conservés.
- A10 : TX1 8f472e48/b3eb0195/c28e19ba (y 82,05) ; DIRECTION 30b09472/8b765dc9/a0cb7b88 (y 88,75) ; PULSE- eba5a234/bd3855c4 (140,5 ; 89,6)→(192,8 ; 89,6) ; RX1 b2efcf94/62767d1a/b57ee585 (y 76,65) ; GND 22689ed7/b1f463cc (coin 125,85 ; 87,7).
- A11 : TP1–TP5 posés ; BUS_12V_F 26616581 F.Cu 1,27 (171,0 → 176,5 ; 87,0) ; VDD 2314c940 → d33603ab + 57741945 (coupe au centre de TP2).
- A12 : e434a957 (B.Cu) + c85b35d0 (B.SilkS) « DIRECTION » (176 ; 105,5) → « 004_Contrôleur_Direction V1 » (175,4 ; 106,5) ; bf13c115 + 9fe9b869 « V1.0 NATBAC » (176 ; 108) → « BACNAT - 16.12.2026 » (176 ; 109,9) ; paire « 11.12.2026 » réutilisée (décision Q10).
- A13 : 6 textes 0,9 retirés (c5dc1ecb, 5ee3bb4b, 7892cb9a, cd57f4b2, 94cd9554, 4fb71d7c), 6 textes 1,0/0,15 ajoutés (9b34f3ef, f398899b, f8c677cd, 18c37484, be9561db, bd0b04e4).
- A16 : c4bc1f4f → « 1 pas = 0,36° » (111,6 ; 88,8) B.SilkS ; 86bfed0d B.Cu → B.SilkS « JP2 = fin de bus » (111,8 ; 92,3) ; c35bd8ec « Tout droit ! » F.SilkS (108 ; 94,6).

**Changements NON prévus par la lettre du plan (tous justifiés, aucun à défaire)** :
1. Champs Référence déplacés : R5 (0 ; −1,65) → (0 ; 1,75) local, R8 (0 ; −1,65) → (−0,5 ; 1,75), F2 (7,5 ; −2) → (7,5 ; 2,5) — corrections de sérigraphie créées par le placement S1 (Q2).
2. Valeur de JP2 = `TERM_RS485` (copie du JP2 du 002) au lieu de `SolderJumper_2_Open` (audit) — conforme à Q5 « même que 002/003 ».
3. #FLG01/#FLG02 à (24,13 ; 152,40)/(39,37 ; 187,96) au lieu de (30,48 ; 152,40)/(49,53 ; 181,61) de l'audit ; jonction be377b23 ajoutée en (24,13 ; 152,40) ; jonction c5ad2b03 retirée avec le fil 57f1cedb. Mesure (`004_verif1_mesures.py`) : #FLG01 = 1 extrémité de fil + #PWR022 au même point, 0 milieu de fil ; #FLG02 = broche sur broche de #PWR024 (0 fil, 0 milieu de fil). ERC 0 erreur : les deux drapeaux sont reliés.
4. Champs Reference/Value du symbole R5 remontés de 0,635 mm (cosmétique, dégage le label TERM_B).
5. TP du schéma en colonne (233,68 ; 113,03 → 123,19) au lieu de la zone (184–192 ; 89–102) (justifié en S1 : 3 recouvrements de textes).
6. Easter eggs : E1/E2 en 1,5/0,30 (taille des textes réutilisés) au lieu de 1,2/0,20, centres décalés ; E3 en F.SilkS au lieu de B.SilkS — prévu par la décision Q10 (choix noté dans correction.md).
7. 15 vias neufs avec l'attribut `(free yes)` et sans bloc `teardrops` (écart V1-05).
8. Extrémité c28e19ba en 133,199999 (1 nm), sans effet (DRC 0 `track_dangling`).
9. `.kicad_pro` réécrit (16 633 → 16 609 o) : diff JSON = 3 clés seulement (classe Default : clearance 0,2 → 0,3 ; track_width 0,2 → 0,508 ; via_diameter 0,6 → 0,7).

**Changements prévus ABSENTS** : 004-A02 (NC f563926a toujours en (105,41 ; 113,03)) ; JP2 `in_bom yes` / `exclude_from_sim no` (le 002 a `no`/`yes`) ; régénération des gouttes ; Board Setup (`min_hole_clearance` 0,25, `min_hole_to_hole` 0,25, `min_text_height` 0,8, `min_text_thickness` 0,08, `min_silk_clearance` 0, `silk_line_width` 0,10 lus dans le `.kicad_pro`) ; A14 BOM et A15 Gerber (autres agents). Tous ont un statut « À FAIRE À LA MAIN » ou « À FAIRE (autres agents) » dans `correction.md` et une entrée dans `A_FAIRE_A_LA_MAIN.md` § 1/§ 2 (lues).

### Critère 2 — ERC kicad-cli (`V1\drc_projet\projet_erc.json`)
0 erreur, 5 avertissements :
- 3 `lib_symbol_mismatch` : #FLG01 (24,13 ; 152,40), #FLG02 (39,37 ; 187,96), JP2 (182,88 ; 93,98) — copies embarquées écrites par le MCP ; sans effet sur la netlist (netcompare 0) ; À FAIRE À LA MAIN (mise à jour des symboles).
- 1 `multiple_net_names` VDD / +5V (label global VDD (78,74 ; 62,23) et #PWR07) — existant avant correction, voulu (VDD = 5 V logique).
- 1 `no_connect_connected` R12.1 / NC f563926a (105,41 ; 113,03) = 004-A02, À FAIRE À LA MAIN.

### Critère 3 — DRC projet (`drc_copie.py`, `.kicad_dru` du projet, `--severity-all --all-track-errors --refill-zones --schematic-parity`)
- Canari : **OUI {vias 46, assertion_canari 46}**. 11 violations, toutes `warning` ; **0 erreur, 0 non connecté, parité 0**.
- 9 `silk_over_copper` U08 : contours internes F1 (124,7 ; 103,5) 0,0939, (124,7 ; 109,5) 0,0939, (128,6 ; 109,5) 0,0939, (128,6 ; 103,5) 0,0900 ; F2 (154,7 ; 86,5) 0,0939, (154,7 ; 92,5) 0,0939, (158,6 ; 86,5) 0,0900, (158,6 ; 92,5) 0,0939 ; D2 (170,95 ; 95,85) 0,0900 — bibliothèque, présents avant correction (audit 004-C02), À FAIRE À LA MAIN, JLC rogne la sérigraphie sur le cuivre nu.
- 1 `silk_over_copper` : légende e5ca5ab0 « 1/2 : 5V EXT / 2/3 : 5V BUS » (144,4 ; 106,7) ↔ pastille TP2 (148,2 ; 104,0) **0,1358 mm** (< 0,15) ; 1 `silk_overlap` : étiquette VDD de TP2 (152,1 ; 104,0) ↔ même légende. Créés par la correction (placement de TP2, S1) — écart V1-02.

### Critère 4 — pcbcheck (`V1\pcbcheck.json`, `V1\pcbcheck_derog.json`)
- `pcbcheck.py --rules regles_unifiees.json --card 004` : 15 violations = 4 bornier < 1,27 + 5 signal 0,40 + 5 textes cuivre 1,4 < 1,5 + 1 traits < 0,15.
- `pcbcheck_derog.py --derog 004\derogations.json --pcb …` : **15 couvertes, 0 non couverte, code 0** ; D-004-01 1/1 (219 traits), D-004-02 1/1 (3), D-004-03 1/1 (24), D-004-04 5/5, D-004-05 4/4, D-004-06 5/5 ; 6 dérogations, toutes `decidee`.

### Critère 5 — DRC JLC (`drc_copie.py --dru scripts\audit_JLC.kicad_dru`, `V1\drc_jlc\`)
Canari OUI 46/46 ; 11 violations = 10 `silk_over_copper` + 1 `silk_overlap` (mêmes objets) ; **0 violation de cuivre ou de perçage** (0 clearance, hole_clearance, hole_to_hole, annular_width, via_diameter, edge_clearance) ; 0 non connecté ; parité 0.

### Critère 6 — Easter eggs
- Preuves de `correction.md` : `S3\eggs_avant\t1_drc.json` → `S3\eggs_apres\e1_drc.json` relancé par moi avec `004_drc_compare.py` : 11 → 11, seulement avant 0, seulement après 0, description changée 0 ; `netcompare.json` avant et après : 0 différence (52/52/165/58). `diff_pcb` t1 → e1 : gr_text +1 (c35bd8ec) ~2 (c4bc1f4f, 86bfed0d : texte + position), rien d'autre. Le DRC final ne cite aucun des 3 uuid.
- Règles (mesures `004_verif1_mesures.py`, boîtes estimées de façon prudente : largeur = n × 0,9 × h + trait) : 3 eggs (≤ 3) ; calques B.SilkS (miroir), B.SilkS (miroir), F.SilkS (non miroir) ; h 1,5/1,5/1,2 ≥ 1,0 ; trait 0,30/0,30/0,20 ≥ 0,15 ; courtyard le plus proche : E1 U3 2,00 mm, E2 Y1 1,12 mm, E3 J10 6,89 mm (aucun recouvrement) ; pastille la plus proche : E1 U3.23 2,29 mm (CMS face avant), E2 Y1.1 1,38 mm, E3 Y1.1 9,62 mm ; via la plus proche ≥ 5,16 mm ; texte requis le plus proche ≥ 3,9 mm (titres et BACNAT en x ≥ 159) ; nets 48 V sur la carte : **0**.

### Critère 8 — mesures indépendantes (`V1\mesures.txt`)
- Vias : **46**, couples {0,7/0,3 : 46}, anneau min 0,20 mm ; 15 `(free yes)`.
- R06 : min **1,0456 mm** (0 via < 1,00) ; avant (GEN) 1,0456.
- Trou–cuivre (bord de trou → cuivre d'un autre net, pistes + vias + pastilles + remplissages, 101 trous) : min **0,3505 mm** (6 trous NPTH des RJ12 J11 (174,5 et 164,34 ; 63,88), J9 (157,9 et 147,74 ; 63,88), J1 (103,88 ; 71,42 et 81,58) ↔ zones GND, remplissage calé sur U04 0,35) ; 0 trou < 0,35 ; vias seules : min 0,4636 (via PEND+ ce3de840 ↔ goutte VDD), puis 0,465 (via LED_PEND 3ad0e870 ↔ piste VDD 60cae8ad). Avant (GEN) : 0,2505 et 6 < 0,35 (remplissage d'origine fait à 0,25). Trous : 46 vias + 45 PTH + 10 NPTH = **101**.
- JP2 : (164,3 ; 78,9 ; 90°) F.Cu ; JP2.1 /TERM_B (164,3 ; 79,55), JP2.2 B (164,3 ; 78,25). R5 : (167,8 ; 80,2 ; 0°) ; R5.1 /TERM_B (166,8 ; 80,2), R5.2 A (168,8 ; 80,2). = plan A07.
- TP : TP1 GND `_GND` (171,0 ; 83,6) ; TP2 VDD (148,2 ; 104,0) ; TP3 BUS_12V_F valeur 12V (176,5 ; 87,0) ; TP4 A (171,3 ; 80,2) ; TP5 B (167,6 ; 77,6) = plan A11 ; TP3 relié à F2.2 (171,0 ; 87,0, BUS_12V_F, lu dans le fichier) par 26616581 F.Cu **1,27 mm** ; aucun TP sur OSC1/OSC2.
- 23 segments attendus de A07/A10/A11 retrouvés aux coordonnées du plan à 0,002 mm près (liste `mesures.txt` l. 60–82) ; via TX1 f89f6c28 (134,6 ; 82,05) et via B cdd10c88 (161,9 ; 77,6) en 0,7/0,3.
- A09 : 5/5 segments à **0,40 mm** ; histogramme {0,4 : 5 ; 0,508 : 190 ; 1,27 : 48}.
- A12 : B.Cu e434a957 et B.SilkS c85b35d0 « 004_Contrôleur_Direction V1 » tous deux en (175,4 ; 106,5), 1,5/0,30, miroir ; B.Cu bf13c115 et B.SilkS 9fe9b869 « BACNAT - 16.12.2026 » tous deux en (176,0 ; 109,9), 1,5/0,30, miroir ; textes contenant « NATBAC » ou « 11.12.2026 » (gr_text + champs d'empreinte) : **0**.
- A13 : ALARM (132,54 ; 73,4), PEND (132,92 ; 71,0), PWR (133,33 ; 68,6), CCW (133,33 ; 75,8), PUL (133,34 ; 80,6), CW (133,82 ; 78,2) : h **1,0**, trait 0,15 ; tous les textes de sérigraphie de carte : h min 1,0, trait min 0,15.
- Schéma : U3 `PIC18F45K22-I/PT` ; JP2 `Jumper:SolderJumper_2_Open` + empreinte attendue ; NC f563926a présent (A02 à la main), NC 0529140b (105,41 ; 118,11) gardé.
- Tables : `fp-lib-table` et `sym-lib-table` = 4 bibliothèques, `TestPoint_EPTM` en `${KIPRJMOD}/lib_TestPoint/…` ; 3 fichiers de `lib_TestPoint` SHA identiques à ceux du 001.
- `.kicad_dru` : 0 CR ; différence avec `audit_UNIFIE.kicad_dru` = commentaires + U04 0,30 → **0,35** + U12 `A.intersectsFrontCourtyard('U3')` + U13 `memberOfFootprint('U3')` (A ou B) ; U10/U11 en dernier ; chargé (canari OUI).
- `.kicad_pro` : Default track 0,508, clearance 0,30, via 0,7/0,3.

### Critère 9 — rien de supprimé, rien d'interdit
- 24 fichiers dans GEN (1 888 725 o) : 24 présents dans PROJET, 19 identiques (SHA), 5 modifiés (pcb, pro, sch, fp-lib-table, sym-lib-table : tous prévus) ; `004_Contrôleur_Direction_drc_violations.json` (11.12) et `.kicad_prl` inchangés.
- JP1 (0b0acf82) absent du diff ; brochage RJ12 J9/J11 1/6 BUS_12V, 2/5 GND, 3 A, 4 B et J1 inchangés (pcbcheck) ; aucun segment OSC1/OSC2 modifié (seules 4 vias de quartz agrandies sur place, prévu A08) ; aucun capteur d'angle, ENA ni fin de course ajouté (diff_sch) ; `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb` : 0 fichier modifié après 16:31.

### Gouttes (teardrops) — mesure complémentaire du critère 7
- Le fichier contient 176 zones de goutte, **identiques à la sauvegarde générale** (aucun outil MCP ne les régénère).
- Ancrage (`004_verif1_mesures.py`, tolérance 0,01 mm ; étalonnage sur GEN : 12 sans ancrage et 1 sans piste = bruit de la méthode) : actuel **36 sans ancrage (≈ 24 de plus que GEN)**, **5 sans piste (+4)**, **53 dessinées pour des vias Ø 0,6** agrandies à 0,7 sur place ; exemples périmés : GND (144,55 ; 71,0) (ancien via 3f99ddf9), A (151,15 ; 80,5) (ancien 2e5ce9e7), TX1 (134,85 ; 82,0) (ancien 674cdb99), DIR (155,05 ; 83,9) (ancien df2f680e).
- kicad-cli `--refill-zones --save-board` sur une copie **régénère les gouttes** : 176 → 156 zones de goutte (sans ancrage 15 ≈ bruit), et le remplissage des 2 zones GND change (F.Cu 029232af : 8 089 → 8 067 points ; B.Cu ad1659c7 : 5 934 → 5 881). Le DRC de cette copie est identique (11). Donc : le critère « DRC avec et sans refill identiques » est rempli, mais le fichier enregistré n'est pas l'état que KiCad recalcule (écart V1-01).

## HYPOTHÈSES
- H1 : un export Gerber/perçage fait par kicad-cli depuis le fichier actuel reprend les gouttes et remplissages **enregistrés** (périmés), sans re-remplir (NON VÉRIFIÉ : `kicad-cli pcb export gerbers --help` non lu dans cette étape).
- H2 : `(free yes)` sur les 15 vias neufs = via « libre » de KiCad (net non recalculé par la connectivité) ; sans effet ici (netcompare 0, DRC 0 non connecté) — NON VÉRIFIÉ dans la documentation.
- H3 : les boîtes des easter eggs sont estimées (police non rendue) ; l'estimation majore la largeur de 3 à 8 % par rapport aux boîtes MCP de S3 (E1 17,85 contre 17,38 mm ; E2 21,9 contre 20,6 mm), donc les marges réelles sont un peu plus grandes que celles annoncées.

## ÉCARTS (constat précis → correction à faire)

| ID | Gravité | Constat | Correction demandée |
|---|---|---|---|
| V1-01 | MAJEUR | 176 gouttes inchangées depuis GEN : ≈ 24 sans ancrage (vias déplacés A08/A10, ex. GND (144,55 ; 71,0), A (151,15 ; 80,5), TX1 (134,85 ; 82,0)), ≈ 4 sans piste (pistes décalées A10, ex. PULSE- J3.1 (192,46 ; 89,5)), 53 pour des vias Ø 0,6 devenues 0,7 ; 15 vias neufs sans goutte. kicad-cli refill les régénère (176 → 156) et change le remplissage GND (8 089 → 8 067 et 5 934 → 5 881 points). DRC propre dans les deux états (0 erreur). | À la main dans Pcbnew (déjà `A_FAIRE_A_LA_MAIN.md` § 2) : Édition → Gouttes → régénérer toute la carte, Remplir les zones (B), enregistrer ; puis `drc_copie.py` (projet + JLC), netcompare, `pcbcheck_derog.py`, nouveau SHA-256 dans `correction.md`. **Avant** l'export Gerber A15. Ne pas utiliser `--save-board` sur le fichier du projet. |
| V1-02 | MINEUR | Sérigraphie créée par la correction : légende e5ca5ab0 (144,4 ; 106,7) à **0,1358 mm** de la pastille TP2 (148,2 ; 104,0) (U08 0,15) et recouvrement avec l'étiquette VDD de TP2 (152,1 ; 104,0). NON CORRIGÉ en S3 (cause chiffrée), À FAIRE À LA MAIN. | À la main (Pcbnew) : déplacer/raccourcir l'étiquette `${VALUE}` de TP2 ou la légende (sans toucher JP1), puis refill, `drc_copie.py` (attendu 9 avertissements), netcompare. Piste à tester d'abord (NON VÉRIFIÉE) : TP2 tourné de 90° (étiquette vers y ≈ 100,1). |
| V1-03 | MINEUR | `correction.md` (S2 et S3) annonce « trou–cuivre minimal 0,465 mm » ; mesure indépendante : **0,3505 mm** (6 trous NPTH RJ12 ↔ zones GND), vias 0,4636 (ce3de840 ↔ goutte VDD). Critère ≥ 0,35 rempli, marge 0,0005 mm. La sonde S2 (hole_clearance 1,0) modifiait le remplissage et ne mesurait pas les zones. | Corriger le chiffre dans `correction.md` (0,3505 mm, objet, méthode `004_verif1_mesures.py`). Aucune modification de carte. |
| V1-04 | MINEUR | Preuve des easter eggs : l'état « avant » (t1, SHA 8F01C18A…) contient déjà les 2 textes « 11.12.2026 » déplacés dans la zone des eggs (109,5 ; 88,8) et (110,5 ; 92,3) ; la comparaison avant/après couvre le changement de texte et E3, pas l'arrivée de ces 2 objets dans la zone. Mesure complémentaire : le DRC final ne cite aucun des uuid c4bc1f4f, 86bfed0d, c35bd8ec. | Préciser dans `correction.md` (section S3, easter eggs) que les deux objets réutilisés ont été placés à l'étape A12 avant t1, et citer le DRC final (0 violation sur les 3 uuid). Aucune modification de carte. |
| V1-05 | MINEUR | 15 vias créés par le MCP (13 déplacés A08 + TX1 f89f6c28 + B cdd10c88) portent `(free yes)` et pas de bloc `teardrops` ; non prévu par le plan (les 31 autres n'ont pas ce drapeau). | Lors de la retouche V1-01 dans Pcbnew : décocher « via libre » sur ces 15 vias si l'option existe (NON VÉRIFIÉ), régénérer les gouttes ; noter dans `A_FAIRE_A_LA_MAIN.md` § 2 (ligne gouttes). |
| V1-06 | MINEUR | Changements prévus absents (à la main, déjà notés) : NC f563926a (105,41 ; 113,03) sur U3.5 (A02 ; 1 avertissement ERC) ; JP2 `in_bom yes` / `exclude_from_sim no` (002 : no / yes) ; Board Setup du `.kicad_pro` encore à 0,25 / 0,25 / 0,8 / 0,08 / 0 / 0,10. | À la main (Eeschema puis Pcbnew), dans cet ordre : effacer le NC, exclure JP2 de la BOM et de la simulation, Mettre à jour le PCB, Board Setup ; puis ERC (attendu après l'effacement du NC : 4 avertissements = 3 `lib_symbol_mismatch` + 1 `multiple_net_names` ; après la mise à jour des symboles en plus : 1), netcompare, DRC. |

## RECOMMANDATIONS
1. Avant les Gerber (A15) : faire V1-01, V1-02, V1-05 et V1-06 dans **une seule** session Pcbnew/Eeschema, KiCad ouvert par Nathanaël, puis relancer exactement les commandes de ce rapport (`drc_copie.py` projet et JLC, netcompare, pcbcheck + pcbcheck_derog, `004_verif1_mesures.py`) et noter le nouveau SHA-256. Résultat attendu : 9 avertissements DRC (C02) si V1-02 est corrigé, 0 erreur, 0 non connecté.
2. Si les retouches à la main ne sont pas faites avant la commande : la carte reste fabricable (0 erreur DRC projet et JLC, 0 non connecté, netcompare 0) ; les gouttes périmées sont du même net et sans violation (H1 à confirmer).
3. Mettre à jour `correction.md` pour V1-03 et V1-04 (texte seulement).
4. Les dérogations D-004-02 et D-004-03 ont été décidées par l'agent S3 : à relire par le chef de projet (déjà signalé dans `correction.md`).

## Commandes exécutées (toutes depuis PowerShell 5.1, Python système sauf mention)
- `scripts\drc_copie.py --projet PROJET --pcb 004_Contrôleur_Direction.kicad_pcb --sch 004_Contrôleur_Direction.kicad_sch --sortie V1\drc_projet --nom projet --kicad-cli …` → code 0.
- `scripts\drc_copie.py … --sortie V1\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc` → code 0.
- `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm -o V1\sans_refill_drc.json V1\sans_refill\…kicad_pcb` (copie) ; idem `--refill-zones --save-board` sur `V1\refill_save\` (copie).
- `scripts\netcompare.py --pcb … --sch … --kicad-cli … --json V1\netcompare.json` → 0.
- `scripts\pcbcheck.py --pcb … --rules scripts\regles_unifiees.json --card 004 --json V1\pcbcheck.json` ; `scripts\pcbcheck_derog.py --pcbcheck V1\pcbcheck.json --derog 004\derogations.json --pcb … --json V1\pcbcheck_derog.json` → code 0.
- `scripts\diff_pcb.py --avant GEN\…kicad_pcb --apres PROJET\…kicad_pcb --json V1\diff_pcb_generale.json` ; `scripts\diff_sch.py` idem (`V1\diff_sch_generale.*`).
- `scripts\004_drc_compare.py` : projet ↔ sans refill ; projet ↔ refill+save ; S3\fin ↔ V1 ; eggs t1 ↔ e1 ; e1 ↔ V1 → toujours 0/0/0.
- `scripts\004_verif1_mesures.py --pcb PROJET\… --avant GEN\… --refill V1\refill_save\… --sch … --pro … --pro-avant … --json V1\mesures.json`.
