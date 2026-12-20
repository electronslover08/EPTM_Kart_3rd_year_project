# Audit de la carte 003 — Contrôleur Phares / Aileron (futur « _Urgence »)

## 0. En-tête

| Élément | Valeur |
|---|---|
| Carte | 003_Contrôleur_Phares_Aileron (nouveau nom prévu : `003_Contrôleur_Phares_Aileron_Urgence`, étape 4, **non fait**) |
| Date | 2026-12-16 |
| Phase | AUDIT, lecture seule (MCP KiCad absent : aucune correction appliquée) |
| Modèle de l'agent | Claude **Opus 5.5** (`claude-opus-5-5`), effort high ; reprise d'un premier agent d'audit interrompu (limite d'usage) dont les fichiers de `audit_travail\` ont été réutilisés après sondage |
| Fichier PCB source | `CE\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb` (1 493 601 o, 10.12.2026 10:35) ; copie de travail **identique** (SHA-256 `819A771B…D4E82D0EC` sur les deux) |

### Fichiers lus

| Fichier | Taille (o) | Date |
|---|---|---|
| `PACK\PROMPT_PRINCIPAL_v2_2026-12-15.md` (en entier) | 30 254 | 16.12.2026 10:33 |
| `COORD\REGLES_UNIFIEES.md` (dont §6 arbitrages A1–A12) | 19 738 | 16.12.2026 10:50 |
| `COORD\ARCHITECTURE.md`, `COORD\CHOIX_MODELES.md` | 4 119 / 5 447 | 16.12.2026 |
| Projet : `003_Contrôleur_Phares_Aileron.kicad_sch` / `Relais.kicad_sch` | 227 392 / 201 709 | 09.12.2026 17:34 |
| `003_contrôleur_phares_aileron.kicad_pcb` | 1 493 601 | 10.12.2026 10:35 |
| `003_Contrôleur_Phares_Aileron.kicad_pro` / `.kicad_dru` / `.kicad_prl` | 19 965 / 2 465 / 2 654 | 09.12 16:18 / 04.12 14:24 / 10.12 08:28 |
| `idées\idees.md` | 3 010 | 03.12.2026 11:24 |
| Rapports `003_Rapport_schema_PCB_2026-12-03.pdf` / `-09.pdf` / `-10.pdf` (texte extrait par le 1er agent, relu pour le 10.12) | 612 521 / 5 289 326 / 2 523 365 | 03.12 / 09.12 / 10.12.2026 |
| `doc\datasheets\18f45k22.pdf` (DS40001412G) | 5 839 368 | 25.08.2025 |
| `doc\datasheets\2340365.pdf` (fiche Omron G6S) | 1 906 832 | 27.11.2026 |
| `doc\datasheets\tsr2_datasheet.pdf` (TRACO TSR-2) | 826 142 | 02.12.2026 |
| `liste_composants_v2.xlsx` (dump openpyxl lecture seule du 1er agent) | 37 092 | 27.11.2026 |
| `bon_commande.xlsx` (dump du 1er agent à 11:06 ; **le fichier a été modifié par Nathanaël à 13:45 : non relu**) | 1 983 603 | 16.12.2026 13:45 |
| `COORD\003\base_2026-12-16\*` (erc, drc, drc_JLC, drc_UNIFIE, netlist, netcompare, pcbcheck, stats) | — | 16.12.2026 10:21–10:49 |
| `COORD\003\audit_travail\*` (travail du 1er agent : segments_030, vias, plan_3, plan_4, verif_plan_*, drc_trou_035, drc_trou_mutation, test_renommage, zones_libres, ds_*.txt, images schéma et G6S) | — | 16.12.2026 10:52–11:28 |

### Commandes exécutées par cet agent (toutes en lecture seule, sorties dans `COORD\003\audit_travail\`)

| # | Commande | Résultat |
|---|---|---|
| 1 | `python netcompare.py --pcb copie\003_contrôleur_phares_aileron.kicad_pcb --net base\netlist.net --json audit_travail\netcompare_reprise.json` | 66 composants / 66 empreintes / 245 pastilles / 86 nets, **0 différence**, code 0 |
| 2 | `python pcbcheck.py --pcb … --rules scripts\regles_unifiees.json --card 003 --json audit_travail\pcbcheck_reprise.json` | **103 violations**, identiques à la base (64 + 4 + 24 + 3 + 2 + 1 + 5) |
| 3 | `Get-FileHash` original et copie | identiques |
| 4 | `003_renommage_occurrences.py <copie> <test_renommage>` (nouveau script, py_compile + pyflakes OK) | inventaire § 4.3 |
| 5 | `003_zone_libre.py` (script du 1er agent, py_compile + pyflakes OK) sur : bande du nom (149–204 × 70,6–73,3), 4 têtes de vis M3 (carrés 5,5 mm), 4 points de test | § 2.6, § 8 |
| 6 | `003_symboles_diff.py` (script du 1er agent, py_compile + pyflakes OK) : JP2, PWR_FLAG, D, LED contre `KiCad\10.0\share\kicad\symbols` | § 2.4 |
| 7 | `003_zones_types.py` (nouveau, py_compile + pyflakes OK) | 236 zones = **234 gouttes (teardrops)** + 2 plans GND (F.Cu, B.Cu) |
| 8 | `003_tables_audit.py` (nouveau, py_compile + pyflakes OK) | insertion des tableaux §2.2, §2.3, §2.5 dans ce fichier |
| 9 | Extraction texte (fichiers `ds_*.txt` du 1er agent) : DS40001412G p. 20, 134, 428 ; Omron G6S p. 2–3 ; TRACO TSR-2 | § 5 |
| 10 | WebFetch ch.farnell.com : `search?st=2076221` (délai 60 s dépassé), `/2848984` (**HTTP 403**), `fr-CH/search?st=3515970` (délai 60 s dépassé) | 3 essais refusés → arrêt, codes « NON VÉRIFIÉ » |

Aucun appel à kicad-cli n'a été refait par cet agent : les DRC/ERC de la base (10:21–10:49) et du 1er agent (10:53–11:20, mêmes fichiers source, même empreinte SHA) ont été relus et recoupés (§ 9).

---

## 1. Verdict

**0 BLOQUANT · 6 MAJEUR · 8 MINEUR · 8 INFO** (corrections du § 7 + fiches du § 5 ; § 6.1 compté MAJEUR).
**La carte ne peut pas être commandée en l'état** : rien n'empêche JLC de la fabriquer (0 violation des minimums JLC hors 3 textes de 0,8 mm), mais 4 demandes explicites du 11.12 ne sont pas faites (64 segments à 0,30 mm, points de test, renommage, Gerbers JLC/BOM) et aucun code Farnell n'a pu être vérifié (accès refusé).

---

## 2. FAITS vérifiés et mesures clés

### 2.1 État de départ

| Mesure | Valeur | Source |
|---|---|---|
| Contour | rectangle fermé 104,3 × 82,0 mm, (100;70)–(204,3;152), 4 `gr_line` 0,1 mm | pcbcheck ; `.kicad_pcb` |
| Couches / épaisseur | F.Cu + B.Cu, 1,6 mm | pcbcheck, stats.json |
| Empreintes | 66, toutes en F (46 CMS, 19 THT, 1 logo), 245 pastilles, densité 0,772 /cm² | pcbcheck |
| Pistes | 436 segments : 64 × 0,30 · 205 × 0,508 · 167 × 1,27 mm ; 0 arc | pcbcheck, segments_030.json |
| Vias | 68 : 57 × 0,7/0,3 · 11 × 1,0/0,5 ; anneau min 0,20 ; 0 via dans une pastille | pcbcheck, vias.json |
| Trous | 132 = 68 vias + 54 PTH + 10 NPTH (6 × 3,25 RJ12, 4 × 3,2 M3) ; PTH min 0,76, anneau PTH min 0,25 (U5.1) | stats.json, pcbcheck |
| Zones | 2 plans GND (F.Cu et B.Cu) + 234 gouttes `teardrop padvia` | `003_zones_types.py` |
| netcompare schéma ↔ PCB | **0 différence** (66/66/86 nets) | commande 1 |
| ERC KiCad 10.0.8 | 0 erreur, **11 avertissements** | base\erc.json, audit_travail\erc_complet.rpt |
| DRC règles du projet | 0 erreur, 4 avertissements (C7 lib_footprint_mismatch, 3 silk_overlap « ENTRÉE »), 0 pastille non connectée, parité : liste vide | base\drc.json |
| DRC minimums JLC (`audit_JLC.kicad_dru`) | 0 erreur, 19 avertissements : 3 text_height (0,8 mm), 3 silk_overlap, 12 silk_over_copper, 1 lib_footprint_mismatch | base\drc_JLC.json |
| DRC règles unifiées (`audit_UNIFIE.kicad_dru`) | **64 erreurs track_width** + 19 avertissements ci-dessus | base\drc_UNIFIE.json |
| Trou–cuivre à 0,35 mm (A8) | **0 violation** ; test de mutation à 0,60 mm : 43 violations (la règle est bien active) | audit_travail\drc_trou_035.json, drc_trou_mutation.json |
| pcbcheck | 103 violations : 64 pistes < 0,381 ; 4 vias de signal ≠ 0,7/0,3 ; 24 couples via–pastille < 1,0 mm (14 vias, min 0,691) ; 3 textes sérigraphie h 0,8 ; 2 textes cuivre h 1,4 < 1,5 ; 433/443 traits sérigraphie < 0,15 (1 ligne groupée) ; 5 points de test requis absents | commande 2 |
| Textes requis | `003_Contrôleur_Phares_Aileron V1` (150;71,9) F.Cu uuid `6fa76200…` + F.SilkS uuid `d4515c2e…` ; `BACNAT - 03.12.2026` (123;71,9) F.Cu uuid `13b75b6f…` + F.SilkS ; h 1,4 mm, trait 0,381 / 0,35 ; écart cuivre–sérigraphie 0,0 mm | pcbcheck, `.kicad_pcb` l. 22382–22724 |
| JP2 | `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm`, 1 = /TERM_B (R5.1), 2 = B ; R5.2 = A → **pont de soudure conforme R23** | netlist, pcbcheck |
| RJ12 | J9 et J11 : 1 = BUS_12V, 2 = GND, 3 = A, 4 = B, 5 = GND, 6 = BUS_12V ; J1 (ICSP) : 1 = RESET, 2 = VDD, 3 = GND, 4 = DB0 (PGD), 5 = DB1 (PGC), 6 = NC | pcbcheck, netlist |

### 2.2 Les 64 segments à 0,30 mm : largeur cible par segment

Méthode (1er agent, `003_segments_030.py`, recoupée par sondage) : pour chaque segment, isolation actuelle au plus proche voisin, puis largeur maximale `w_max = 0,30 + 2 × (isolation − isolation exigée)` en tenant compte des voisins eux-mêmes élargis ; isolation exigée 0,30 (Default), 0,25 piste au pied du TQFP, 0,24 vers une pastille de U3, 0,30 trou–cuivre. Cible = 0,508 si `w_max ≥ 0,508`, sinon 0,381. Sondage refait à la main : segment 21 (B) isolation 0,360 mm vers J9.3 → 0,381 donne 0,360 − 0,0405 = 0,3195 ≥ 0,30 ✓ ; segment 64 (VDD) isolation 0,275 vers U3.33 (règle 0,24) → `w_max` = 0,30 + 2 × 0,035 = 0,370 < 0,381 ✗ → résolu dans le plan en décalant les extrémités de 0,05 mm (x 134,70 → 134,75), marge obtenue 0,251 ≥ 0,24.

Bilan (plan_3 validé par `003_verif_plan.py` : **0 violation à 0,30 et à 0,35 mm trou–cuivre**) :

| Groupe | Segments | Longueur | Largeur cible |
|---|---|---|---|
| /TERM_B, A (10), B (9 sur 10), Net-(SW2A-C) (13), OSC2 (4), SPI1_MOSI (3), DAC_CS (5 sur 9), OSC1 (5 sur 6, dont n° 48 grâce au déplacement du via GND `95bd29c2`), SPI1_SCK (3 sur 5) | **54** | 305,8 mm | **0,508** |
| B n° 21 (J9), DAC_CS n° 22, 26, 27, 29, OSC1 n° 47 — **hors pied du TQFP** | 6 | 20,7 mm | 0,381 (place mesurée < 0,508) |
| SPI1_SCK n° 58, 60 ; VDD n° 63, 64 — **au pied du TQFP** | 4 | 6,8 mm | 0,381 |
| Total | 64 | 333,35 mm | 0 piste < 0,381 après plan |

Détail complet (uuid court ; uuid complet dans `audit_travail\segments_030.json` et `plan_3.json`) :

| n | uuid | net | couche | de (x;y) → à (x;y) mm | L mm | pied TQFP | isol. actuelle mm (obstacle) | w max mesurée mm | cible | plan |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `37c42fea` | /TERM_B | F.Cu | (166.000;86.300) → (166.000;88.200) | 1.90 |  | 0.650 (pastille : JP2.2 [B]) | 1.000 | 0.508 | 0.508 |
| 2 | `120ffd20` | A | B.Cu | (156.365;90.200) → (154.800;88.635) | 2.21 |  | 0.770 (via : via B 0.7/0.3 (154.80;87.36)) | 1.240 | 0.508 | 0.508 |
| 3 | `0e7bbca5` | A | B.Cu | (160.600;90.200) → (156.365;90.200) | 4.24 |  | 2.347 (via : via GND 0.7/0.3 (153.57;90.75)) | 4.393 | 0.508 | 0.508 |
| 4 | `cb7474dd` | A | B.Cu | (190.700;89.460) → (190.700;100.960) | 11.50 |  | 0.690 (pastille : J9.1 [BUS_12V]) | 0.880 | 0.508 | 0.508 |
| 5 | `ddd222d7` | A | B.Cu | (190.700;100.960) → (192.300;102.560) | 2.26 |  | 0.886 (pastille : J11.5 [GND]) | 1.472 | 0.508 | 0.508 |
| 6 | `de05ba1a` | A | B.Cu | (192.300;87.860) → (190.700;89.460) | 2.26 |  | 0.675 (pastille : J9.1 [BUS_12V]) | 0.850 | 0.508 | 0.508 |
| 7 | `bdc42db5` | A | F.Cu | (154.800;88.635) → (152.724;88.635) | 2.08 |  | 0.770 (via : via B 0.7/0.3 (154.80;87.36)) | 1.240 | 0.508 | 0.508 |
| 8 | `d56f4391` | A | F.Cu | (166.000;90.200) → (160.600;90.200) | 5.40 |  | 0.815 (piste : VDD 1.270 mm (159.00;99.64)-(159.00;8) | 1.330 | 0.508 | 0.508 |
| 9 | `cf84e176` | A | F.Cu | (187.260;90.200) → (166.000;90.200) | 21.26 |  | 1.250 (pastille : R5.1 [/TERM_B]) | 2.200 | 0.508 | 0.508 |
| 10 | `daf08e16` | A | F.Cu | (189.600;87.860) → (187.260;90.200) | 3.31 |  | 1.316 (piste : B 0.300 mm (194.84;86.59)-(190.60;86.) | 2.125 | 0.508 | 0.508 |
| 11 | `e12e650f` | A | F.Cu | (192.300;87.860) → (189.600;87.860) | 2.70 |  | 0.970 (piste : B 0.300 mm (194.84;86.59)-(190.60;86.) | 1.432 | 0.508 | 0.508 |
| 12 | `4e7f7699` | B | B.Cu | (157.165;85.000) → (154.800;87.365) | 3.35 |  | 0.770 (via : via A 0.7/0.3 (154.80;88.64)) | 1.240 | 0.508 | 0.508 |
| 13 | `c0dfeca9` | B | B.Cu | (160.600;85.000) → (157.165;85.000) | 3.44 |  | 1.561 (via : via GND 0.7/0.3 (156.00;83.30)) | 2.823 | 0.508 | 0.508 |
| 14 | `79693c0d` | B | B.Cu | (194.840;86.590) → (196.500;88.250) | 2.35 |  | 0.886 (pastille : J9.2 [GND]) | 1.472 | 0.508 | 0.508 |
| 15 | `0b04e097` | B | B.Cu | (196.500;88.250) → (196.500;99.630) | 11.38 |  | 0.750 (pastille : J11.6 [BUS_12V]) | 1.000 | 0.508 | 0.508 |
| 16 | `36a5b1ca` | B | B.Cu | (196.500;99.630) → (194.840;101.290) | 2.35 |  | 0.886 (pastille : J11.6 [BUS_12V]) | 1.272 | 0.508 | 0.508 |
| 17 | `7c3fbf1d` | B | F.Cu | (154.800;87.365) → (152.724;87.365) | 2.08 |  | 0.770 (via : via A 0.7/0.3 (154.80;88.64)) | 1.240 | 0.508 | 0.508 |
| 18 | `eb3f690f` | B | F.Cu | (166.000;85.000) → (160.600;85.000) | 5.40 |  | 0.650 (pastille : JP2.1 [/TERM_B]) | 1.000 | 0.508 | 0.508 |
| 19 | `60f18847` | B | F.Cu | (189.010;85.000) → (166.000;85.000) | 23.01 |  | 0.650 (pastille : JP2.1 [/TERM_B]) | 1.000 | 0.508 | 0.508 |
| 20 | `dc0eb286` | B | F.Cu | (190.600;86.590) → (189.010;85.000) | 2.25 |  | 0.970 (piste : A 0.300 mm (192.30;87.86)-(189.60;87.) | 1.432 | 0.508 | 0.508 |
| 21 | `80777541` | B | F.Cu | (194.840;86.590) → (190.600;86.590) | 4.24 |  | 0.360 (pastille : J9.3 [A]) | 0.420 | 0.381 | 0.381 |
| 22 | `1d1edbb8` | DAC_CS | F.Cu | (133.200;97.700) → (133.200;100.900) | 3.20 |  | 0.325 (pastille : C4.1 [VDD]) | 0.450 | 0.381 | 0.381 |
| 23 | `9c29eafe` | DAC_CS | F.Cu | (133.200;100.900) → (133.800;101.500) | 0.85 |  | 0.500 (piste : OSC2 0.300 mm (132.40;97.70)-(132.40;) | 0.592 | 0.508 | 0.508 |
| 24 | `06d54fd8` | DAC_CS | F.Cu | (133.800;101.500) → (136.600;101.500) | 2.80 |  | 0.905 (pastille : C4.1 [VDD]) | 1.510 | 0.508 | 0.508 |
| 25 | `fa945715` | DAC_CS | F.Cu | (136.600;101.500) → (137.700;100.400) | 1.56 |  | 0.470 (pastille : C4.2 [GND]) | 0.639 | 0.508 | 0.508 |
| 26 | `d958b674` | DAC_CS | F.Cu | (137.700;91.600) → (138.500;90.800) | 1.13 |  | 0.400 (piste : SPI1_SCK 0.300 mm (137.00;93.20)-(137) | 0.419 | 0.381 | 0.381 |
| 27 | `54351211` | DAC_CS | F.Cu | (137.700;100.400) → (137.700;91.600) | 8.80 |  | 0.395 (via : via GND 0.7/0.3 (138.59;94.05)) | 0.419 | 0.381 | 0.381 |
| 28 | `c5caeb96` | DAC_CS | F.Cu | (138.500;90.800) → (140.200;90.800) | 1.70 |  | 0.573 (piste : SPI1_SCK 0.300 mm (137.00;91.06)-(139) | 0.639 | 0.508 | 0.508 |
| 29 | `1127e678` | DAC_CS | F.Cu | (140.200;90.800) → (141.135;89.865) | 1.32 |  | 0.349 (via : via DIR 0.7/0.3 (141.50;90.70)) | 0.397 | 0.381 | 0.381 |
| 30 | `c37631b6` | DAC_CS | F.Cu | (141.135;89.865) → (141.135;87.350) | 2.52 |  | 0.411 (via : via DIR 0.7/0.3 (141.50;90.70)) | 0.523 | 0.508 | 0.508 |
| 31 | `8cb83ad3` | Net-(SW2A-C) | B.Cu | (131.500;78.600) → (129.400;78.600) | 2.10 |  | 8.450 (bord : bord de carte) | 16.200 | 0.508 | 0.508 |
| 32 | `8f5669fb` | Net-(SW2A-C) | B.Cu | (132.200;79.300) → (131.500;78.600) | 0.99 |  | 8.450 (bord : bord de carte) | 16.200 | 0.508 | 0.508 |
| 33 | `6478f2cc` | Net-(SW2A-C) | F.Cu | (128.400;77.600) → (127.400;77.600) | 1.00 |  | 1.250 (pastille : R17.2 [GND]) | 2.200 | 0.508 | 0.508 |
| 34 | `08c73dcc` | Net-(SW2A-C) | F.Cu | (128.400;79.600) → (127.400;79.600) | 1.00 |  | 1.250 (pastille : R18.2 [REARM]) | 2.200 | 0.508 | 0.508 |
| 35 | `9cf5c3e7` | Net-(SW2A-C) | F.Cu | (129.400;78.600) → (128.400;79.600) | 1.41 |  | 0.796 (piste : VDD 0.508 mm (130.60;79.70)-(130.60;7) | 1.292 | 0.508 | 0.508 |
| 36 | `c33b279e` | Net-(SW2A-C) | F.Cu | (129.400;78.600) → (128.400;77.600) | 1.41 |  | 0.796 (piste : VDD 0.508 mm (130.60;79.70)-(130.60;7) | 1.292 | 0.508 | 0.508 |
| 37 | `6877fab1` | Net-(SW2A-C) | F.Cu | (191.350;141.000) → (194.750;137.600) | 4.81 |  | 2.096 (piste : VDD 0.508 mm (188.85;125.95)-(188.85;) | 3.892 | 0.508 | 0.508 |
| 38 | `b9aa5f22` | Net-(SW2A-C) | F.Cu | (191.350;143.400) → (191.350;141.000) | 2.40 |  | 1.397 (pastille : SW2.1 [VDD]) | 2.495 | 0.508 | 0.508 |
| 39 | `d6b70edf` | Net-(SW2A-C) | F.Cu | (194.750;137.600) → (197.900;137.600) | 3.15 |  | 4.232 (pastille : K7.8 [sans net]) | 8.164 | 0.508 | 0.508 |
| 40 | `090285d3` | Net-(SW2A-C) | F.Cu | (196.600;79.300) → (132.200;79.300) | 64.40 |  | 0.715 (piste : VDD 1.270 mm (153.90;80.80)-(146.90;8) | 1.130 | 0.508 | 0.508 |
| 41 | `691d974c` | Net-(SW2A-C) | F.Cu | (197.900;137.600) → (198.900;136.600) | 1.41 |  | 2.460 (pastille : D2.1 [BUS_12V_F]) | 4.420 | 0.508 | 0.508 |
| 42 | `b077c3e9` | Net-(SW2A-C) | F.Cu | (198.900;81.600) → (196.600;79.300) | 3.25 |  | 0.578 (trou : trou NPTH J9 (201.19;82.14) d=3.25) | 0.856 | 0.508 | 0.508 |
| 43 | `4524b945` | Net-(SW2A-C) | F.Cu | (198.900;136.600) → (198.900;81.600) | 55.00 |  | 0.600 (pastille : F2.1 [BUS_12V]) | 0.700 | 0.508 | 0.508 |
| 44 | `f5bd3bb0` | OSC1 | F.Cu | (124.600;109.640) → (124.060;109.640) | 0.54 |  | 1.340 (pastille : C1.2 [GND]) | 2.380 | 0.508 | 0.508 |
| 45 | `6fc589bc` | OSC1 | F.Cu | (125.600;103.600) → (125.600;108.640) | 5.04 |  | 0.665 (pastille : C1.2 [GND]) | 1.030 | 0.508 | 0.508 |
| 46 | `3e3c724e` | OSC1 | F.Cu | (125.600;108.640) → (124.600;109.640) | 1.41 |  | 0.876 (pastille : C1.2 [GND]) | 1.453 | 0.508 | 0.508 |
| 47 | `c1a7a6c5` | OSC1 | F.Cu | (129.600;103.000) → (127.600;103.000) | 2.00 |  | 0.400 (via : via CMD_REL_ON_OFF 0.7/0.3 (129.10;102.) | 0.500 | 0.381 | 0.381 |
| 48 | `5b72c4a1` | OSC1 | F.Cu | (131.600;97.700) → (131.600;101.000) | 3.30 |  | 0.300 (via : via GND 0.7/0.3 (130.80;98.90)) | 0.400 | 0.381 | 0.508 |
| 49 | `0c46c87c` | OSC1 | F.Cu | (131.600;101.000) → (129.600;103.000) | 2.83 |  | 0.490 (via : via CMD_REL_ON_OFF 0.7/0.3 (129.10;102.) | 0.592 | 0.508 | 0.508 |
| 50 | `aa0d722e` | OSC2 | F.Cu | (132.400;97.700) → (132.400;103.000) | 5.30 |  | 0.375 (pastille : U3.32 [DAC_CS]) | 0.570 | 0.508 | 0.508 |
| 51 | `cb423ffe` | OSC2 | F.Cu | (134.400;103.600) → (134.400;108.640) | 5.04 |  | 0.665 (pastille : C2.2 [GND]) | 1.030 | 0.508 | 0.508 |
| 52 | `97305d0d` | OSC2 | F.Cu | (134.400;108.640) → (135.400;109.640) | 1.41 |  | 0.876 (pastille : C2.2 [GND]) | 1.453 | 0.508 | 0.508 |
| 53 | `d10b2e9e` | OSC2 | F.Cu | (135.400;109.640) → (135.940;109.640) | 0.54 |  | 1.175 (piste : VDD 1.270 mm (137.30;111.60)-(131.00;) | 2.050 | 0.508 | 0.508 |
| 54 | `41e54f92` | SPI1_MOSI | F.Cu | (135.700;88.800) → (137.995;88.800) | 2.29 | oui | 0.375 (pastille : U3.42 [unconnected-(U3-SDI1/AN16/R) | 0.570 | 0.508 | 0.508 |
| 55 | `98c46bba` | SPI1_MOSI | F.Cu | (137.995;88.800) → (138.595;88.200) | 0.85 |  | 0.598 (piste : SPI1_SCK 0.300 mm (137.00;91.06)-(139) | 0.688 | 0.508 | 0.508 |
| 56 | `c15574b4` | SPI1_MOSI | F.Cu | (138.595;88.200) → (138.595;87.350) | 0.85 |  | 0.506 (via : via TX1 0.7/0.3 (137.60;87.20)) | 0.688 | 0.508 | 0.508 |
| 57 | `2cc26c2d` | SPI1_SCK | F.Cu | (135.700;93.600) → (136.600;93.600) | 0.90 | oui | 0.375 (pastille : U3.38 [unconnected-(U3-SCK2/AN20/R) | 0.570 | 0.508 | 0.508 |
| 58 | `6944d93f` | SPI1_SCK | F.Cu | (136.600;93.600) → (137.000;93.200) | 0.57 | oui | 0.327 (pastille : U3.38 [unconnected-(U3-SCK2/AN20/R) | 0.475 | 0.381 | 0.381 |
| 59 | `9530eb15` | SPI1_SCK | F.Cu | (137.000;91.065) → (139.865;88.200) | 4.05 |  | 0.400 (pastille : U3.40 [unconnected-(U3-AN22/RD2-Pa) | 0.620 | 0.508 | 0.508 |
| 60 | `dc4c3212` | SPI1_SCK | F.Cu | (137.000;93.200) → (137.000;91.065) | 2.13 | oui | 0.400 (piste : DAC_CS 0.300 mm (137.70;100.40)-(137.) | 0.419 | 0.381 | 0.381 |
| 61 | `456175f9` | SPI1_SCK | F.Cu | (139.865;88.200) → (139.865;87.350) | 0.85 |  | 0.820 (pastille : U1.2 [DAC_CS]) | 1.340 | 0.508 | 0.508 |
| 62 | `72226390` | VDD | F.Cu | (129.650;95.750) → (133.800;95.750) | 4.15 | oui | 0.586 (piste : CMD_REL_URGENCE 0.508 mm (129.20;96.7) | 0.972 | 0.508 | 0.508 |
| 63 | `c6ce949a` | VDD | F.Cu | (133.800;95.750) → (134.700;96.650) | 1.27 | oui | 0.292 (pastille : U3.34 [unconnected-(U3-NC-Pad34)]) | 0.404 | 0.381 | 0.381 + extrémités (133.80;95.75)→(134.75;96.70) |
| 64 | `d618a545` | VDD | F.Cu | (134.700;96.650) → (134.700;99.500) | 2.85 | oui | 0.275 (pastille : U3.33 [unconnected-(U3-NC-Pad33)]) | 0.370 | 0.381 | 0.381 + extrémités (134.75;96.70)→(134.75;99.50) |

### 2.3 Vias à moins de 1,0 mm d'une pastille d'un autre net (R06) : coût par via

14 vias, 24 couples, minimum 0,691 mm centre→bord (pcbcheck, refait : identique). Plan_3 du 1er agent : 14 déplacements de 0,10 à 2,21 mm, **0 écart R06 restant**, 0 violation d'isolation (marges minimales : via–piste 0,280 mm pour 0,25 au pied du TQFP ; via–via 0,377 pour 0,30 ; trou–trou 0,777 pour 0,50).

| uuid | net | via | position actuelle mm | écarts R06 (pastille, centre→bord mm) | nouvelle position mm | déplacement mm | mode | coût |
|---|---|---|---|---|---|---|---|---|
| `284e9262-e3b1-4019-bd30-629a7bb34db6` | CMD_REL_URGENCE | 0.7/0.3 | (128.500;96.000) | U3.26 0.950 | (128.500;95.900) | 0.100 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `e3e851f5-5572-4ff3-857d-32cfd599d690` | CMD_REL_URGENCE | 0.7/0.3 | (134.200;94.300) | U3.36 0.750; U3.37 0.862; U3.35 0.976 | (133.900;94.300) | 0.300 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `9291a53f-4a7e-49fe-bec1-c9c6bc564504` | DB0 | 0.7/0.3 | (122.800;93.600) | U3.19 0.750; U3.18 0.915; U3.20 0.915 | (122.500;93.600) | 0.300 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `77b310a9-d9eb-4377-b9d6-ed357b579367` | DB0 | 0.7/0.3 | (125.500;92.000) | U3.16 0.691; U3.18 0.691 | (126.000;92.000) | 0.500 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `5aea7293-9be1-4c46-b76b-dbcb89741573` | DB1 | 0.7/0.3 | (123.100;91.200) | U3.15 0.691; U3.17 0.691 | (122.500;90.750) | 0.750 | troncon | 1 via + tronçon de piste redessiné (2 segment(s) attaché(s)) |
| `00f98d94-2759-4bc2-97c7-53effef48684` | DIR | 0.7/0.3 | (134.200;90.700) | U3.41 0.750; U3.40 0.783 | (133.900;90.700) | 0.300 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `95bd29c2-cb06-4488-8ba9-77ce9f524cef` | GND | 0.7/0.3 | (130.800;98.900) | U3.30 0.691; U3.28 0.691 | (130.600;99.400) | 0.539 | troncon | 1 via + tronçon de piste redessiné (1 segment(s) attaché(s)) |
| `f6f6f49e-a996-4f9d-b410-783843ca809e` | GND | 0.7/0.3 | (133.001;117.714) | R13.1 0.905 | (132.951;117.864) | 0.158 | glisser | 1 via + 1 extrémité(s) de piste glissée(s) |
| `74b9c60d-d7d9-41dc-b16d-64f72ef4dde0` | GND | 0.7/0.3 | (145.501;117.714) | R10.1 0.905 | (145.451;117.864) | 0.158 | glisser | 1 via + 1 extrémité(s) de piste glissée(s) |
| `53f135fc-d113-445d-86d2-b01f746e73fb` | GND | 0.7/0.3 | (177.001;117.714) | R14.1 0.905 | (176.951;117.864) | 0.158 | glisser | 1 via + 1 extrémité(s) de piste glissée(s) |
| `ce3b9574-7529-4834-a5b8-4addcc070f66` | GND | 0.7/0.3 | (188.501;117.714) | D9.1 0.816; R15.1 0.905 | (188.552;117.964) | 0.255 | glisser | 1 via + 1 extrémité(s) de piste glissée(s) |
| `066fcefd-848c-43d8-b90c-420695549387` | RX1 | 0.7/0.3 | (141.100;85.600) | C5.2 0.771; U1.2 0.900 | (138.900;85.450) | 2.205 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `b5a1f53f-8531-414b-8c73-2383e8a4827f` | TX1 | 0.7/0.3 | (137.600;87.200) | U1.4 0.695 | (137.200;87.200) | 0.400 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |
| `da2a21fe-57eb-4ea5-a3c7-360aa386adb3` | TX1 | 0.7/0.3 | (143.400;87.200) | U1.1 0.695 | (143.800;87.200) | 0.400 | glisser | 1 via + 2 extrémité(s) de piste glissée(s) |

Coût total : 14 vias déplacés (somme des déplacements ≈ 6,4 mm), 2 tronçons redessinés (DB1 `5aea7293`, GND `95bd29c2`), aucune piste supplémentaire. Le via RX1 `066fcefd` (2,2 mm) est le seul déplacement notable : il libère aussi la place du segment DAC_CS n° 30.

### 2.4 ERC : les 11 avertissements

| # | Type | Objet | Explication (FAIT) | Conséquence |
|---|---|---|---|---|
| 1 | multiple_net_names | label global `VDD` (133,35;30,48) et symbole `+5V` #PWR012 (149,86;60,96) | deux noms sur le même net ; KiCad garde `VDD` (netlist : VDD, 27 broches) | aucune ; nom unique proposé (B02) |
| 2 | lib_symbol_mismatch | JP2 `SolderJumper_2_Open` | copie du schéma ≠ bibliothèque KiCad 10 : broches longues de 2,54 au lieu de 3,81 mm (position ±3,81 au lieu de ±5,08), 6 primitives au lieu de 4, `exclude_from_sim` yes/no ; **numéros et types de broches identiques** (`003_symboles_diff.py`) | aucune électrique ; **ne pas** « mettre à jour depuis la bibliothèque » : les extrémités de broches bougeraient de 1,27 mm et détacheraient les fils |
| 3–4 | lib_symbol_mismatch | #FLG01, #FLG02 `PWR_FLAG` | seule différence : propriété Datasheet `~` / vide | aucune |
| 5–9 | lib_symbol_mismatch | D3, D5, D6, D7, D8 `Device:D` | Datasheet `~` ; propriétés `Sim.Device`/`Sim.Pins` absentes de la copie ; broches 1 = K, 2 = A identiques | aucune (simulation seulement) |
| 10 | lib_symbol_mismatch | D9 `Device:LED` | Datasheet ; attributs `duplicate_pin_numbers_are_jumpers`, `in_pos_files` absents de la copie ; broches identiques | aucune |
| 11 | missing_unit | K7 (185,42;95,25), feuille Relais : unité **C** (contacts 8-9-10) non placée | le 2e pôle de K7 n'est pas utilisé ; sur le PCB, K7.8, K7.9, K7.10 n'ont **aucun net** (« sans net ») | aucune électrique (pastilles isolées, le plan GND s'en écarte) ; placer K7C avec 3 croix NC supprime l'avertissement (B01) |

Contrôles ignorés par la configuration ERC du projet (FAIT, erc.rpt) : label global unique, 4 points joints, modèle SPICE, filtre d'empreinte.

### 2.5 Points de test proposés

Jeu minimal R22 (GND, VDD, 12 V bus, A, B) + 1 GND côté borniers + PCB_ADC. Placement calculé et vérifié par le 1er agent (`003_points_test.py`, `003_verif_plan.py` : plan_3 = 0 violation ; plan_4 = 1 seule violation, entre les étiquettes des options TX1/RX1, qui sont donc **écartées**). Distances mesurées par cet agent (`003_zone_libre.py`) : TP GND (103;130) à **7,01 mm** du cuivre V_IN (charge LED, jusqu'à 48 V) ; TP 12V, VDD, GND (169;76) à ≥ 29 mm des nets de la boucle d'urgence.

| # | net | étiquette | centre (x;y) mm | rot. | rectangle d'étiquette (x0;y0;x1;y1) mm | raccord | origine |
|---|---|---|---|---|---|---|---|
| TP1 | B | B | (175.004;85.000) | 90 | (174.10;80.30;175.90;81.90) | sur une piste existante du net (à couper au centre du TP) ou zone GND | plan_3 |
| TP2 | A | A | (181.007;90.200) | 270 | (180.11;93.30;181.91;94.90) | sur une piste existante du net (à couper au centre du TP) ou zone GND | plan_3 |
| TP3 | BUS_12V_F | 12V | (170.967;97.000) | 90 | (170.07;91.09;171.87;95.11) | sur une piste existante du net (à couper au centre du TP) ou zone GND | plan_3 |
| TP4 | VDD | VDD | (159.000;88.300) | 0 | (160.89;87.40;164.91;89.20) | sur une piste existante du net (à couper au centre du TP) ou zone GND | plan_3 |
| TP5 | GND | GND | (169.000;76.000) | 0 | (170.89;75.10;174.91;76.90) | sur une piste existante du net (à couper au centre du TP) ou zone GND | plan_3 |
| TP6 | GND | GND | (103.000;130.000) | 90 | (102.10;124.09;103.90;128.11) | sur une piste existante du net (à couper au centre du TP) ou zone GND | plan_3 |
| TP7 | PCB_ADC | DAC | (144.000;106.000) | 0 | (145.89;105.10;149.91;106.90) | nouvelle piste B.Cu 0.508 mm (137.900;106.046)→(144.000;106.000) | plan_4 (option retenue) |

Justification de chaque point au-delà du jeu minimal :
- **2e GND (103;130)** : masse de pince de sonde à côté des borniers phares/aileron (J2–J7, x ≈ 100–112 et y ≈ 116–150), à 7 mm du cuivre V_IN ; évite de tirer le fil de masse à travers la carte (≈ 70 mm jusqu'au GND (169;76)).
- **PCB_ADC (144;106)** : sortie du DAC MCP4921 (U1.8) avant K2 : contrôle au banc de la consigne d'aileron 0–5 V (pas 1,22 mV) sans démonter J3 ni exciter K2 ; c'est la seule grandeur analogique de la carte. Raccord B.Cu 0,508 mm de 6,1 mm.
- Non retenus : TX1/RX1 (étiquettes en conflit, -0,90 mm ; le bus A/B suffit à l'analyseur RS-485), OSC1/OSC2 (interdit), commandes de relais (état visible par D9 et au clic des relais ; ajout possible en B).

Empreinte : `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` (existe dans `001_Controlleur_PWM\…\lib_TestPoint\TestPoint_EPTM.pretty\`, à copier dans le projet 003 en `${KIPRJMOD}` ; anneau 0,6 mm ≥ 0,25 JLC). Les TP doivent d'abord être ajoutés **au schéma** (symbole TestPoint, valeur = étiquette), sinon netcompare ne sera plus à 0.

### 2.6 Autres mesures de cet agent

| Mesure | Résultat | Source |
|---|---|---|
| Bande du nom (149–204 × 70,6–73,3) | aucune pastille, piste ni via ; seuls les 2 textes du nom ; trou M3x2 à 1,10 mm ; bord 0,30 mm de la boîte (le texte lui-même, h 1,4 centré y 71,9, est à 1,2 mm du bord) | commande 5 |
| Têtes de vis M3 (carrés 5,5 × 5,5 mm autour de M3x1 (105;76), M3x2 (199,3;76), M3x3 (105;147), M3x4 (199,3;147), faces F et B) | 0 piste, 0 via, 0 pastille ; R30 ✓ (tête Ø 5,5 mm ; rondelle Ø 7 couverte par l'isolation de 1,9 mm du rapport du 10.12 : NON VÉRIFIÉ par cet agent) | commande 5 |
| Isolation des nets de la boucle d'urgence | IN_IN–IN_OUT 0,550 mm ; CMD_OUT–K7.5 (sans net) 0,313 mm ; vers les autres nets ≥ 1,741 mm | zones_libres.txt (1er agent) |

---

## 3. Écarts aux règles unifiées R01 à R30

| Règle | Mesure (003) | Écart | Gravité |
|---|---|---|---|
| R01 signal ≥ 0,508 | 64 segments à 0,30 (333,35 mm, 10 nets) | ✗ | MAJEUR (demande du 11.12) → A03 |
| R02 0,381 seulement au pied du TQFP | 7 des 64 au pied (exemption A2) ; après plan : 6 segments à 0,381 **hors pied** (20,7 mm) faute de place | ✗ résiduel, conforme à la consigne §5 (« ≥ 0,381, 0,508 là où la place le permet ») | MINEUR → B04 |
| R03 puissance ≥ 1,27 | 167 segments à 1,27 ; BUS_12V/_F, BUS_5V, LOC_5V, Charge_LED, boucle d'urgence, borniers : tous 1,27 | ✓ | — |
| R04 Default 0,508 + règle dru `track_width min 0.381` | Default 0,30 ; `min_track_width` 0,2 ; aucune règle de largeur dans le `.kicad_dru` | ✗ | MINEUR → A01 |
| R05 vias 0,7/0,3 ; alim 1,0/0,5 | 57 × 0,7/0,3 ; 11 × 1,0/0,5 dont 7 sur nets d'alim/charge (BUS_12V_F 2, GND_IN 2, PCB_V_IN 2, V_IN 1) et 4 sur IN_OUT, CMD_MES, CMD_IN ×2 | ⚠ exception A9 confirmée (§ 4.2) | INFO |
| R06 via ≥ 1,0 mm d'une pastille d'un autre net | 14 vias, 24 couples, min 0,691 | ✗ | MINEUR → A02 |
| R07 isolation 0,30 | DRC unifié : 0 violation | ✓ | — |
| R08 pied TQFP 0,24 / 0,25 | 0 violation | ✓ | — |
| R09 Charge_LED ≥ 0,60 | 0 violation | ✓ (voir § 5.2 si la boucle d'urgence est à 48 V) | — |
| R10 Alim_1A ≥ 0,40 | 0 violation | ✓ | — |
| R11 trou–cuivre ≥ 0,30 (A8 : 0,35) | 0 violation à 0,30 **et à 0,35** (mutation 0,60 : 43) | ✓ → R11 peut passer à 0,35 pour le 003 | — |
| R12 trou–trou ≥ 0,50 | 0 violation (min plan_3 0,777) | ✓ | — |
| R13 cuivre–bord ≥ 0,50 | 0 violation | ✓ | — |
| R14 anneau via ≥ 0,20 | 0,20 | ✓ | — |
| R15 anneau PTH ≥ 0,25 | 0,25 (U5.1) | ✓ (limite) | — |
| R16 perçage ≥ 0,5 | PTH min 0,76 ; NPTH 3,2/3,25 | ✓ | — |
| R17 texte sérigraphie h ≥ 1,0, trait ≥ 0,15 | 3 textes h 0,8 : « <- ICSP » (114,5;91,8), « BUS RS-485 » (155,5;95,5), « D9: K7 ACTIF » (186,2;109,8) | ✗ | MINEUR → A05 |
| R18 trait sérigraphie ≥ 0,15 | 433/443 traits < 0,15 (empreintes de bibliothèque à 0,12) | ✗ | MINEUR → C02 |
| R19 sérigraphie ≥ 0,15 des pastilles, aucun texte sur pastille | 12 silk_over_copper (F1 ×4, F2 ×4, D2, logo U4 ×2 sur R17.2/R18.2, référence U1 sur C5.2) + 3 silk_overlap « ENTRÉE » | ✗ | MINEUR → A06, C02 |
| R20 textes nom + BACNAT cuivre et sérigraphie | présents, superposés, F (pas de miroir requis) | ✓ ; nom à changer (étape 4) | MAJEUR → A10 |
| R21 texte cuivre 1,5 / 0,30 conseillé (A6) | 2 textes h 1,4 | INFO (existants gardés) | INFO |
| R22 points de test | 0 | ✗ | MAJEUR → A04 |
| R23 JP2 pont de soudure | SolderJumper ouvert ✓ | ✓ | — |
| R24 RJ12 | ✓ | ✓ | — |
| R25 tout en F | 66/66 en F | ✓ | — |
| R26 contour | 1 rectangle fermé, trait 0,10 (0,15 conseillé) | ✓ (trait 0,10 : INFO) | INFO |
| R27 2 couches 1,6 mm | ✓ | ✓ | — |
| R28 TP 48 V | sans objet (pas de 48 V « carte » ; le TP GND est à 7,01 mm de V_IN) | — | — |
| R29 masque (pont ≥ 0,10) | **NON VÉRIFIÉ** (pas de mesure de pont de vernis) | — | — |
| R30 zone de tête M3 | 0 cuivre dans 5,5 × 5,5 mm autour des 4 trous | ✓ | — |
| Règles du projet plus fines que JLC (REGLES §2) | `.kicad_pro` : hole_clearance 0,25, hole_to_hole 0,25, text 0,8/0,08, silk_clearance 0, silk_line_width 0,10 ; `.kicad_dru` « Trou-cuivre 0,25 » | ✗ au niveau de la règle ; la carte mesurée est conforme sauf R17 | MINEUR → A01 |

---

## 4. Points du §5 de la consigne

### 4.1 Tableau

| Point (§5) | État mesuré le 16.12 | Action |
|---|---|---|
| Toutes : uniformiser les règles | `.kicad_pro`/`.kicad_dru` = valeurs Eurocircuits (texte « Eurocircuits » dans le dru), Default 0,30 | A01 |
| Toutes : architecture | `Documents\Gerber_Eurocircuits\` (historique) seul ; pas de `Gerber_JLC\`, `Implantation\`, `BOM\`, `Images\` ; `_rapport_2026-12-10_images\` à la racine | A09 + table ARCHITECTURE (lignes 1–3, 8) |
| Toutes : Gerber JLC + implantation + BOM + rapport | rien (MCP absent ; Gerbers Eurocircuits du 10.12 10:37, postérieurs au PCB de 10:35, mais règles Eurocircuits et pistes à 0,30) | A08, A09 |
| Toutes : easter eggs (≤ 3) | aucun ; 3 proposés § 8 | A11 (en dernier) |
| Toutes : panneau JLC | hors périmètre de cet agent ; données d'admissibilité : 104,3 × 82 mm rectangle, 2 couches, 1,6 mm, cuivre ≥ 0,5 mm du bord (≥ 0,4 V-cut ✓), texte du nom à 1,2 mm du bord haut | chef de projet |
| Toutes : vias 0,7/0,3 partout | 57 ✓ ; 11 × 1,0/0,5 justifiés (§ 4.2) | aucune |
| 003 : 64 segments → ≥ 0,381 (0,508 si place) | 64 à 0,30 ; plan chiffré : 54 → 0,508, 10 → 0,381 | A02 puis A03 |
| 003 : nouveaux Gerbers | à faire après A01–A07 | A09 |
| 003 : renommer projet, cuivre, sérigraphie | non fait ; inventaire et procédure § 4.3 | A10 |
| 003 : F1 250 mA, F2 500 mA gardés | F1 = 250mA (Farnell 1354599), F2 = 500mA (3515970) dans le schéma ✓ ; pire cas 5 V = 223 mA = 89 % de F1 (rapport 10.12) | aucune ; INFO § 5.4 |
| 003 : points de test du jeu minimal | 0 TP | A04 (7 TP) |
| Ne pas faire (11.12) | respecté : aucune correction A ne touche la boucle d'urgence, JP1, ni n'ajoute de chemin matériel d'arrêt | — |

### 4.2 Vias 1,0/0,5 sur des signaux (arbitrage A9)

| Via | Net | Position | Bornier ? | Pistes attachées |
|---|---|---|---|---|
| `21659f85` | IN_OUT | (169,2;131,07) | **oui** (J7.1) | F 1,27 (2,3 mm) + B 1,27 (5,78 mm) |
| `82071a30` | CMD_MES | (142,0;128,53) | **oui** (J2.2) | F 1,27 (2,0) + B 1,27 (13,45) |
| `2c6baaf3` | CMD_IN | (171,5;134,95) | **non** : K6.5–K7.3 | F 1,27 (1,34) + B 1,27 (8,28) |
| `af02c704` | CMD_IN | (186,2;128,53) | **non** : K6.5–K7.3 | F 1,27 (3,2) + B 1,27 (9,08) |

FAIT : 2 des 4 vias sont sur des nets de bornier ; **CMD_IN n'est pas un net de bornier** (l'arbitrage A9 le dit à tort) mais c'est le tronçon interne de la boucle d'urgence entre K6 et K7, parcouru par **le même courant** que IN_OUT quand K6 est excité. Calcul (REGLES §4) : via 1,0/0,5 ≈ 2,1 A contre 0,7/0,3 ≈ 1,5 A, pour un contact G6S de 2 A (fiche Omron p. 2) ; le via 1,0/0,5 est le seul des deux qui ne limite pas la boucle. **Conclusion : gardés**, justification à corriger dans A9 : « nets de la boucle d'urgence et de l'aileron routés à 1,27 mm ». INFO.

### 4.3 Renommage en `003_Contrôleur_Phares_Aileron_Urgence` (étape 4, PAS fait)

Inventaire (commande 4, sur la copie identique à l'original) :

| Endroit | Occurrences | Détail |
|---|---|---|
| Nom de dossier carte | 1 | `CE\003_Contrôleur_Phares_Aileron\` |
| Nom de dossier projet | 1 | `…\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` |
| Noms de fichiers | 7 | `.kicad_pro`, `.kicad_sch` racine, `003_contrôleur_phares_aileron.kicad_pcb` (**minuscules**), `.kicad_prl`, `.kicad_dru` (doit porter le nom du projet pour être chargé), `.dsn` (export du 03.12, obsolète), `_drc_violations.json` (10.12, obsolète) |
| `.kicad_pro` (contenu) | 5 | l. 495 `meta.filename`, l. 665 `specctra_dsn`, l. 784 `sheets.filename`, l. 785 `name`, l. 795 liste `sheets` |
| `.kicad_prl` | 1 | l. 66 `meta.filename` |
| `.kicad_dru` | 1 | commentaire l. 3 |
| `003_Contrôleur_Phares_Aileron.kicad_sch` | **52** | `(instances (project "003_Contrôleur_Phares_Aileron" …))` des symboles |
| `Relais.kicad_sch` | **68** | idem (le fichier lui-même n'est pas renommé) |
| `.kicad_pcb` | 34 | 32 × `(sheetfile "003_Contrôleur_Phares_Aileron.kicad_sch")` (empreintes de la feuille racine) + 2 `gr_text "003_Contrôleur_Phares_Aileron V1"` (150;71,9), F.Cu `6fa76200-b141-4b39-92bf-afcbc42e406c` et F.SilkS `d4515c2e-e1f8-4cb5-9837-7a74f86b4acc` |
| Cartouche | 0 (le nom du projet n'y est pas) | `title "Contrôleur PHARES / AILERON"`, date 2026-12-02, rev V1.0 dans les 2 feuilles ; pas de cartouche dans le `.kicad_pcb` |
| Hors projet | — | anciens Gerbers `003_Controleur_Phares_Aileron_Gerber_Eurocircuits.zip`, rapports PDF, `idees.md`, ARCHITECTURE.md (historique, gardés) |

Risque de perte des références :
- FAIT (test du 1er agent, `audit_travail\test_renommage\`) : copie renommée **sans modifier le contenu** (donc 120 `instances` toujours sur l'ancien nom) → netlist kicad-cli 10.0.8 : 66 composants, **0 référence en « ? »**, netcompare **0 différence**, ERC 11 avertissements identiques, DRC identique (4 avertissements, 0 non connecté). KiCad 10 retombe donc sur l'instance existante quand aucune ne porte le nom du projet courant.
- HYPOTHÈSE (non vérifiable sans KiCad graphique) : à l'enregistrement, Eeschema réécrit les instances sous le nouveau nom. Les références se perdent si : (a) on lance « Annoter » avec réinitialisation, (b) on édite le texte des `.kicad_sch` (interdit), (c) les deux projets (ancien et nouveau) ouvrent le même fichier de feuille (instances concurrentes).
- Casse : `003_contrôleur_phares_aileron.kicad_pcb` ne retrouve son `.kicad_pro` que parce que Windows ignore la casse ; sur un clone Linux/macOS sensible à la casse, KiCad n'associerait pas la carte au projet. Le renommage règle ce défaut.

Procédure sûre (sous le jeton MCP, après A01–A09) :
1. Copier (pas déplacer) `CE\003_Contrôleur_Phares_Aileron\` → `CE\003_Contrôleur_Phares_Aileron_Urgence\` ; vérifier nombre de fichiers et taille.
2. Dans le nouveau dossier projet, renommer 5 fichiers : `.kicad_pro`, `.kicad_sch` racine, `.kicad_pcb` (casse unifiée `003_Contrôleur_Phares_Aileron_Urgence.kicad_pcb`), `.kicad_prl`, `.kicad_dru`. Ne pas toucher `Relais.kicad_sch`, `fp-lib-table`, `sym-lib-table`, bibliothèques `${KIPRJMOD}`. Le `.dsn` et le `_drc_violations.json` restent sous l'ancien nom (obsolètes).
3. **Avant tout enregistrement** : kicad-cli `sch export netlist` sur le nouveau projet → netcompare 0 différence et 0 référence « ? » ; ERC = 11 avertissements identiques ; DRC = identique à l'étape 3.
4. Ouvrir par le MCP, ne pas annoter, enregistrer le schéma ; recompter : 120 `(project "003_Contrôleur_Phares_Aileron_Urgence"`. Puis « mettre à jour le PCB depuis le schéma » (rafraîchit les 32 `sheetfile`) : 0 changement attendu hors `sheetfile`.
5. Textes (A10) puis netcompare + DRC.
6. Seulement alors : ancien dossier → `CE\_archives\2026-…\` ; ligne de la table ARCHITECTURE.

---

## 5. Décisions à reconsidérer (§6)

### 5.1 (§6.1) Arrêt d'urgence non sûr par défaut — classement **MAJEUR**

FAIT (schéma `Relais.kicad_sch`, image `audit_travail\schema\p2_urgence.png`, netlist ; brochage G6S « Internal Connections (Top View) », fiche Omron p. 5 : communs 4 et 9, repos 3 et 10, travail 5 et 8) :

| K6 (CMD_REL_MAN_RC, RE0, avec K2 et K4) | K7 (CMD_REL_URGENCE, RE2) | Liaisons | Situation |
|---|---|---|---|
| repos | repos ou excité | J6.1 (IN_IN) –K6 3-4– J7.1 (IN_OUT) ; J6.2 (OUT_IN) –K6 10-9– J7.2 (OUT_OUT) | manuel : boucle d'origine traversante |
| excité | repos | J7.1 –K6 4-5– CMD_IN –K7 3-4– CMD_OUT –K6 8-9– J7.2 ; **J6 isolé** | RC : boucle fermée par la carte |
| excité | excité | J7.1 et J7.2 séparés ; D9 allumée | arrêt : boucle ouverte |

Les grilles de Q6/Q7 sont tirées à 0 V par R14/R15 (100 kΩ) : PIC en reset, MCLR tenu, programmation ou carte non alimentée ⇒ Q6, Q7 bloqués ⇒ K6, K7 au repos ⇒ **boucle d'origine traversante (moteur autorisé si la boucle extérieure est fermée)**. Pour arrêter, le PIC doit exciter activement K6 **et** K7.

Calcul « 12 V du bus perdu » (JP1 en 2-3, 5 V tiré du bus) :
- Réserve d'énergie : C8 = 22 µF entre 12 V et 6,5 V (entrée min. du TSR 2-2450, fiche TRACO p. 1) : E = ½ · C · (12² − 6,5²) = ½ · 22 µF · 101,75 V² = **1,12 mJ**.
- Puissance absorbée en RC (189 mA à 5 V, rapport du 10.12, rendement 85 % supposé) : P = 5 × 0,189 / 0,85 = 1,11 W ⇒ maintien ≈ 1,12 mJ / 1,11 W ≈ **1,0 ms** (C6 10 µF côté 5 V : ≈ 0,06 mJ, négligeable).
- Relâchement : tension de relâchement ≥ 10 % de 5 V, temps de relâchement ≤ 4 ms (fiche Omron p. 2–3).
- ⇒ en ≈ **5 ms** après la perte du bus, la carte revient en « manuel » et **ne peut plus ouvrir la boucle** ; le watchdog firmware est mort avec le PIC. Le même résultat se produit sur une remise à zéro du PIC (BOR, watchdog, MCLR) pendant la durée du reset.
- Avec JP1 en 1-2 (5 V local par J10 + F1), le PIC survit à la perte du bus et peut, par timeout RS-485, exciter K6 + K7 (2 × 28,1 + 6,4 = **62,6 mA**).
- Point nouveau, chiffré par le schéma : **en mode RC, J6 est isolé**. Un coup-de-poing câblé dans la boucle qui **entre par J6** est court-circuité par la carte tant que K6 est excité ; il n'agit que s'il est en série **après J7** (ou hors de cette boucle).

HYPOTHÈSES : emplacement réel du coup-de-poing ; nature de la boucle (entrée « enable » du contrôleur ou bobine de contacteur) ; position habituelle de JP1.
Conclusion : la carte est « non sûre par défaut » au sens strict (3 états non pilotés sur 3 = boucle fermée), atténuée seulement si le coup-de-poing est en aval de J7 et si JP1 est en 1-2. **MAJEUR** (risque sécurité chiffré), **aucune modification de conception** proposée ici (décision du 11.12 : pas de chemin matériel supplémentaire). Questions Q1–Q3.

### 5.2 (§6.6) Contacts G6S-2F contre phares et boucle d'urgence — classement **INFO** (« décision à reconsidérer »)

FAIT (fiche Omron G6S, `2340365.pdf`, p. 2 « Contacts », p. 3 « Characteristics » et « Maximum Switching Capacity ») : charge nominale **2 A à 30 VDC** (0,5 A à 125 VAC), courant permanent 2 A, commutation max 2 A / 220 VDC, résistance de contact 75 mΩ max, endurance électrique 100 000 manœuvres à la charge nominale DC, niveau de défaillance P **10 µA à 10 mVDC**, bobine 5 V : 28,1 mA, 178 Ω, collage ≤ 75 %, relâchement ≥ 10 %.

Calcul :
- Au-delà de 30 V, la courbe DC résistive de la p. 3 descend de (30 V ; 2 A) à (220 V ; ≈ 0,27 A), pente log-log ≈ −1 soit une puissance coupée ≈ 60 W ; à **48 V : I max ≈ 60 / 48 ≈ 1,25 A** (lecture graphique, ± 20 %). À 12 V : 2 A.
- Phares (K4, K5, deux pôles commutés) : tension et courant **non documentés** (classe Charge_LED « jusqu'à 48 V », `.kicad_dru` l. 12). Si les LED sont sur le 48 V et tirent > 1,25 A, ou si elles ont un appel capacitif (driver LED), le contact est hors fiche.
- Boucle d'urgence (K6, K7) : courant inconnu. Une boucle de signal de quelques mA est dans la fiche (P = 10 µA / 10 mV). Une bobine de contacteur 48 V (charge inductive) n'est pas couverte par la courbe résistive : NON VÉRIFIÉ.
- Si la boucle est à 48 V : isolation IN_IN–IN_OUT **0,55 mm** < 0,60 mm (IPC-2221 B2 31–150 V, règle R09) quand K6 est excité (les deux nets sont alors à des potentiels différents).
Conclusion : **INFO**, à passer en MAJEUR si Nathanaël donne > 1,25 A sous 48 V (ou > 2 A sous ≤ 30 V) pour les phares, ou une charge inductive sur la boucle. Q4.

### 5.3 (§6.7) RB2/INT2 : ST ou TTL — classement **INFO**

FAIT (DS40001412G) :
- p. 20, Table 1-3 (PIC18(L)F4XK22), broche **10 en TQFP-44** = `RB2/INT2/CTED1/AN8` : **RB2 = TTL** (entrée numérique du port), **INT2 = ST** (« External interrupt 2 ») ; même chose p. 134 (Table 10-?, PORTB : RB2 TTL, INT2 ST).
- p. 428, § 27.8 : TTL VIL 0,8 V / VIH 2,0 V (D140/D147, 4,5–5,5 V) ; **ST VIL 0,2 VDD = 1,0 V, VIH 0,8 VDD = 4,0 V** (D141/D148) ; fuite max 200 nA à 85 °C (D155).
- Schéma : SW2.1 = VDD, SW2.2 → R17 10 kΩ à GND et R18 100 kΩ → REARM, C9 100 nF à GND.

Calcul (τ = R18 · C9 = 10 ms à l'appui ; τ' = (R17 + R18) · C9 = 11 ms au relâchement) :
1. Appui : t(4,0 V) = −τ · ln(1 − 0,8) = **16,1 ms** ; un rebond de 5 ms (durée NON VÉRIFIÉE pour le MPSA-22E08) ne monte qu'à 5 · (1 − e^(−0,5)) = **1,97 V** < 4,0 V.
2. Relâchement : t(1,0 V) = −τ' · ln(0,2) = **17,7 ms**.
3. Erreur de fuite : 200 nA × 100 kΩ = 20 mV, négligeable.
Conclusion : l'interruption INT2 passe par le trigger de Schmitt (hystérésis 3 V) ⇒ un seul front par appui, **anti-rebond suffisant** ; ~16 ms de retard invisibles pour un réarmement manuel. Réserve firmware : ne pas relire le bouton par `PORTBbits.RB2` (seuil TTL 2,0 V atteint en −10 · ln(0,6) = 5,1 ms, donc sensible à un rebond long) ; utiliser le drapeau INT2IF ; ANSELB bit 2 = 0 obligatoire. INFO.

### 5.4 Autre point chiffré (pour mémoire, décision gardée)

F1 = T 250 mA : pire cas 223 mA (5 relais + D1 + D9 + MAX485 en émission + PIC, rapport du 10.12) = **89 %** du calibre ; décision de Nathanaël (tests) : gardé. INFO.

---

## 6. BOM et Farnell

Aucune BOM propre au 003 n'existe (`Documents\BOM\` absent ; `liste_composants_v2.xlsx` n'a pas de module 003 détaillé). Codes relevés dans les champs `Farnell` du schéma, le rapport du 10.12 et `bon_commande.xlsx` (dump de 11:06). **Farnell : 3 essais refusés** (2 délais de 60 s dépassés, 1 HTTP 403) → tous les codes « NON VÉRIFIÉ (accès refusé : 403 / délai) » le 16.12.2026.

| Réf. | Qté | Valeur | Empreinte | Fabricant / réf. fabricant | Code Farnell | Preuve | Statut |
|---|---|---|---|---|---|---|---|
| K2, K4, K5, K6, K7 | 5 | G6S-2F 5VDC | 00_Relay:Relay_DPDT_Omron_G6S-2F | Omron G6S-2F DC5 | 2076221 | bon_commande l. 9 « Relais G6S-2F DC5 », 20 pcs, 4,23 | NON VÉRIFIÉ (délai) |
| U5 | 1 | TSR 2-2450 | Alim_EPTM:TRACO_TSR-2_THT | TRACO TSR 2-2450 | 2848984 | schéma + bon_commande l. 11 | NON VÉRIFIÉ (HTTP 403) |
| U1 | 1 | MCP4921-ESN | SOIC-8 | Microchip MCP4921-E/SN | 1332113 | bon_commande l. 10 | NON VÉRIFIÉ (accès refusé) |
| U2 | 1 | MAX485EESA | MAX485EESA:21-0041B_8_MXM | Maxim/ADI MAX485EESA+ | 2518832 | bon_commande l. 6 (10 pcs pour tous les modules) | NON VÉRIFIÉ (accès refusé) |
| F2 | 1 | 500mA T | Fuseholder_Clip-5x20mm | Littelfuse 0215.500MXP | 3515970 | schéma, idees.md | NON VÉRIFIÉ (délai) |
| F1 | 1 | 250mA T | Fuseholder_Clip-5x20mm | Littelfuse 0215.250MXP | 1354599 | schéma, idees.md | NON VÉRIFIÉ (accès refusé) |
| C8 | 1 | 22uF 50V | CP_Elec_6.3x7.7 | NON VÉRIFIÉ | 9695915 | schéma | NON VÉRIFIÉ (accès refusé) |
| D2 | 1 | SMBJ15A | Alim_EPTM:D_SMB | NON VÉRIFIÉ | 7277733 | schéma | NON VÉRIFIÉ (accès refusé) |
| U3 | 1 | **PIC18F45K22-IP** (faux : TQFP = -I/PT) | TQFP-44 | Microchip PIC18F45K22-I/PT | — | liste_v2 : « En stock — Possédé » | stock école (à confirmer) ; valeur à corriger (A07) |
| Q2, Q4–Q7 | 5 | FDN337N | SOT-23-3 | onsemi FDN337N | — | — | sans code : NON COMMANDABLE en l'état |
| D3, D5–D8 | 5 | 1N4148W | SOD-123 | — | — | — | sans code |
| SW2 | 1 | MPSA-22E08 | SW_Push_THT_MPSA-22E08 | NON VÉRIFIÉ | — | rapport 10.12 : « référence Farnell non vérifiée » | sans code |
| J1, J9, J11 | 3 | RJ12 | RJ12_Amphenol_54601-x06 | Amphenol 54601-906 (NON VÉRIFIÉ) | — | — | sans code |
| J2, J3 / J4–J7, J10 | 2 / 5 | bornier 3 / 2 pôles 5,08 | SCREW_1x03 / 1x02 | — | — | — | sans code |
| JP1 | 1 | barrette 1×3 2,54 + cavalier | PinHeader_1x03 | — | — | — | sans code |
| Y1 | 1 | 20 MHz | HC49-SD | — | — | — | sans code (CL non vérifié) |
| C1, C2 / C3–C5, C7, C9 / C6 | 2 / 5 / 1 | 22 pF / 100 nF / 10 µF | 0805 / 0805 / CP 6,3×7,7 | — | — | — | sans code |
| R1, R2, R5–R8, R10, R12–R18 | 15 | 0805 (100, 47k, 120, 470 ×2, 10k ×3, 100k ×6) | 0805 | — | — | — | sans code |
| D1, D9 | 2 | LED verte | 1206 | — | — | — | sans code |
| M3x1–M3x4 | 4 | entretoise M3×10 | — | — | — | — | sans code |
| JP2 | 1 | pont de soudure | SolderJumper | — | — | — | sans objet |
| TP1–TP7 (A04) | 7 | boucle de test Ø 1,0 | TP_Boucle_D2.2mm_Drill1.0mm | à choisir (même que le 001) | — | — | à ajouter |

---

## 7. Liste des corrections (ordre d'application conseillé)

Conventions : coordonnées en mm dans le repère du `.kicad_pcb` ; uuid complets dans `audit_travail\plan_3.json` / `segments_030.json` / `vias.json`. Après chaque série : zones re-remplies, gouttes régénérées, netcompare, DRC unifié.

**003-A01 · A · MINEUR · Projet (`.kicad_pro`, `.kicad_dru`)**
- Problème : règles Eurocircuits plus fines que JLC (trou–cuivre 0,25 < 0,28, trou–trou 0,25 < 0,45, texte 0,8/0,08 < 1,0/0,15, sérigraphie–pastille 0 < 0,15) et Default 0,30 qui laisse passer les 64 segments.
- Solution : appliquer les règles unifiées U01–U13 (`scripts\audit_UNIFIE.kicad_dru`) avec trou–cuivre **0,35** (0 violation mesurée, A8). Option plus simple : seulement Default 0,508 + règle `track_width min 0.381mm` (exemption pied TQFP).
- Opérations : `.kicad_pro` classe Default track_width 0,3 → 0,508 ; GND 0,5 → 0,508 ; Alim_5V 0,5 → 0,508 ; `min_track_width` 0,2 → 0,381 ; `min_hole_clearance` 0,25 → 0,35 ; `min_hole_to_hole` 0,25 → 0,50 ; `min_text_height` 0,8 → 1,0 ; `min_text_thickness` 0,08 → 0,15 ; `min_silk_clearance` 0 → 0,15 ; défaut `silk_line_width` 0,10 → 0,15. `.kicad_dru` (sauvegarde, LF) : « Trou-cuivre 0,25 » → 0,35 ; ajouter U01/U02 largeur ; renommer la règle « Eurocircuits : anneau des vias 0,175 » ; commentaire d'en-tête JLC.
- Vérification : DRC sans erreur de syntaxe ; il signale exactement 64 track_width avant A03, 0 après.
- Si on ne corrige pas : une piste < 0,381 ou un trou à 0,25 mm d'un cuivre passerait le DRC du projet.

**003-A02 · A · MINEUR · PCB, 14 vias (R06)**
- Problème : 14 vias à 0,691–0,976 mm (centre → bord) d'une pastille d'un autre net, 24 couples.
- Solution : déplacements du tableau § 2.3 (0,10 à 2,21 mm, total ≈ 6,4 mm), extrémités de pistes suivies (« glisser ») ; 2 tronçons redessinés (DB1 `5aea7293-…` (123,1;91,2)→(122,5;90,75) ; GND `95bd29c2-…` (130,8;98,9)→(130,6;99,4)). À faire **avant** A03 (le segment OSC1 n° 48 ne passe à 0,508 qu'après le déplacement de `95bd29c2`). Option plus simple : ne déplacer que les 11 vias à < 0,95 mm et accepter 3 vias à 0,95–0,976 mm en dérogation.
- Vérification : pcbcheck 0 couple R06 ; DRC unifié 0 erreur de clearance ; netcompare 0.
- Si on ne corrige pas : risque de pont de soudure via–pastille au brasage manuel (0,341 mm cuivre–cuivre au pire), pas de risque de fabrication JLC.

**003-A03 · A · MAJEUR · PCB, 64 segments (demande du 11.12)**
- Problème : 64 segments à 0,30 mm (333,35 mm, 10 nets).
- Solution : largeurs du tableau § 2.2 : 54 → 0,508 (305,8 mm), 10 → 0,381 (27,5 mm, dont 4 au pied du TQFP) ; extrémités de VDD `c6ce949a-…` (133,8;95,75)→(134,75;96,7) et `d618a545-…` (134,75;96,7)→(134,75;99,5) (décalage 0,05 mm en x). Option plus simple : tout à 0,381 sauf là où 0,508 passe sans aucun déplacement de via (perd ≈ 3 segments à 0,508).
- Vérification : pcbcheck 0 piste < 0,381 ; 0,381 seulement sur les 10 uuid listés ; DRC unifié 0 erreur ; `003_verif_plan.py` 0 violation (fait sur le plan : 0 à 0,30 et à 0,35).
- Si on ne corrige pas : demande du 11.12 non faite ; piste 0,30 ≈ 1,0 A (suffisant électriquement, fragile au dessoudage).

**003-A04 · A · MAJEUR · Schéma + PCB, 7 points de test**
- Problème : 0 TP pour 5 requis (R22).
- Solution : § 2.5 : B (175,004;85,0) rot 90 ; A (181,007;90,2) rot 270 ; 12V = BUS_12V_F (170,967;97,0) rot 90 (après F2, court-circuit protégé par 500 mA) ; VDD (159,0;88,3) ; GND (169,0;76,0) ; GND (103,0;130,0) rot 90 ; PCB_ADC (144,0;106,0) + piste B.Cu 0,508 (137,9;106,046)→(144,0;106,0). Option plus simple : les 5 du jeu minimal seulement.
- Opérations : copier `TestPoint_EPTM.pretty` du 001 dans le projet 003 + ligne `fp-lib-table` en `${KIPRJMOD}` ; ajouter 7 symboles TestPoint (valeur = étiquette) au schéma ; mettre à jour le PCB ; placer ; **couper les pistes A, B, 12V, VDD au centre du TP** (connexion par extrémité de piste, plus sûre qu'une pastille posée sur une piste) ; étiquette `${VALUE}` en F.Cu + F.SilkS.
- Vérification : netcompare 0 ; DRC 0 non connecté ; `003_verif_plan.py` sur le plan final 0 violation ; TP GND (103;130) ≥ 2,5 mm du cuivre Charge_LED (mesuré 7,01).
- Si on ne corrige pas : mesures au banc sur les pattes des composants (risque de court-circuit au pied du TQFP).

**003-A05 · A · MINEUR · PCB sérigraphie, 3 textes h 0,8 mm**
- Problème : « <- ICSP » (114,5;91,8) uuid `0b3e158b-ca89-478c-88cd-9798089e8dd8`, « BUS RS-485 » (155,5;95,5) `f07dd4a1…`, « D9: K7 ACTIF » (186,2;109,8) `ff95d547…` : h 0,8 < 1,0 mm JLC.
- Solution : h 0,8 → 1,0, trait → 0,15 (texte 25 % plus long ; vérifier la place). Option plus simple : option JLC sérigraphie haute précision (A10, NON VÉRIFIÉ sur le devis).
- Vérification : DRC JLC 0 text_height.
- Si on ne corrige pas : textes illisibles (« will be unidentifiable » [ORD]).

**003-A06 · A · MINEUR · PCB sérigraphie, 3 textes « ENTRÉE »**
- Problème : textes « ENTRÉE » (112,815;138,15) `c9c4d7ea…`, (138,095;138,15) `a958acf1…`, (168,455;138,15) `36d4a47c…` chevauchent le contour de K4, K2, K6 (silk_overlap).
- Solution : descendre chaque texte de ≈ 0,8 mm (y 138,15 → 138,95) ou réduire à « IN » ; contrôler qu'il ne recouvre pas les borniers.
- Vérification : DRC 0 silk_overlap.
- Si on ne corrige pas : textes partiellement fusionnés au contour (cosmétique).

**003-A07 · A · MINEUR · Schéma, valeur de U3**
- Problème : valeur « PIC18F45K22-IP » (boîtier DIP-40) alors que l'empreinte est TQFP-44 (référence -I/PT) — erreur factuelle déjà notée pour le 001 dans `liste_composants_v2.xlsx`.
- Solution : Value → `PIC18F45K22-I/PT` (feuille racine, U3), mise à jour PCB.
- Vérification : netcompare 0 (valeur identique schéma/PCB).
- Si on ne corrige pas : commande du mauvais boîtier possible.

**003-A08 · A · MAJEUR · BOM**
- Problème : aucune BOM 003 ; 8 codes Farnell non vérifiés (accès refusé), ≈ 50 composants sans code.
- Solution : créer `Documents\BOM\003_Liste_Composants.xlsx` (§ 6), vérifier chaque code sur ch.farnell.com (désignation, stock CH), choisir des codes pour FDN337N, 1N4148W, MPSA-22E08, RJ12, borniers, passifs, TP ; U3 = stock école si confirmé.
- Vérification : une ligne de preuve par code.
- Si on ne corrige pas : carte non commandable (règle Achat de la consigne).

**003-A09 · A · MAJEUR · Fabrication**
- Problème : Gerbers existants = Eurocircuits du 10.12 (pistes 0,30, sans TP) ; pas de Gerber_JLC ni d'implantation.
- Solution : après A01–A07 (et A10 si le renommage est fait avant), `Documents\Gerber_JLC\2026-…\` + `Implantation\` selon REGLES §5.
- Vérification : trous du perçage = 132 + 7 TP (+ vias déplacés, même nombre) = **139** ; contour 104,3 × 82.
- Si on ne corrige pas : la commande partirait avec l'ancien routage.

**003-A10 · A · MAJEUR · Projet + PCB, renommage (étape 4)**
- Problème : nom actuel `003_Contrôleur_Phares_Aileron` ; nouveau nom demandé.
- Solution : procédure § 4.3 ; textes `6fa76200-…` (F.Cu) et `d4515c2e-…` (F.SilkS) : « 003_Contrôleur_Phares_Aileron V1 » → « 003_Contrôleur_Phares_Aileron_Urgence V1 », même position (150;71,9), h 1,4, trait 0,381 (longueur estimée +8 caractères ≈ +10 mm → fin vers x ≈ 196–199 ; bande libre mesurée jusqu'à 204, tête M3x2 à y ≥ 73,0) ; cartouche des 2 feuilles « Contrôleur PHARES / AILERON » → « Contrôleur PHARES / AILERON / URGENCE » (proposé). Option plus simple : garder le cartouche.
- Vérification : 120 instances au nouveau nom ; netcompare 0 ; ERC/DRC identiques ; texte cuivre et sérigraphie superposés (écart 0) ; DRC 0 nouvelle violation (bord, M3).
- Si on ne corrige pas : demande du 11.12 non faite ; défaut de casse du `.kicad_pcb` conservé.

**003-A11 · A · INFO · PCB sérigraphie, easter eggs (en dernier)**
- Solution : § 8 (3 au plus), netcompare et DRC avant/après identiques.

**003-B01 · B · INFO · Schéma Relais, K7 unité C**
- Problème : avertissement ERC missing_unit.
- Solution : placer K7C hors des blocs (comme K2C) avec 3 croix NC sur 8, 9, 10 ; les pastilles reçoivent des nets `unconnected-(K7-Pad8/9/10)`. Non appliqué (non demandé).

**003-B02 · B · INFO · Schéma, VDD/+5V**
- Problème : multiple_net_names. Solution : remplacer #PWR012 `+5V` par un label `VDD` (ou l'inverse partout). Non appliqué.

**003-B03 · B · INFO · Schéma, notes**
- Problème : note « F1 : 150 mA ; F2 : 500 mA » (feuille racine, `text` l. 4489) fausse (F1 = 250 mA) ; note « QUAND TU CONTINUE LIS LE IDEE.MD » (l. 4500). Nathanaël a refusé la même correction sur le 002 : question Q5.

**003-B04 · B · MINEUR · PCB, 6 segments à 0,381 hors pied du TQFP**
- Problème : après A03, B n° 21 (194,84;86,59)–(190,60;86,59) et DAC_CS n° 22, 26, 27, 29, OSC1 n° 47 restent à 0,381 (20,7 mm) faute de place (w max 0,397–0,500).
- Solution : re-router DAC_CS en B.Cu (le plus long, 8,8 mm, entre SPI1_SCK et C4) ; non appliqué. Option : dérogation nommée (consigne §5 respectée).

**003-B05 · B · INFO · `idées\idees.md`**
- Problème : texte du 03.12 périmé (K4 sur U3.27 alors que K4 est sur CMD_REL_MAN_RC/U3.25 et K7 sur U3.27 ; bloc d'urgence absent). Solution : mise à jour du texte.

**003-C01 · C · MINEUR · PCB, gouttes (teardrops)**
- Problème : 234 zones `teardrop padvia` ; après A02/A03/A04 les gouttes des vias déplacés et des pistes élargies sont périmées. Solution : régénérer les gouttes (KiCad, Édition > Gouttes) si le MCP ne sait pas le faire → `A_FAIRE_A_LA_MAIN.md`. Vérification : DRC 0 erreur après remplissage.

**003-C02 · C · MINEUR · Empreintes de bibliothèque, sérigraphie**
- Problème : 433/443 traits à 0,12 mm < 0,15 ; 12 silk_over_copper (F1, F2, D2, logo U4 sur R17.2/R18.2, référence U1 sur C5.2).
- Solution : option JLC haute précision (A10) ou laisser JLC retirer la sérigraphie sur cuivre nu [CHAR] ; déplacer la référence U1 (140,5;85,6) de 1 mm vers le haut (faisable par MCP). Si on ne corrige pas : traits fins éventuellement épaissis ou absents, sans effet électrique.

**003-C03 · C · INFO · Banc**
- Vérifier au multimètre sur pièces réelles : SW2 broche 2 = contact travail ; G6S repos 3-4 / 9-10 (brochage lu dans la fiche, non mesuré).

---

## 8. Easter eggs proposés (3 au plus, à appliquer en dernier)

Zones mesurées par le 1er agent (`zones_libres.txt`, `zones_libres_2.txt`) et recontrôlées ici pour les points de test : aucune pastille, aucun via, aucun texte requis dans les boîtes ci-dessous ; toutes les pièces sont en F (rien « sous un composant » en face B) ; aucun 48 V proche (cuivre 12 V / Charge_LED le plus proche à 5,84 mm pour EE1/EE2).

| # | Contenu | Calque | Boîte (x0;y0)–(x1;y1) | Taille | Mesures de la zone |
|---|---|---|---|---|---|
| EE1 | « KART EPTM 2026 » | B.SilkS (miroir) | centre (182,5;75,75) ; boîte estimée (173,5;74,95)–(191,5;76,55) | h 1,6 mm, trait 0,20 mm | zone B (155;74)–(194;77,5) : 0 via, 0 piste B.Cu, 12 V à 5,84 mm, bord 4,0 mm ; pastille B du TP GND (169;76) à ≥ 3,4 mm ; tête M3x2 (x ≥ 196,3) à 4,8 mm |
| EE2 | « GO KART GO » | F.SilkS | centre (185,75;75,75) ; boîte estimée (179,7;75,0)–(191,8;76,5) | h 1,5 mm, trait 0,20 mm | zone F (176,5;74)–(195;77,5) : 0 via, 0 piste F.Cu, NPTH M3x2 à 2,7 mm de la zone ; étiquette du TP GND (x ≤ 174,9) à 4,8 mm |
| EE3 | drapeau à damier 6 × 4 cases de 1 mm (12 rectangles pleins) | B.SilkS | (171;102)–(177;106) | cases 1,0 mm, contour 0,15 mm | zone B (162;101)–(186;107) : 0 via, 1 piste B.Cu sous vernis, 12 V (BUS_12V_F, F.Cu) à proximité — pas de 48 V ; pastille B du TP 12V (170,967;97) à 3,9 mm |

HYPOTHÈSE : chasse du texte ≈ 0,8 × h (police KiCad) → longueurs à confirmer après saisie (DRC sérigraphie). Le damier (EE3) peut demander un import graphique : sinon `A_FAIRE_A_LA_MAIN.md`.

---

## 9. Matrice de couverture

| Méthode | Critère | Résultat | Confiance | Ce qui n'a PAS été vérifié |
|---|---|---|---|---|
| netcompare.py (relancé) | 0 différence schéma ↔ PCB | 0 | haute | — |
| pcbcheck.py (relancé) | règles unifiées | 103 violations, identiques à la base | haute (géométrie validée IPC-D-356 à 0,002 mm) | pont de vernis (R29) |
| DRC kicad-cli 10.0.8 (base + 1er agent, même fichier SHA) | projet / JLC / unifié / trou 0,35 / mutation 0,60 | 0/0/64 erreurs ; 0 à 0,35 ; 43 à 0,60 | haute | DRC non relancé par cet agent (fichier inchangé : SHA identique) |
| ERC kicad-cli (base) | 0 erreur, avertissements expliqués | 11 expliqués (§ 2.4), différences de symboles mesurées | haute | — |
| Plan de corrections (`003_verif_plan.py`, 1er agent) | 0 violation d'isolation, 0 piste < 0,381, 0 écart R06 | plan_3 : 0 ; plan_4 : 1 (options TX/RX écartées) | moyenne-haute : script indépendant, **pas de DRC KiCad sur le plan appliqué** (impossible sans MCP) ; zones GND et gouttes non modélisées | remplissage des zones après modification ; gouttes |
| Sondage manuel | segments n° 21, 64 ; vias R06 recomptés par pcbcheck | cohérent | haute | les 62 autres segments (calcul automatique) |
| Inventaire renommage (`003_renommage_occurrences.py`) + test kicad-cli renommé | occurrences ; références conservées | 120 instances ; 0 « ? » ; 0 différence | haute pour kicad-cli | comportement d'Eeschema graphique à l'enregistrement |
| Fiches techniques locales | G6S (p. 2, 3, 5), PIC (p. 20, 134, 428), TSR-2 | chiffres cités | haute pour PIC/TSR ; G6S : copie Farnell de la fiche Omron | révision la plus récente sur omron.com ; courbe 48 V lue à ± 20 % |
| Farnell | désignation + stock CH | 0 / 8 vérifiés (3 refus) | — | les 8 codes |
| Schéma lu (image p2_urgence + netlist) | états de repos K6/K7 | table § 5.1 | haute | câblage réel du kart (J6/J7, coup-de-poing) |
| Zones libres / M3 / TP (`003_zone_libre.py`) | distances | § 2.6, § 8 | moyenne (boîtes de texte prudentes) | longueur réelle du nom renommé |

---

## 10. Questions pour Nathanaël

1. Où est câblé le coup-de-poing par rapport à la carte : dans la boucle qui **entre par J6** (alors court-circuité en mode RC) ou en série **après J7** ?
2. Qu'est-ce que la boucle d'urgence commande (entrée « enable » du contrôleur, bobine de contacteur ?), sous quelle tension et quel courant ?
3. Sur le kart, JP1 sera-t-il en 1-2 (5 V local, le PIC survit à la perte du bus) ou en 2-3 (5 V du bus) ?
4. Tension et courant des phares (LED) : ≤ 30 V et ≤ 2 A, ou 48 V (contact G6S limité à ≈ 1,25 A) ?
5. Notes du schéma 003 « F1 : 150 mA » (F1 vaut 250 mA) et « QUAND TU CONTINUE LIS LE IDEE.MD » : corriger ou garder comme sur le 002 ?
6. Points de test : 7 (jeu minimal + 2e GND + sortie DAC PCB_ADC) d'accord ? 6 segments à 0,381 hors pied du TQFP (20,7 mm) : dérogation ou re-routage ?
7. Après renommage : date du texte « BACNAT - 03.12.2026 » gardée ou remplacée par la date de la correction ? Cartouche « … / URGENCE » ?
8. U3 : le PIC18F45K22-I/PT est-il bien en stock école ?
