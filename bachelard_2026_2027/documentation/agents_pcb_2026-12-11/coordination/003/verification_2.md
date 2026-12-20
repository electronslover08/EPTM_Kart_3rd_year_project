# Vérification indépendante n° 2 — carte 003 (003_Contrôleur_Phares_Aileron) — 16.12.2026

Vérificateur : agent indépendant, **sans MCP**. Aucun outil `mcp__kicad__*` n'a été appelé. Pour le critère 10, j'ai seulement lu par ToolSearch les descriptions de 10 outils. Aucun fichier de projet n'a été écrit. Copies et sorties : `COORD\003\correction_2026-12-16\verif_2\` (V2). Mesures refaites entre 21:05 et 21:12 sur les fichiers **enregistrés**, après la fin de FINITION n° 2 (21:05).

Chemins abrégés :
- PROJET = `CE\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` ;
- GEN = `CE\_sauvegardes\2026-12-16_1631_avant_corrections\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` ;
- `py` = Python système ; scripts = `COORD\scripts\`.

Deux nouveaux scripts, en lecture seule, chacun avec py_compile 0, pyflakes 0 et exécution réelle avec le code 0 :
- `scripts\003_verif2_gouttes_piste.py` : classe les gouttes sans ancrage via/pastille ;
- `scripts\003_verif2_lit_pro.py` : relit le Board Setup et les classes du `.kicad_pro`.

Le script de la vérification 1, `scripts\003_verif1_mesures.py`, a été réutilisé tel quel. Sorties : `V2\mesures.json` / `mesures.txt`.

## Verdict

**Les critères 1 à 9 sont tous remplis. Le critère 10 ne relève aucun écart** : chaque point laissé à la main est impossible par le MCP comme par les exceptions (a) et (b).

La carte a 0 erreur DRC, 0 non connecté, une parité 0 et un netcompare à 0. Le DRC JLC donne 0 violation de cuivre ou de perçage. pcbcheck_derog renvoie le code 0, avec 20 violations sur 20 couvertes. Le fichier contrôlé est le fichier enregistré (11/11 SHA-256 = fin de FINITION n° 2), et il n'y a aucun `.lck`.

L'écart V1-01 de la vérification 1 (`min_track_width`) est corrigé (0,381), ainsi que les écarts V1-02 et V1-03 (dossier). L'écart V1-04 (14 vias libres sans goutte) reste à la main, et c'est justifié.

| # | Critère | Résultat mesuré | OK |
|---|---|---|---|
| 1 | netcompare 0 ; diff = changements prévus | 0 différence (73 / 73 / 252 / 86) ; diff nominatif = liste A + C + FINITION + ARRONDIS, 0 changement non justifié | oui |
| 2 | ERC 0 erreur | 0 erreur, 11 avertissements, tous expliqués (déjà présents dans l'audit) | oui |
| 3 | DRC projet | canari OUI 68/68 ; 0 erreur ; 0 non connecté ; parité 0 ; 12 avertissements justifiés | oui |
| 4 | pcbcheck + dérogations | 20 violations, 20 couvertes, 0 non couverte, code 0 ; 6/6 dérogations au compte exact | oui |
| 5 | DRC JLC | 0 cuivre/perçage (12 avertissements = mêmes objets, règle JLC) | oui |
| 6 | Easter eggs | 3, en sérigraphie seule ; DRC avant/après 12 = 12 (0/0/0) ; netcompare 0 = 0 ; texte ≥ 1,0, trait ≥ 0,15 | oui |
| 7 | Fichier contrôlé | 11/11 SHA ; 0 `.lck` ; DRC sans / avec refill 0/0/0 ; régénération = 0/0/0 ; Board Setup aux cibles | oui |
| 8 | Statuts + mesures indépendantes | tous les identifiants A/C ont un statut ; toutes les mesures sont conformes ; contour conforme à la règle | oui |
| 9 | Rien de supprimé, rien d'interdit | 312/312 fichiers GEN du projet présents, 354/354 du dossier de la carte ; 0 fichier hors périmètre modifié | oui |
| 10 | Points à la main | 7 points, tous impossibles par le MCP ou les exceptions | aucun écart |

## FAITS (avec source)

### Critère 7 — fichier contrôlé (fait en premier, 21:05, puis refait à 21:12)
- `*.lck` dans PROJET (récursif, `-Force`) : **0** au début et **0** à la fin. `JETON_MCP.txt` : « LIBRE / 003 Etape FIN … fin 21:05, jeton libre ».
- `Get-FileHash` des 11 fichiers de PROJET = `finition_2\fin\sha256_fin.txt` : **11/11 égaux**, au début et à la fin.
  - pcb `690E6838F7B8A60B808EE2F8F4AA99649ABE8021B4F5C3324E25AEA74CFB6936` (1 581 537 o, 20:48:40) ;
  - pro `31788F1FEA11BF9A29B845D5419BB5B9FB9F4F2201B854006A36453870DC6392` (19 975 o) ;
  - sch `60836D4E…4997` ;
  - Relais `2E72575F…8D8B` ;
  - dru `2386A195…36FB` ;
  - fp-lib-table `E40572EE…6C78` ;
  - sym-lib-table `193D2396…6215`.
- `drc_copie.py` : « SHA-256 du projet d'origine inchangé : True (5 fichiers) ; PCB de la sous-copie inchangé : True ».
- **Remplissage à jour** : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm` **sans** `--refill-zones`, sur la copie complète `V2\sans_refill_complet\` (29 fichiers) : 12 violations, 0 non connecté, parité 0. `004_drc_compare.py` contre le DRC avec refill : seulement A 0, seulement B 0, description changée 0.
- **Gouttes régénérées** : même commande avec `--refill-zones --save-board`, sur la copie `V2\refill_save_complet\` seulement. Résultat : « PCB sauvegardé », SHA `87E45AB6…718B`, même taille (1 581 537 o), le même SHA que la copie de FINITION n° 2.
  - `diff_pcb.py` projet → copie : **+0 −0 ~0** ;
  - `004_verif3_blocs.py` : 977 blocs des deux côtés, **multiensemble identique** (seulement A 0, seulement B 0) ; seul l'ordre diffère (208 rangs, blocs `zone`) ;
  - `004_fin_gouttes.py` projet → copie : 210 → 210, ancrages perdus 0, gagnés 0 ;
  - DRC de la copie : 0/0/0 contre le projet.
  - Le fichier enregistré contient donc exactement le remplissage et les gouttes que KiCad recalcule.
- **Gouttes sans ancrage** (`004_fin_gouttes.py` puis `003_verif2_gouttes_piste.py`, `V2\gouttes*.txt/.json`). Sur 210 gouttes :
  - 195 sont ancrées à un via ou une pastille, avec une piste ;
  - 14 n'ont pas d'ancrage via/pastille ;
  - 1 n'a pas de piste.
  - Mesure des 14 : **14/14 sont au point où la piste attachée rejoint, par une extrémité commune (< 0,001 mm), une piste PLUS LARGE du même net et de la même couche**. Ce sont 10 changements 0,381 → 0,508 (DAC_CS ×5, SPI1_SCK ×2, VDD 1b51e484, B 80777541, OSC1 c1a7a6c5) et 4 changements 0,508 → 1,27 (VDD 3190b0a8 ×2, 03deb315 ×2). Aucune pastille du même net n'est à < 1 mm, sauf U3.37 : 1 seul sommet, à 0,0089 mm. Ce sont donc des gouttes piste-piste.
  - Les largeurs de 3190b0a8 et 03deb315, restées NON VÉRIFIÉES en vérification 1, sont mesurées : **0,508**, jointes à des pistes de 1,27.
  - Les 4 gouttes VDD 0,508 → 1,27 et la goutte « sans piste » de R12.1 (CMD_REL_MAN_RC, (119,102 ; 99,3)) **existaient déjà dans GEN** (GEN : 234 gouttes, 6 sans ancrage, 1 sans piste).
  - Aucune goutte périmée.
- **Board Setup** (`003_verif2_lit_pro.py`, `V2\board_setup_relu.txt`) :
  - rules : `min_track_width` **0,381**, `min_hole_clearance` **0,35**, `min_hole_to_hole` **0,5**, `min_text_height` **1,0**, `min_text_thickness` **0,15**, `min_silk_clearance` **0,15** ;
  - defaults : `silk_line_width` **0,15**, `silk_text_thickness` **0,15**, taille 1,0/1,0.
  - `pro_board_setup.py --pro V2\sans_refill_complet\….kicad_pro --sauvegarde V2\pro_essai_sauvegarde --essai` : « Rien a changer », code 0.
  - `004_fin_pro_diff.py` GEN → PROJET (`V2\pro_diff_generale.txt`) : **exactement 11 clés**, soit 8 du Board Setup (les 7 ci-dessus + `min_track_width` 0,2 → 0,381) et 3 `track_width` de classe (0,3 / 0,5 / 0,5 → 0,508). Rien d'autre.

### Critère 1 — netcompare et diff nominatif
- `py scripts\netcompare.py --pcb PROJET\003_Contrôleur_Phares_Aileron.kicad_pcb --sch PROJET\003_Contrôleur_Phares_Aileron.kicad_sch --kicad-cli … --json V2\netcompare.json` : **DIFFERENCES : 0**. 73 composants, 73 empreintes, 252 pastilles, 86 nets.
- `py scripts\diff_pcb.py --avant GEN\003_contrôleur_phares_aileron.kicad_pcb --apres PROJET\… --json V2\diff_pcb_generale.json` (`V2\diff_pcb_generale.txt`). Fins de ligne CRLF : 41 607 → 43 723, 0 LF seule. Résultat par type :

| Type | Avant → après | Détail | Prévu par |
|---|---|---|---|
| footprint | 66 → 73 | +7 TP1–TP7 ; ~9 = U3 (valeur), U1 et C6 (Référence, C02), Q4, Q6, Q7, U2, D2, D9 (Référence, FINITION `silk_overlap`) | A04, A07, C02, FINITION |
| gr_arc | 0 → 4 | e742ae7e, 33e1c975, da74c48b, b548efdd, tous R 5, trait 0,15 | ARR-1/2 |
| gr_line | 4 → 4 | −4 rectangulaires de 0,10 (89b36784, 14c2df2c, e2a7531c, 9cded23b) ; +4 de 0,15 (b5d50792, d081dc13, f4c219f5, cea3c0fe) | ARR-1/2 |
| gr_poly | 0 → 133 | B.SilkS, 121 pour EE1 + 12 pour EE3 | A11 |
| gr_text | 30 → 31 | −3 de 0,8 (0b3e158b, f07dd4a1, ff95d547) ; +3 de 1,0/0,15 (cdd73f1b, 5742789c, 7cc8f6ad) ; +1 EE2 858da7d8 ; ~7 = 4 textes nom/BACNAT (texte) + 3 « ENTRÉE » (y 138,15 → 138,52) | A05, A10, A11, A06 |
| segment | 436 → 444 | ~60 (largeur seule) ; −25 (19 sur les 14 vias A02 + 6 coupés/remplacés A03/A04) ; +33 | A02, A03, A04 |
| via | 68 → 68 | −14 (liste A02) ; +14 (positions du plan, 0,7/0,3) | A02 |
| zone_goutte | 234 → 210 | régénération | C01 (exception b) |

  Aucun autre type n'a changé. Les contours des zones non-goutte sont identiques à GEN (`mesures.json`).
- `diff_sch.py` racine (`V2\diff_sch_racine.txt`) : **+15 / −0 / ~1**. Ce sont lib_symbol TestPoint_EPTM:TP, TP1–TP7, #PWR016/#PWR017, 5 global_labels (B, A, BUS_12V_F, VDD, PCB_ADC) et la valeur de U3 (PIC18F45K22-IP → PIC18F45K22-I/PT). Un seul nom de projet (60 instances), 0 référence en double. Fichier passé en LF : 11 721 CRLF → 0 (piège F5 connu).
- `Relais.kicad_sch` : 0/0/0, octet pour octet (SHA = GEN).
- **Changements non prévus par la lettre de l'audit, tous justifiés** (déjà listés en V1, inchangés) :
  - 6 champs Référence (D9, Q7, U2, Q6, Q4, D2) et « ENTRÉE » à y 138,52 au lieu de 138,95 : `silk_overlap` révélés par `min_silk_clearance` 0,15 ; DRC 0 `silk_overlap` ;
  - « <- ICSP » centré (justification par défaut de `add_board_text`) ;
  - U1 déplacée de 0,2 mm (plan préparé) ;
  - 14 vias `(free yes)` sans goutte (à la main) ;
  - extrémités à 1 nm (129,199999) ;
  - casse du nom du `.kicad_pcb` (le renommage A10 l'unifiera).
- **Changements prévus encore absents** : renommage des fichiers A10 (agent séparé) ; note « F1 : 250 mA » (à la main) ; cartouche M9 (facultatif) ; A08 (BOM) et A09 (Gerber), qui sont des étapes de fabrication après A10. Tous ont un statut dans `correction.md`.

### Critère 2 — ERC kicad-cli (`V2\drc_projet\projet_erc.json`)
0 erreur et 11 avertissements, la même liste qu'avant la correction :
- 9 `lib_symbol_mismatch` : JP2, #FLG01, #FLG02, D3, D5, D6, D7, D8, D9. Ce sont des copies embarquées dans le schéma ; à la main, facultatif. L'essai de FINITION avec `update_symbol_from_library` a laissé 9 → 9.
- 1 `missing_unit` : K7, unité C (proposition B01, non appliquée).
- 1 `multiple_net_names` : VDD / +5V, voulu (proposition B02, non appliquée).

### Critère 3 — DRC projet
Commande : `py scripts\drc_copie.py --projet PROJET --pcb 003_Contrôleur_Phares_Aileron.kicad_pcb --sch 003_Contrôleur_Phares_Aileron.kicad_sch --sortie V2\drc_projet --nom projet --kicad-cli …`, code 0.
- **Canari OUI {vias 68, assertion_canari 68}**.
- 12 violations, toutes `warning`. **0 erreur, 0 non connecté, parité 0**.
- 11 `silk_over_copper` (U08, de 0,090 à 0,096 mm), tous sur des graphismes de bibliothèque : F1 ×4, F2 ×4, D2 ×1 et le logo U4 ×2 (R17.2, R18.2). Ils sont acceptés par Q2, et JLC rogne la sérigraphie sur le cuivre nu.
- 1 `lib_footprint_mismatch` C7 : arrondi de 2 µm, déjà présent.
- 0 `copper_edge_clearance`, 0 `silk_edge_clearance`.
- `004_drc_compare.py` `finition_2\fin\drc_projet\projet_drc.json` ↔ V2 : 0/0/0.

### Critère 4 — pcbcheck
- `py scripts\pcbcheck.py --pcb PROJET\… --rules scripts\regles_unifiees.json --card 003 --json V2\pcbcheck.json` : **20 violations**. Ce sont 6 pistes < 0,508 hors du pied du QFP, 4 vias ≠ 0,7/0,3, 9 textes cuivre < 1,5 mm et 1 ligne de traits de sérigraphie < 0,15.
- `py scripts\pcbcheck_derog.py --pcbcheck V2\pcbcheck.json --derog COORD\003\derogations.json --pcb PROJET\… --json V2\pcbcheck_derog.json` : **20 couvertes, 0 non couverte, code 0**. 6 dérogations, toutes décidées : D-003-01 1/1 (406 traits), D-003-02 1/1 (3), D-003-03 1/1 (24), D-003-04 6/6, D-003-05 4/4, D-003-06 9/9. SHA de `derogations.json` : `ED7E79F4…A6C4`.

### Critère 5 — DRC JLC
Commande : `drc_copie.py … --sortie V2\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc`, code 0.
- Canari OUI 68/68.
- 12 violations : les 11 mêmes `silk_over_copper` (règle « JLC sérigraphie ») et C7.
- **0 violation de cuivre ou de perçage**, 0 non connecté, parité 0.

### Critère 6 — Easter eggs
- `004_drc_compare.py` `S3\avant_ee\avant_ee_drc.json` → `S3\apres_ee\apres_ee_drc.json` : 12 → 12, 0/0/0.
- `S3\avant_ee\netcompare.json` et `S3\apres_ee\netcompare.json` : `differences` 0 et 0 (73/73/252/86).
- Mesures V2 (`mesures.json`) :
  - **EE1** : 121 polygones B.SilkS pleins, trait 0,15, hauteur 1,75 mm. Pastille de face B la plus proche : TP5.1 à 2,525 mm. Via à 14,4 mm. Courtyard TP5 à 2,025 mm, 0 recouvert. Texte requis à 2,065 mm. Cuivre 48 V à ≥ 64,8 mm. Miroir vérifié en V1 (rendu), géométrie inchangée.
  - **EE2** : « GO KART GO », F.SilkS, 1,5/0,2. Courtyard J9 à 3,285 mm. Texte requis à 1,965 mm (boîte estimée). Cuivre 48 V à ≥ 68,7 mm.
  - **EE3** : 12 polygones B.SilkS, trait 0,15. TP3.1 à 3,9 mm, courtyard à 5,0 mm, cuivre 48 V à ≥ 42,4 mm.
- Le DRC final ne cite aucun objet des easter eggs.

### Critère 8 — statuts et mesures indépendantes
- **Statuts dans `correction.md`** : tous les identifiants de l'audit en ont un.
  - A01–A07, A10, A11, C01, C02, C04 : CORRIGÉ ;
  - A08 et A09 : À FAIRE (fabrication) ;
  - C03 : À FAIRE AU BANC ;
  - M9 : NON FAIT (facultatif).
  - Contrôle : 11 A + 4 C dans l'audit (`Select-String`), tous présents dans `correction.md`.
- **14 vias A02** : 14/14 retirés et recréés aux positions du plan, en 0,7/0,3. R06 : GEN 14 vias < 1,0 mm (exactement la liste A02, minimum 0,6915) ; actuel **0** (minimum 1,0041). Non couvert : 0.
- **Pistes** : 444 segments, 0 arc ; {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169} ; **0 < 0,381**.
  - Les 10 à 0,381 sont exactement les uuid prévus : 80777541, 1d1edbb8, d958b674, 54351211, 1127e678, c1a7a6c5, 6944d93f, dc4c3212, plus les VDD 1b51e484 et 57b65fb0, recréés en x 134,75 comme le plan.
  - D-003-04 : 6/6.
  - Les 64 segments à 0,30 de GEN : 60 élargis sur place (géométrie inchangée), 4 remplacés.
- **Quartz** : OSC1 6 et OSC2 4 segments ; 0 retiré, 0 ajouté, 0 géométrie changée, largeur seulement (note du chef de projet, point 2) ; 0 via ; **0 TP sur OSC1/OSC2**.
- **7 TP** : tous conformes au plan (net, position, rotation), pastille ronde 2,2, perçage 1,0, F.Cu :
  - TP1 B (175,004 ; 85 ; 90°) ;
  - TP2 A (181,007 ; 90,2 ; 270°) ;
  - TP3 BUS_12V_F, valeur 12V (170,967 ; 97 ; 90°) ;
  - TP4 VDD (159 ; 88,3) ;
  - TP5 GND `_GND` (169 ; 76) ;
  - TP6 GND `_GND` (103 ; 130 ; 90°) ;
  - TP7 PCB_ADC, valeur DAC (144 ; 106).
- **Textes** :
  - A05 : 3 × 1,0/0,15 ;
  - sérigraphie de carte : h min 1,0, trait min 0,15 ;
  - A06 : 0 `silk_overlap` ;
  - A10 : « 003_Contrôleur_Phares_Aileron_Urgence V1 » et « BACNAT - 16.12.2026 », 1 × F.Cu + 1 × F.SilkS chacun, écart 0,0, h 1,4 ; 0 texte « 03.12.2026 » restant.
- **U3** `PIC18F45K22-I/PT` au schéma et au PCB. **4 vias 1,0/0,5 gardés** (21659f85, 2c6baaf3, af02c704, 82071a30). Les 11 vias 1,0/0,5 sont identiques à GEN.
- **Règles et bibliothèque** :
  - `.kicad_dru` = `003_FINAL.kicad_dru` (même SHA `2386A195…`), 0 CR. U04 `hole_clearance min 0.35mm`, U12 `intersectsFrontCourtyard('U3')`, U13 `memberOfFootprint('U3')`, U02 `track_width min 0.381mm`, U10/U11 en dernier.
  - Classes : Default 0,508 (via 0,7/0,3), GND 0,508, Alim_5V 0,508 ; Alim_1A 1,0 et Charge_LED 1,0 inchangées ; 14 motifs.
  - Tables : 4 bibliothèques en `${KIPRJMOD}` dans chacune, dont TestPoint_EPTM.
  - `lib_TestPoint` : 3 fichiers aux SHA du 001 (92D9FFF7…, 88217419…, 8C181051…).
- **CONTOUR** (`py scripts\arrondis_coins.py --pcb PROJET\… --json V2\arrondis.json`, puis `003_arrondis_controle.py`, puis pcbcheck) :
  - 8 éléments Edge.Cuts (4 `gr_line` + 4 `gr_arc`), **un seul contour fermé** (pcbcheck `ferme=True`, {line 4, arc 4}) ;
  - boîte 100–204,3 × 70–152 = **104,30 × 82,00 mm** (= GEN) ;
  - **trait 0,15 mm** sur les 8 éléments.

| Coin | Trou | dx | dy | Rayon = min | Centre de l'arc | Écart arc–trou |
|---|---|---|---|---|---|---|
| HG | M3x1 (105 ; 76) | 5,000 | 6,000 | 5,000 | (105 ; 75) | **1,000** (rapporté) |
| HD | M3x2 (199,3 ; 76) | 5,000 | 6,000 | 5,000 | (199,3 ; 75) | **1,000** (rapporté) |
| BG | M3x3 (105 ; 147) | 5,000 | 5,000 | 5,000 | (105 ; 147) | 0,000 |
| BD | M3x4 (199,3 ; 147) | 5,000 | 5,000 | 5,000 | (199,3 ; 147) | 0,000 |

  - Distances minimales au bord dans les coins : **cuivre (remplissage) 0,5005 mm ≥ 0,5** ; pastille 1,6475 ; piste 5,146 ; trou NPTH 3,40 ; sérigraphie ≥ 0,64.
  - Seuls objets à < 0,5 mm : 2 traits F.CrtYd de J4 à 0,475 mm. Ils sont déjà dans GEN, hors arc (perte 0), sans violation DRC.

### Critère 9 — rien de supprimé, rien d'interdit
- GEN du projet : 312 fichiers (récursif, `-Force`), **312 présents** dans PROJET. 306 sont identiques (SHA). 6 sont modifiés, tous prévus : `.kicad_dru`, `.kicad_pcb`, `.kicad_pro`, `.kicad_sch` racine, `fp-lib-table`, `sym-lib-table`.
- GEN du dossier de la carte : 354 fichiers, **0 absent**.
- Sauvegarde générale (toutes cartes) : 0 fichier modifié après 17:01.
- Fichiers modifiés après 16.12 16:31 : **0** dans `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis`, `doc\compte_google_commandes`.
- Brochage RJ12 identique : J9/J11 1/6 BUS_12V, 2/5 GND, 3 A, 4 B ; J1 RESET, VDD, GND, DB0, DB1, NC.
- Quartz non re-routé. Aucun chemin d'arrêt d'urgence ajouté : le diff du schéma ne contient que les TP, les labels et U3. Propositions B01–B05 non appliquées.

### Critère 10 — points laissés à la main
Sources : `MCP_CAPACITES_2026-12-16.md` (l. 28, 43, 55, 56, 65, 75), `A_FAIRE_A_LA_MAIN.md` § 3, et les descriptions lues de `add_schematic_text`, `list_schematic_texts`, `delete_schematic_net_label`, `lint_schematic_cosmetic`, `suggest_schematic_declutter`, `set_sheet_property`, `add_via`, `modify_trace`, `audit_via_nets` et `kicad_run_action_plugin`.

| Point | Verdict |
|---|---|
| Note « F1 : 150 mA » → 250 mA (texte 713392ea, relu inchangé ; « QUAND TU CONTINUE LIS LE IDEE.MD » 71b8f36f présent) | **Impossible**. `add_schematic_text` ajoute seulement ; `delete_schematic_net_label` supprime un label de net ; `lint_schematic_cosmetic` (pin names, orientation des labels), `suggest_schematic_declutter` (labels) et `set_sheet_property` (propriété de feuille) ne touchent pas un `text`. L'édition en texte du `.kicad_sch` est interdite ; aucune exception ne la couvre. |
| 14 vias `(free yes)` sans goutte (V1-04) | **Impossible**. `add_via` n'a que (net, position, viaType) ; `modify_trace` n'a que (layer, net, width) ; aucun outil « teardrop » (MCP_CAPACITES l. 65). L'exception (b), mesurée en V2, ne leur donne aucune goutte. `kicad_run_action_plugin` déclenche un menu de Pcbnew, ce qui est interdit. |
| Enregistrement Eeschema après le renommage (128 instances) | Impossible (sonde MCP_CAPACITES) ; dépend aussi de l'agent A10. |
| 9 `lib_symbol_mismatch`, `lib_footprint_mismatch` C7 | Facultatifs ; outils essayés sur copie en FINITION, sans gain ou avec dégradation (preuves dans `correction.md`). Justifié. |
| Traits 0,10 des entretoises / traits de bibliothèque | Aucun outil sur les `fp_line` (MCP_CAPACITES l. 56) ; bibliothèque partagée. Justifié (D-003-03 décidée). |
| Cartouche « / URGENCE » (M9) | Aucun outil de `title_block` ; facultatif. Justifié. |
| Option « carte raccourcie de 1 mm en haut » (arcs concentriques en haut) | Ce n'est pas un défaut : la règle du chef de projet (rayon = min, écart rapporté) est respectée, et c'est une décision de Nathanaël. |

## HYPOTHÈSES
- H1 : les 13 gouttes piste-piste qui n'ont qu'un sommet sur le bord de la piste large ont leurs autres sommets de base à l'intérieur de cette piste (forme des gouttes piste-piste de KiCad). FAIT à l'appui : 14/14 au point de jonction avec une piste plus large du même net, et régénération identique par KiCad. La géométrie interne de KiCad n'a pas été lue : NON VÉRIFIÉ.
- H2 : les boîtes de EE2 et des textes requis sont estimées (police non rendue). Les marges de 1,97 à 2,07 mm sont donc approchées à ± 0,5 mm près ; le DRC (U08, `silk_overlap`) ne signale rien.

## Écart de méthode (le mien, sans effet sur la carte)
Mon premier essai sans refill et avec `--save-board` utilisait des copies sans `lib_Alim_EPTM`, `lib_MAX485EESA` et `lib_V23079F1101B301` : 15 violations, dont 3 `lib_footprint_issues` pour U5, U2 et D2. Je l'ai refait sur des copies complètes (`*_complet`, 29 fichiers) : 12 violations, 0/0/0. Seules les copies complètes servent de preuve. Les copies incomplètes sont conservées dans `V2\sans_refill\` et `V2\refill_save\`.

## ÉCARTS
Aucun écart BLOQUANT ni MAJEUR. Deux points de rapport MINEURS, déjà à la main et impossibles par le MCP ou les exceptions ; ils ne pèsent pas sur les critères :

| ID | Gravité | Constat | Correction demandée | Faisable MCP/exception |
|---|---|---|---|---|
| V2-01 | MINEUR | Note du schéma « F1 : 150 mA » toujours fausse (texte 713392ea). | À la main dans Eeschema, après le renommage A10 (`A_FAIRE_A_LA_MAIN.md` § 3). | non |
| V2-02 | MINEUR | 14 vias A02 `(free yes)`, sans bloc `teardrops` : 0 goutte. Sans effet électrique (DRC 0 erreur, 0 non connecté). | À la main dans Pcbnew, si voulu (positions dans `A_FAIRE_A_LA_MAIN.md` § 3), puis exception (b) et contrôles. | non |

## RECOMMANDATIONS
1. Renommage A10 (agent séparé) à partir du PCB `690E6838…6936` et du `.kicad_pro` `31788F1F…6392`. Ensuite, relancer les commandes de ce rapport. Attendus : netcompare 0 ; DRC 12 avertissements / 0 erreur ; JLC 0 cuivre/perçage ; pcbcheck_derog code 0 ; `pro_board_setup.py --essai` « Rien a changer » ; 139 trous.
2. Dans `correction.md`, on peut remplacer « 13 des 15 lignes citent un segment à 0,381 ou une piste VDD » par la mesure V2 : « 14/14 gouttes à une jonction avec une piste plus large du même net (10 × 0,381 → 0,508 ; 4 × 0,508 → 1,27, dont les 4 VDD déjà dans GEN) ». C'est du texte seulement ; ce n'est pas un écart.
3. Fabrication (A08, A09) après A10 : contour 104,3 × 82,0, coins R 5 (bas concentriques, haut à 1,0 mm), 4 arcs à vérifier dans le Gerber Edge.Cuts, 139 trous.

## Commandes exécutées (PowerShell 5.1, Python système)
- `Get-ChildItem -Recurse -Force -Filter *.lck` → 0 (21:05 et 21:12) ; `Get-FileHash` des 11 fichiers → 11/11 = `finition_2\fin\sha256_fin.txt`.
- `scripts\drc_copie.py … --sortie V2\drc_projet --nom projet` et `… --sortie V2\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc` → code 0.
- `scripts\netcompare.py`, `scripts\diff_pcb.py` (GEN → PROJET ; PROJET → copie régénérée), `scripts\diff_sch.py` (racine ; Relais).
- `scripts\pcbcheck.py --card 003` ; `scripts\pcbcheck_derog.py` → code 0.
- `scripts\003_verif1_mesures.py --pcb PROJET --avant GEN --pro … --sch … --json V2\mesures.json` → code 0.
- `scripts\004_fin_gouttes.py` (GEN → PROJET ; PROJET → copie) ; `scripts\003_verif2_gouttes_piste.py --pcb PROJET\… --json V2\gouttes_piste.json`.
- `scripts\arrondis_coins.py --pcb PROJET\… --json V2\arrondis.json` ; `scripts\003_arrondis_controle.py --json V2\arrondis.json`.
- `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm` (options lues dans `--help` 10.0.8) sur `V2\sans_refill_complet\`, puis avec `--refill-zones --save-board` sur `V2\refill_save_complet\` (copies seulement).
- `scripts\004_drc_compare.py` : projet ↔ sans refill, projet ↔ refill+save, FIN2 ↔ V2, projet ↔ JLC, S3 avant_ee ↔ apres_ee → 0 seulement A / 0 seulement B.
- `scripts\004_verif3_blocs.py --a PROJET\… --b V2\refill_save_complet\…`.
- `scripts\004_fin_pro_diff.py GEN\….kicad_pro PROJET\….kicad_pro` ; `scripts\003_verif2_lit_pro.py` ; `scripts\pro_board_setup.py --essai` (copie).
- Contrôle GEN → PROJET (312 fichiers) et GEN de la carte (354), présence et SHA ; fichiers modifiés après 16:31 dans les 5 dossiers hors périmètre → 0.
