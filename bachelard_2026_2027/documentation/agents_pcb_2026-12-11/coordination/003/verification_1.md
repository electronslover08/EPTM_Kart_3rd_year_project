# Vérification indépendante n° 1 — carte 003 (003_Contrôleur_Phares_Aileron) — 16.12.2026

Vérificateur : agent indépendant, **sans MCP** (aucun outil `mcp__kicad__*` appelé ; seules les descriptions de 11 outils ont été lues par ToolSearch pour le critère 10). Aucun fichier de projet écrit. Copies et sorties dans `COORD\003\correction_2026-12-16\verif_1\` (V1). Mesures refaites sur les fichiers **enregistrés** entre 19:05 et 19:25.

Chemins abrégés : PROJET = `CE\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` ; GEN = `CE\_sauvegardes\2026-12-16_1631_avant_corrections\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` ; scripts = `COORD\scripts\`.

Nouveau script, en lecture seule : `scripts\003_verif1_mesures.py`. py_compile 0, pyflakes 0, exécuté avec le code 0. Il mesure les vias (A02, R06, 1,0/0,5, free/teardrops), les largeurs et les 64 segments à 0,30, le quartz, les 7 TP, les textes, U3, les easter eggs et le schéma. Sorties : `V1\mesures.json` et `V1\mesures.txt`. Rendu de EE1 (Python KiCad + Pillow, à partir des polygones du fichier) : `V1\EE1_vue_dessus.png` et `V1\EE1_vue_dessous_miroir.png`.

## Verdict

**Les critères 1 à 7 et 9 sont remplis. Le critère 8 ne l'est pas entièrement**, pour une raison de dossier seulement : `correction.md` ne donne aucun statut à 003-A08 (BOM) ni à 003-A09 (Gerber et implantation) de la liste A, et il marque 003-A01 « CORRIGÉ » alors qu'une de ses opérations (`min_track_width` 0,2 → 0,381) n'a pas été faite. Toutes les mesures indépendantes du critère 8 sont conformes. La carte elle-même est conforme : 0 erreur DRC, 0 non connecté, netcompare 0, JLC 0 cuivre/perçage, et toutes les violations pcbcheck sont couvertes.

**4 écarts**, tous MINEURS, aucun BLOQUANT. Le critère 10 confirme que les points laissés à la main ne sont faisables ni par le MCP ni par les exceptions, sauf un : `min_track_width` (écart V1-01).

| # | Critère | Résultat mesuré | OK |
|---|---|---|---|
| 1 | netcompare 0 ; diff = changements prévus | 0 différence (73/73/252/86) ; diff nominatif conforme, écarts listés | oui |
| 2 | ERC 0 erreur | 0 erreur, 11 avertissements, tous présents avant la correction | oui |
| 3 | DRC projet | 0 erreur, 0 non connecté, parité 0, canari OUI 68/68, 12 avertissements justifiés | oui |
| 4 | pcbcheck + dérogations | 20 violations, 20 couvertes, 0 non couverte, code 0, 6/6 comptes exacts | oui |
| 5 | DRC JLC | 0 violation cuivre/perçage (12 avertissements de sérigraphie, mêmes objets) | oui |
| 6 | Easter eggs | 3, sérigraphie seule ; DRC 12 → 12 (0/0/0) ; netcompare 0 → 0 ; diff = +133 gr_poly +1 gr_text | oui |
| 7 | Fichier contrôlé | 11/11 SHA = fin FINITION ; 0 `.lck` ; DRC avec/sans refill 0/0/0 ; refill + save sur copie = **même SHA** ; Board Setup aux 7 valeurs | oui |
| 8 | Statuts + mesures indépendantes | mesures toutes conformes ; statuts A08/A09 absents, A01 incomplet | **non** (dossier) |
| 9 | Rien de supprimé, rien d'interdit | 312/312 fichiers GEN présents (306 identiques, 6 modifiés prévus) ; 0 modification interdite | oui |
| 10 | Points à la main | confirmés impossibles, sauf `min_track_width` (faisable) | écart V1-01 |

## FAITS (avec source)

### Critère 7 — fichier contrôlé (fait en premier, 19:05)
- `*.lck` dans PROJET (récursif) : **0**. `JETON_MCP.txt` : « 003 / Etape FINITION … fin 19:02 (MCP fermé par close_project, jeton libre) ».
- `Get-FileHash` des 11 fichiers de PROJET = `finition\fin\sha256_fin.txt` (11/11). Principaux :
  - pcb `591CE7CE3384A2C7778A980D915FC566D26458DEBFC406778C82C271130997DE` (1 562 792 o) ;
  - pro `596D08CC…41AB` (19 973 o) ;
  - sch `60836D4E…4997` (231 395 o) ;
  - Relais `2E72575F…8D8B` ;
  - dru `2386A195…36FB` ;
  - fp-lib-table `E40572EE…6C78` ;
  - sym-lib-table `193D2396…6215`.
- `drc_copie.py` : « SHA-256 du projet d'origine inchangé : True (5 fichiers) ; PCB de la sous-copie inchangé : True ».
- DRC kicad-cli **sans** `--refill-zones`, sur la copie `V1\sans_refill\` : 12 violations, 0 non connecté, parité 0 (`V1\sans_refill_drc.json`). `004_drc_compare.py` contre le DRC avec refill : 0 seulement A, 0 seulement B, 0 description changée.
- `kicad-cli pcb drc … --refill-zones --save-board`, sur la copie `V1\refill_save\` seulement : « PCB sauvegardé ». **Le SHA-256 reste `591CE7CE…97DE`** : KiCad, qui recalcule remplissage et gouttes, réécrit un fichier identique octet pour octet. Le remplissage et les gouttes enregistrés sont donc exactement ceux que KiCad calcule. Le DRC de cette copie est identique (0/0/0).
- Gouttes (`004_fin_gouttes.py --avant GEN --apres PROJET`) :
  - GEN : 234 gouttes, 6 sans ancrage, 1 sans piste ;
  - PROJET : 210 gouttes, 195 ancrées avec piste, **14 « sans ancrage »**, 1 sans piste, 0 pour un via Ø 0,6 ;
  - 22 ancrages disparus : les 14 vias retirés (A02) et 8 pastilles (JP2.1/.2, U2.6/.7, U3.30/31/37/43) ;
  - 0 ancrage nouveau ; les 14 vias neufs n'ont pas de goutte.
  - Les 14 « sans ancrage » sont au bout de pistes de largeurs différentes. 13 des 15 lignes de défaut citent un segment à 0,381 (d958b674, 6944d93f, dc4c3212, 80777541, 1b51e484, 1d1edbb8, 54351211, c1a7a6c5, 1127e678) ou une piste VDD (03deb315, 3190b0a8). Ce sont des gouttes piste-piste que KiCad génère lui-même (fichier identique après régénération), et non des gouttes périmées. Voir H1 et l'écart V1-03.
- Board Setup (`.kicad_pro`) :
  - rules : `min_hole_clearance` 0,35, `min_hole_to_hole` 0,5, `min_text_height` 1,0, `min_text_thickness` 0,15, `min_silk_clearance` 0,15 ;
  - defaults : `silk_line_width` 0,15, `silk_text_thickness` 0,15 (taille 1,0/1,0) ;
  - `pro_board_setup.py --essai` sur la copie `V1\sans_refill\` : « Rien a changer » ;
  - `004_fin_pro_diff.py` GEN → PROJET : exactement ces 7 clés + 3 `track_width`, rien d'autre ;
  - `min_track_width` est **resté à 0,2** (écart V1-01).

### Critère 1 — netcompare et diff nominatif
- `netcompare.py --pcb … --sch … --kicad-cli …` (`V1\netcompare.json`) : **0 différence**. 73 composants, 73 empreintes, 252 pastilles, 86 nets.
- `diff_pcb.py --avant GEN --apres PROJET` (`V1\diff_pcb_generale.txt/.json`), types changés :
  - footprint 66 → 73 (+7 ~9) ;
  - gr_poly 0 → 133 ;
  - gr_text 30 → 31 (+4 −3 ~7) ;
  - segment 436 → 444 (+33 −25 ~60, champ `width` seulement) ;
  - via 68 → 68 (+14 −14) ;
  - zone_goutte 234 → 210 ;
  - **aucun autre type** : contours des zones non-goutte identiques à GEN (`mesures.json`) ; CRLF conservées (43 516, 0 LF seule).
- `diff_sch.py` racine : +15 / −0 / ~1. Ce sont lib_symbol TestPoint_EPTM:TP, TP1–TP7, #PWR016/#PWR017, 5 global_labels (B, A, BUS_12V_F, VDD, PCB_ADC) et U3 Value. Un seul nom de projet (60 instances) ; 0 référence en double. La racine est passée en LF (11 721 CRLF → 0). `Relais.kicad_sch` : 0 changement, octet pour octet (SHA = GEN).

**Changements prévus, retrouvés** (uuid courts) :
- **A01** : `.kicad_dru` = `003_FINAL.kicad_dru` = `UNIFIE_2026-12-16.kicad_dru` (3 SHA `2386A195…` identiques), 0 CR. Il contient U04 0,35, U12 `intersectsFrontCourtyard('U3')`, U13 `memberOfFootprint('U3')`, U10/U11 en dernier, U02 `track_width min 0.381`. Il est chargé (canari OUI 68/68). Classes : Default 0,508/0,3 via 0,7/0,3 ; GND 0,508 ; Alim_5V 0,508 (via 0,8/0,4) ; Alim_1A et Charge_LED inchangées ; 14 motifs.
- **A02** : les 14 vias de l'audit § 2.3 sont retirés et recréés **aux positions du plan, en 0,7/0,3** (14/14 conformes, tableau dans `mesures.txt`) : 284e9262→eb238ffd, e3e851f5→1d07f7b4, 9291a53f→777d9224, 77b310a9→e77838a2, 5aea7293→22a0a3c5, 00f98d94→282c1850, 95bd29c2→a048cfbe, f6f6f49e→2b6cf912, 74b9c60d→6addc7ed, 53f135fc→8fe205ae, ce3b9574→360302ea, 066fcefd→cbe6a119, b5a1f53f→3efa3c88, da2a21fe→f41ae59f. Tronçons : DB1 33ebfab8 (F.Cu) et ef42b6f1 (B.Cu) (123,1 ; 91,2)→(122,5 ; 90,75) ; GND 45cae505 (130,8 ; 98,9)→(130,6 ; 99,4).
- **A03** : 60 segments élargis sur place (uuid conservés, géométrie inchangée), 4 remplacés : cf84e176 A et 60f18847 B coupés aux TP ; c6ce949a et d618a545 VDD remplacés par 1b51e484 et 57b65fb0 en x 134,75.
- **A04** : 7 TP (voir critère 8) ; coupes au centre des TP. B 60f18847 → 59f3e7c5 + 911bf49b ; A cf84e176 → 69da9751 + d210c3a2 ; BUS_12V_F ba1f902b → 02b1eba6 + e1b03914 (1,27) ; VDD f45954ac → a2115682 + f6ee2660 (1,27). PCB_ADC ff087482 B.Cu 0,508 (137,9 ; 106,0)→(144 ; 106).
- **A05** : 3 textes de 0,8 retirés (0b3e158b, f07dd4a1, ff95d547) et 3 ajoutés en 1,0/0,15 (cdd73f1b « <- ICSP » centré (117,884 ; 91,8), 5742789c, 7cc8f6ad).
- **A06** : « ENTRÉE » c9c4d7ea, a958acf1, 36d4a47c : y 138,15 → 138,52.
- **A07** : U3 `PIC18F45K22-I/PT` au schéma et au PCB.
- **A10** (textes) : 6fa76200 F.Cu et d4515c2e F.SilkS « 003_Contrôleur_Phares_Aileron_Urgence V1 » ; 13b75b6f et bb372af8 « BACNAT - 16.12.2026 ».
- **C02** : U1 Référence (140,5 ; 85,6) → (140,5 ; 85,8) ; C6 (144 ; 107,25) → (140,8 ; 107,25).
- **A11** : 121 gr_poly EE1, 12 gr_poly EE3, gr_text 858da7d8 EE2.
- **C04** : `lib_TestPoint` et les 2 tables.
- **Exception b** : gouttes 234 → 210.

**Changements NON prévus par la lettre de l'audit, tous justifiés** :
1. Champs Référence de D9, Q7, U2, Q6, Q4 et D2 déplacés de 0,05 à 0,34 mm (étape FINITION). Ils corrigent les 11 `silk_overlap` que fait apparaître `min_silk_clearance` 0,15. Le DRC final n'a aucun `silk_overlap`.
2. « ENTRÉE » à y 138,52, contre 138,95 dans l'audit et 138,5 dans le plan : +0,02 mm en FINITION pour la même raison (0 `silk_overlap`).
3. « <- ICSP » : justification gauche (114,5) → centrée (117,884) ; l'emprise sur la carte est équivalente (MCP_CAPACITES : `add_board_text` donne la justification par défaut).
4. U1 Référence : déplacée de 0,2 mm vers le bas au lieu de « 1 mm vers le haut » (audit C02). Elle suit le plan préparé ; le DRC ne signale plus U1.
5. 14 vias neufs `(free yes)` et sans bloc `teardrops` (écart V1-04, à la main).
6. 3 extrémités CMD_REL_URGENCE en 129,199999 / 130,199999 (1 nm) : sans effet (DRC 0 non connecté, 0 `track_dangling`).
7. Fichier PCB renommé par la casse (`003_contrôleur…` → `003_Contrôleur…`, `save_board` du MCP). Même fichier pour Windows ; le renommage A10 unifiera la casse.

**Changements prévus ABSENTS** :
- `.kicad_pro` `min_track_width` 0,2 → 0,381 (003-A01, audit § 7 et PLAN_CORRECTIONS § 4) : écart V1-01. Le DRC le contrôle déjà par U02 (0 piste < 0,381).
- Note du schéma « F1 : 150 mA » → 250 mA : relue inchangée (texte 713392ea, 4e ligne « F1 : 150 mA ; F2 : 500 mA (à adapter à la charge) »). « QUAND TU CONTINUE LIS LE IDEE.MD » (71b8f36f) est présent. Statut À LA MAIN.
- Renommage des fichiers A10 : prévu pour un agent séparé.
- Cartouche « … / URGENCE » (M9, proposé, facultatif) : non fait, sans statut.
- 003-A08 (BOM) et 003-A09 (Gerber/implantation) : hors des étapes MCP, mais **aucun statut dans `correction.md`** (écart V1-02).

### Critère 2 — ERC kicad-cli (`V1\drc_projet\projet_erc.json`)
0 erreur, 11 avertissements, la même liste que l'audit § 2.4 (avant correction) :
- 9 `lib_symbol_mismatch` : JP2 (168,91 ; 95,25), #FLG01 (213,36 ; 26,67), #FLG02 (190,5 ; 43,18), D3, D5, D6, D7, D8, D9. Ce sont les copies embarquées dans le schéma, différentes de la bibliothèque, sans effet sur la netlist. Facultatif, à la main ; l'essai `update_symbol_from_library` de FINITION a laissé 9 → 9.
- 1 `missing_unit` : K7, unité C non placée (proposition B01, non appliquée).
- 1 `multiple_net_names` : VDD/+5V (#PWR012), voulu (proposition B02, non appliquée).

### Critère 3 — DRC projet (`drc_copie.py --projet PROJET …`, `V1\drc_projet\`)
- Canari **OUI {vias 68, assertion_canari 68}**. 12 violations, toutes `warning`. **0 erreur, 0 non connecté, parité 0**.
- 11 `silk_over_copper` (règle U08, de 0,090 à 0,096 mm), tous sur des **graphismes de bibliothèque** :
  - F1 : 4 segments (103,1/107,0 ; 107,5/113,5) ;
  - F2 : 4 segments (195,3/201,3 ; 111,0/114,9) ;
  - D2 : 1 segment (195,35 ; 130,85) ;
  - logo U4 : 1 polygone, cité 2 fois (contre R17.2 et R18.2).
  - Décision Q2 ; JLC rogne la sérigraphie sur le cuivre nu.
- 1 `lib_footprint_mismatch` : C7 (153,76 ; 83,3), existant (arrondi de 2 µm, essai FINITION documenté).
- `004_drc_compare.py` `finition\fin\projet_drc.json` ↔ V1 : 0/0/0. Le DRC final ne cite aucun objet des easter eggs.

### Critère 4 — pcbcheck (`V1\pcbcheck.json`, `V1\pcbcheck_derog.json`)
- `pcbcheck.py --rules regles_unifiees.json --card 003` : **20 violations**. Ce sont 6 pistes signal < 0,508 hors du pied QFP, 4 vias de signal ≠ 0,7/0,3, 9 textes cuivre < 1,5 mm et 1 ligne de traits de sérigraphie < 0,15. Vias : R06 0 (minimum 1,004 mm, via GND (130,6 ; 99,4) ↔ U3.28), anneau minimum 0,2.
- `pcbcheck_derog.py --derog 003\derogations.json --pcb …` : **20 couvertes, 0 non couverte, code 0**. 6 dérogations, toutes `decidee` : D-003-01 1/1 (406 traits), D-003-02 1/1 (3), D-003-03 1/1 (24), D-003-04 6/6, D-003-05 4/4, D-003-06 9/9.

### Critère 5 — DRC JLC (`drc_copie.py --dru scripts\audit_JLC.kicad_dru --sans-erc`, `V1\drc_jlc\`)
Canari OUI 68/68. 12 violations : les mêmes 11 `silk_over_copper` (règle « JLC sérigraphie ») + C7. **0 violation de cuivre ou de perçage**, 0 non connecté, parité 0.

### Critère 6 — Easter eggs
- Preuves de S3 relancées par moi :
  - `004_drc_compare.py` `S3\avant_ee\avant_ee_drc.json` → `S3\apres_ee\apres_ee_drc.json` : 12 → 12, seulement avant 0, seulement après 0, description changée 0 ;
  - netcompare avant et après : 0 différence (73/73/252/86) ;
  - `diff_pcb` entre les deux sous-copies : **+133 gr_poly, +1 gr_text, rien d'autre** (`V1\diff_ee_avant_apres.json`).
- Mesures (`003_verif1_mesures.py`) :
  - **EE1 « KART EPTM 2026 »** : 121 polygones pleins (`fill yes`), B.SilkS, trait 0,15. Boîte (172,625 ; 74,875)–(192,375 ; 76,625), hauteur 1,75 mm (glyphe 1,6 + trait). Point minimal 0,10 + 0,15 = 0,25 mm. Pastille de face B la plus proche TP5.1 à 2,525 mm ; via à 14,4 mm. Courtyard le plus proche TP5 à 2,025 mm, 0 recouvert. Texte requis le plus proche (nom de carte, boîte estimée) à 2,07 mm. Cuivre Charge_LED/48 V ≥ 64 mm. **Miroir vérifié** : ma vue de dessous (`V1\EE1_vue_dessous_miroir.png`) se lit « KART EPTM 2026 » à l'endroit.
  - **EE2 « GO KART GO »** : F.SilkS, 1,5/0,2, centre (185,75 ; 75,75). Pastille de face F à plus de 5 mm, via à 20,1 mm. Courtyard J9 à 3,29 mm, 0 recouvert. Texte requis à 1,97 mm (boîte estimée). Cuivre 48 V ≥ 68 mm.
  - **EE3 damier** : 12 polygones pleins B.SilkS (171 ; 102)–(177 ; 106), cases de 1,0 mm, trait 0,15. Pastille TP3.1 à 3,9 mm, via à 9,0 mm, courtyard TP3 à 5,0 mm, cuivre 48 V ≥ 42 mm.
  - Nets Charge_LED/48 V d'après les motifs du `.kicad_pro` : GND_IN, GND_OUT, PCB_GND_IN, PCB_V_IN, V_IN, V_OUT.
  - Bilan : 3 easter eggs, sérigraphie seulement, aucun sur une pastille, un courtyard ou un texte requis, aucun près du 48 V ; texte ≥ 1,0 mm ; trait ≥ 0,15 mm.

### Critère 8 — mesures indépendantes (`V1\mesures.txt`)
- **14 vias déplacés** : 14/14 aux positions de l'audit § 2.3, 0,7/0,3. Vias {0,7/0,3 : 57 ; 1,0/0,5 : 11}, 68 au total. R06 GEN : 14 vias < 1,0 mm (= la liste A02 exactement, minimum 0,6915). R06 actuel : **0 via < 1,0** (minimum 1,0041). pcbcheck : 0 non couvert.
- **Pistes** : 444 segments, 0 arc. {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169}, minimum 0,381, **0 piste < 0,381**. Les 64 segments à 0,30 de GEN : 60 présents et élargis (géométrie inchangée), 4 remplacés.
- **0,381 sur les 10 uuid prévus seulement** : 80777541, 1d1edbb8, d958b674, 54351211, 1127e678, c1a7a6c5, 6944d93f, dc4c3212, plus 1b51e484 et 57b65fb0 (VDD n° 63/64 recréés, x 134,75 comme le plan). Les 6 hors du pied = D-003-04 (6/6).
- **Quartz** : OSC1 6 segments, OSC2 4 segments. 0 retiré, 0 ajouté, 0 géométrie changée, largeur seulement (0,30 → 0,508, et c1a7a6c5 → 0,381, autorisé par la note du chef de projet, point 2). 0 via ; aucun TP sur OSC1/OSC2.
- **7 TP** : tous conformes au plan (net, position à 0,002 mm, rotation), pastille ronde 2,2 / perçage 1,0, F.Cu.
  - TP1 B (175,004 ; 85 ; 90°), 2 segments au centre ;
  - TP2 A (181,007 ; 90,2 ; 270°), 2 segments ;
  - TP3 BUS_12V_F, valeur 12V (170,967 ; 97 ; 90°), 2 segments ;
  - TP4 VDD (159 ; 88,3 ; 0°), 2 segments ;
  - TP5 GND `_GND` (169 ; 76), raccordé par la zone ;
  - TP6 GND `_GND` (103 ; 130 ; 90°), raccordé par la zone ;
  - TP7 PCB_ADC, valeur DAC (144 ; 106), 1 segment.
- **Textes** : A05, les 3 textes sont en h 1,0 / t 0,15 ; textes de sérigraphie de carte h ≥ 1,0, t ≥ 0,15. A06 : 0 `silk_overlap`. A10 : « …_Urgence V1 » et « BACNAT - 16.12.2026 » existent chacun une fois en F.Cu et une fois en F.SilkS, écart 0,0 mm, h 1,4. 0 texte (gr_text + champs d'empreinte) contenant « 03.12.2026 » ou finissant par « Aileron V1 ».
- **U3** : `PIC18F45K22-I/PT` au schéma et au PCB. **4 vias 1,0/0,5 gardées** (21659f85 IN_OUT, 2c6baaf3 et af02c704 CMD_IN, 82071a30 CMD_MES) ; les 11 vias 1,0/0,5 sont identiques à GEN (uuid, net, position).
- **`.kicad_dru` = 003_FINAL**, classes à 0,508, tables `${KIPRJMOD}/lib_TestPoint/…` (4 bibliothèques chacune), 2 `.kicad_mod` aux SHA du 001 (88217419…, 8C181051…), Board Setup et gouttes : voir le critère 7.
- **Trous** : 68 vias + 61 PTH + 10 NPTH = **139** (= critère de A09). GEN : 132.
- **Statuts dans `correction.md`** : présents pour A01–A07, A10, A11, C02, C04, gouttes (= C01, sans l'identifiant), Board Setup et les points à la main. **Absents pour 003-A08 (BOM) et 003-A09 (Gerber/implantation)** ; C03 (banc) seulement dans les recommandations ; A01 marqué CORRIGÉ sans `min_track_width`.

### Critère 9 — rien de supprimé, rien d'interdit
- 312 fichiers dans GEN (récursif) : **312 présents** dans PROJET. 306 identiques (SHA) et 6 modifiés, tous prévus : `.kicad_dru`, `.kicad_pcb`, `.kicad_pro`, `.kicad_sch` racine, `fp-lib-table`, `sym-lib-table`. Relais, `.kicad_prl`, `_drc_violations.json`, `.dsn`, `ERC.rpt` et les 8 dossiers `_sauvegarde_2026-12-0x` sont identiques.
- Fichiers modifiés après 16.12.2026 16:31 : 0 dans `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis`, `doc\compte_google_commandes`.
- Brochage RJ12 identique à GEN : J9/J11 1/6 BUS_12V, 2/5 GND, 3 A, 4 B ; J1 RESET, VDD, GND, DB0, DB1, NC. Quartz non re-routé. Aucun chemin d'arrêt d'urgence ajouté (diff_sch : seulement les TP, les labels et U3). Propositions B01–B05 non appliquées.

### Critère 10 — points laissés à la main
Sources : `MCP_CAPACITES_2026-12-16.md` (l. 43, 50–55, 65, 75) et descriptions d'outils lues par ToolSearch (`add_schematic_text`, `list_schematic_texts`, `delete_schematic_net_label`, `lint_schematic_cosmetic`, `add_via`, `replace_component`, `kicad_run_action_plugin`, `set_design_rules`, `get_design_rules`, `set_schematic_paper`, `set_sheet_property`).

| Point | Verdict |
|---|---|
| Note « F1 : 150 mA » → 250 mA | **Impossible par le MCP**, confirmé. `add_schematic_text` ajoute seulement ; `delete_schematic_net_label` ne supprime qu'un label de net ; aucun outil n'édite ni ne supprime un `text`. L'édition en texte du `.kicad_sch` est interdite. |
| 14 vias `(free yes)` sans goutte | **Impossible**, confirmé. `add_via` n'a que `net`, `position` et `viaType` ; aucun outil « teardrop ». La régénération kicad-cli (exception b) ne les traite pas (mesuré : 0 goutte). `kicad_run_action_plugin` et les outils `kicad_gui_*` agissent dans Pcbnew par clics ou plugin, ce qui est interdit (« jamais pcbnew ni clics »). |
| Enregistrement Eeschema après renommage (128 instances) | Impossible (sonde MCP_CAPACITES) ; il dépend aussi d'un autre agent. |
| 9 `lib_symbol_mismatch`, C7 `lib_footprint_mismatch` | Facultatifs. Outils essayés sur copie en FINITION : sans gain ou avec dégradation (preuves dans `correction.md`). Laisser à la main est justifié. |
| Traits 0,10 des entretoises (bibliothèque partagée) | Aucun outil sur les `fp_line` ; la bibliothèque commune aux 4 cartes est hors du périmètre de la carte. Justifié. |
| `min_track_width` 0,2 → 0,381 (A01) | **Faisable** : `set_design_rules` a le paramètre `minTrackWidth` (description lue), et l'exception (a) le permet aussi (ajouter la clé à `REGLES` de `pro_board_setup.py`). Écart V1-01. |
| Cartouche « / URGENCE » (M9) | Aucun outil de `title_block` trouvé (`set_schematic_paper` = format seulement ; `set_sheet_property` = propriétés de feuille hiérarchique). Facultatif. |

## HYPOTHÈSES
- H1 : les 14 gouttes « sans ancrage » sont des gouttes piste-piste (changement de largeur 0,381 ↔ 0,508 ou 1,27), générées par KiCad. FAIT à l'appui : fichier identique après régénération par kicad-cli, et 13 des 15 lignes de défaut citent un segment à 0,381 ou une piste VDD. La largeur exacte des pistes VDD 03deb315 et 3190b0a8 n'a pas été relue : NON VÉRIFIÉ.
- H2 : les boîtes de EE2 et des textes requis sont estimées (police non rendue, 0,86 × h par caractère). Les marges de 1,97 à 2,07 mm sont donc approchées à ± 0,5 mm près ; le DRC (U08, `silk_overlap`) ne signale rien.
- H3 : `set_design_rules(minTrackWidth=0.381)` pourrait réécrire d'autres clés du `.kicad_pro` (non testé). La voie la plus sûre est l'exception (a), avec contrôle par `004_fin_pro_diff.py`.

## ÉCARTS (constat précis → correction demandée)

| ID | Gravité | Constat | Correction demandée | Faisable MCP/exception |
|---|---|---|---|---|
| V1-01 | MINEUR | `.kicad_pro` `rules.min_track_width` = **0,2** (GEN 0,2). L'audit § 7 / PLAN_CORRECTIONS 003-A01 demande 0,381, et `correction.md` marque A01 « CORRIGÉ ». Le DRC applique déjà U02 (`track_width min 0.381mm`) : 0 piste < 0,381, aucun effet sur la carte. | Exception (a) : ajouter `('rules', 'min_track_width', 0.381, False)` à `REGLES` de `pro_board_setup.py`, puis `--essai` sur copie, puis écriture (KiCad et MCP fermés, 0 `.lck`), `004_fin_pro_diff.py` GEN → projet (attendu : 8 clés + 3 `track_width`), `drc_copie.py` (attendu : 12 avertissements, 0 erreur). Sinon, corriger le statut d'A01 en « CORRIGÉ sauf min_track_width ». | oui |
| V1-02 | MINEUR | `correction.md` : aucun statut pour **003-A08** (BOM) ni **003-A09** (Gerber + implantation, 139 trous attendus) ; 003-C01 (gouttes) n'est pas nommé et 003-C03 (banc) n'est que dans les recommandations ; M9 (cartouche, facultatif) n'a pas de statut. | Ajouter au tableau récapitulatif : A08 « À FAIRE (agent BOM) », A09 « À FAIRE après le renommage A10 (agent Gerber) ; critère 139 trous, mesuré aujourd'hui 68 + 61 + 10 = 139 », C01 = ligne « Gouttes et remplissage », C03 « À FAIRE AU BANC », M9 « NON FAIT (facultatif, aucun outil) ». Texte seulement. | oui |
| V1-03 | MINEUR | `correction.md` (FINITION) qualifie les 14 gouttes « sans ancrage » de « bruit de méthode (12 sur la référence GÉNÉRALE du 004) » et donne « avant 25 sans ancrage ». Mesure sur la GEN du 003 : 6 sans ancrage. Les 14 actuelles sont au bout de segments à 0,381 et de pistes VDD : gouttes piste-piste de KiCad (H1), le fichier étant identique après régénération. | Remplacer l'explication par la mesure : « 14 gouttes piste-piste (changements de largeur), identiques après régénération kicad-cli (SHA inchangé, `verif_1\refill_save`) ». Aucune modification de carte. | oui |
| V1-04 | MINEUR | Les 14 vias neufs (A02) sont `(free yes)` sans bloc `teardrops` : 0 goutte, contre une goutte par piste sur les 14 anciens. Non prévu par le plan ; sans effet électrique (DRC 0 erreur, 0 non connecté). | À la main (déjà dans `A_FAIRE_A_LA_MAIN.md` § 3) : Pcbnew, sélectionner les 14 vias, décocher « Libre », activer les gouttes, Édition → Gouttes → régénérer, remplir, enregistrer ; puis `drc_copie.py`, netcompare, `pcbcheck_derog.py`, `pro_board_setup.py --essai`. | non |

## RECOMMANDATIONS
1. Corriger V1-01 (exception a) et V1-02 / V1-03 (texte de `correction.md`) avant le renommage A10 ; le PCB ne change pas. La carte reste alors au SHA `591CE7CE…97DE` ; seul le `.kicad_pro` change pour V1-01.
2. Renommage A10 (agent séparé) à partir de ce PCB, puis relancer exactement les commandes de ce rapport (attendus : netcompare 0, DRC 12 avertissements / 0 erreur, JLC 0 cuivre/perçage, pcbcheck_derog code 0, `pro_board_setup.py --essai` « Rien à changer », 139 trous).
3. À la main, en une seule session KiCad après le renommage (liste de `A_FAIRE_A_LA_MAIN.md` § 3, confirmée par le critère 10) :
   - note « F1 : 250 mA » ;
   - enregistrement Eeschema (128 instances) ;
   - si voulu : 14 vias libres + gouttes, symboles depuis la bibliothèque, C7, entretoises à 0,15 ;
   - au banc : SW2 et G6S.

## Commandes exécutées (PowerShell 5.1, Python système sauf mention)
- `Get-FileHash` des 11 fichiers de PROJET ; recherche de `*.lck` (récursif) → 0.
- `scripts\netcompare.py --pcb PROJET\003_Contrôleur_Phares_Aileron.kicad_pcb --sch PROJET\003_Contrôleur_Phares_Aileron.kicad_sch --kicad-cli … --json V1\netcompare.json` → 0 différence.
- `scripts\diff_pcb.py --avant GEN\003_contrôleur_phares_aileron.kicad_pcb --apres PROJET\… --json V1\diff_pcb_generale.json`.
- `scripts\diff_sch.py`, une fois pour la racine et une fois pour Relais (`V1\diff_sch_racine.*`, `V1\diff_sch_relais.*`).
- `scripts\drc_copie.py --projet PROJET --pcb 003_Contrôleur_Phares_Aileron.kicad_pcb --sch 003_Contrôleur_Phares_Aileron.kicad_sch --sortie V1\drc_projet --nom projet --kicad-cli …` → code 0.
- `scripts\drc_copie.py … --sortie V1\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc` → code 0.
- `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm -o V1\sans_refill_drc.json V1\sans_refill\…kicad_pcb` (copie) ; idem avec `--refill-zones --save-board -o V1\refill_save_drc.json` sur `V1\refill_save\` (copie) → SHA inchangé.
- `scripts\004_drc_compare.py` : projet ↔ sans refill, projet ↔ refill+save, `finition\fin` ↔ V1, projet ↔ JLC, `S3\avant_ee` ↔ `S3\apres_ee` → 0 seulement A, 0 seulement B.
- `scripts\pcbcheck.py --pcb PROJET\… --rules scripts\regles_unifiees.json --card 003 --json V1\pcbcheck.json` ; `scripts\pcbcheck_derog.py --pcbcheck V1\pcbcheck.json --derog 003\derogations.json --pcb PROJET\… --json V1\pcbcheck_derog.json` → code 0.
- `scripts\004_fin_gouttes.py --avant GEN\… --apres PROJET\… --json V1\gouttes.json`.
- `scripts\004_fin_pro_diff.py GEN\….kicad_pro PROJET\….kicad_pro` ; `scripts\pro_board_setup.py --pro V1\sans_refill\…\….kicad_pro --sauvegarde V1\pro_essai_sauvegarde --essai` → « Rien a changer ».
- `scripts\003_verif1_mesures.py --pcb PROJET\… --avant GEN\… --pro PROJET\….kicad_pro --sch PROJET\….kicad_sch --json V1\mesures.json` → code 0.
- Python KiCad (Pillow) : rendu des polygones EE1 (`V1\EE1_vue_*.png`).
- Contrôle GEN → PROJET des 312 fichiers (présence, SHA) ; fichiers modifiés après 16:31 dans les 5 dossiers hors périmètre → 0.
