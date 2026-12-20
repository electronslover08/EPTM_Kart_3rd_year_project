# Carte 002 — Plan de routage V2 (exigences de Nathanaël du 16.12, 22:55) — 17.12.2026

Agent plan, **sans MCP**. Aucun fichier du projet n'a été modifié ; tout est dans `COORD\002\routage_v2\`.
Fichiers : `spec_v2.json` (géométrie), `PLAN_ROUTAGE_V2_appels.json` (175 appels MCP exacts, uuid réels), `PLAN_ROUTAGE_V2.json` (synthèse chiffrée), `derogations_v2.json` (copie de `derogations.json` avec D-002-08 = 14), `simulation\` (copie simulée + contrôles), `images_avant\`, `images_simulation\`.

## 0. Reprise et état de départ (FAITS)
- Essai interrompu (23:05) : `base\` et 2 JSON d'angles existaient. Contrôle : `base\002_Contrôleur_MOTEUR.kicad_pcb` = projet = `8C527973E1098567…1C2C` ; sch `FB56FFD1…` ; pro `AB1C369D…` ; dru `2386A195…` (identiques octet pour octet) ; `base\origine.kicad_pcb` = sauvegarde générale `32E2995B…`. Réutilisés. Ajout dans `base\` des 3 bibliothèques manquantes (`lib_Alim_EPTM`, `lib_MAX485EESA`, `lib_V23079F1101B301`, copiées du projet) : sans elles, la simulation affichait 3 `lib_footprint_issues` et 6 avertissements ERC parasites.
- 0 `*.lck` dans le dossier de la carte ; SHA du PCB du projet relu à la fin : inchangé (`8C527973…`).

## 1. Inventaire avant (FAITS, `angles_pistes.py`)
| | segments | hors 45° | longueur hors 45° | coudes aigus | coudes hors 45° | segments < 0,3 mm |
|---|---|---|---|---|---|---|
| Origine (sauvegarde générale) | 459 | 0 | 0 | 0 | 0 | 69 |
| Actuel (16.12) | 473 | **39** | **136,8 mm** | **3** | **24** | 66 |
| **Simulation V2** | 466 | **0** | **0** | **0** | **0** | 61 (59 d'origine + 2 justifiés) |

Hors 45° actuels par net : VDD 6, RX1 4, TX1 3, DIR 3, PCB_ADC 3, DB0 3, CMD_REL_DIR_MAN_RC 3, SPI1_SCK 2, GND 2, A, B, BUS_12V, BUS_5V, CMD_MES, CTRL_MES, CTRL_OUT, PCB_OUT, CMD_REL_MAN_RC, LOC_5V 1 chacun.
Origine des défauts (`002_rv2_inventaire.py`, `inventaire\chaines.json`) : 55 segments créés le 16.12 (49 chaînes) — 40 segments « prolongés » vers 22 vias glissés pour R06, 15 liaisons de TP. Zooms regardés : `images_avant\zone_U3_FB.png`, `zone_J9_TP.png`, `zone_TP6_7_8.png`, `zone_gauche.png`, `zone_K4.png`, `zone_A_JP2.png`, `zone_RE1*.png`, `zoom_borniers_bas.png`, `zoom_J10.png`.

## 2. Règles appliquées
Segments à 0/45/90/135° ; virages de 45° ; aucun angle aigu ; segment < 0,5 mm entre coudes seulement en sortie de pastille fine du TQFP (justifié) ; arrivée dans l'axe des pastilles ; même couche et même largeur que la piste remplacée (0,508 / 1,27) ; **aucun via ajouté** (14 vias déplacés, 1 via gardé à sa place : 3033516d) ; vias R06 ≥ 1,0 mm, posés sur l'axe de leurs pistes ; isolations du `.kicad_dru` (0,30 ; 0,40 Alim_1A ; 0,24/0,25 au pied de U3) ; trou–cuivre 0,35 ; trou–trou 0,5 ; bord 0,5 ; rapport longueur / plus court octilinéaire ≤ 1,3 ; routage d'origine propre non touché, sauf 11 segments d'origine remplacés sur la même ligne (raccords, voir § 3) ; **quartz OSC1/OSC2 : aucun objet touché** (aucun de ses segments ne viole les règles d'angle).
Outils écrits (tous `py_compile` 0, `pyflakes` 0, exécutés) : `scripts\002_rv2_geo.py` (isolations, R06, chemins octilinéaires), `002_rv2_calibre.py` (calibrage : 0 marge négative sur les 55 segments / 22 vias du 16.12, sauf 2 boîtes de texte prudentes), `002_rv2_cherche.py` (recherche de chemins, de vias, de positions de TP), `002_rv2_verifie.py`, `002_rv2_simule.py` (mutation de la COPIE), `002_rv2_pipeline.ps1`, `002_rv2_rendu.py` / `002_rv2_zoom.py` (images), `002_rv2_silk.py`, `002_rv2_plan_mcp.py`, `002_rv2_assemble.py`, `002_rv2_dump.py`.

## 3. Chaînes reprises : avant → après (35 chaînes, 63 segments, 14 vias)
Tous les chemins : 0 hors 45°, rapport longueur / octilinéaire = 1,00 (sauf P15 = 1,21), marge d'isolation ≥ 0 (`simulation\controles_s2\verif_spec.json`).

| Id | Net | Avant (uuid) | Après | Via |
|---|---|---|---|---|
| P01 | CMD_REL_MAN_RC F | 3405caa4 (288°) + d'origine 7ada1106, deb09d95 | U3.25 ↓ (127,6 ; 96,2) ↘ via 27a0c49d **gardé** (127,4 ; 96,0) ; diag 0,283 justifiée TQFP | — |
| P02/P03 | CMD_REL_DIR_MAN_RC | via fe12a6c6 + bf46e0aa (287°), 7309447d (311°), 453c370b, eb92ddee | F : U3.26 ↓ (128,4 ; 96,2) ↗ via ; B : via ↓ 0,55 ↙ 3,39 ↓ 0,55 → ab87fd3c | (128,6 ; 96,0) R06 1,004 ; écart symétrique 1,2 mm avec 27a0c49d |
| P04 | GND (U3.29) | a3c39024 + d79ffae0 (259°), 675a1b15 | ↓ (130,8 ; 96,2) ↖ 0,311 | (130,58 ; 95,98) R06 1,017 |
| P05–P07 | DB0 | 774ae291, 2ccb99aa + 98999b36 (0,7°), ed8fa162 (178°), eb83c39a (77°), 8c2159a2 | F y 93,8 droit ; B y 93,8 droit ; F (125,4 ; 92,0) ↘ (126,1 ; 92,7) ↓ | (122,5 ; 93,8) et (126,1 ; 93,8), R06 1,050 |
| P08/P09/P33/P34 | VDD (R7/U2) | e7c92dce + cea4eb6a, 6f5edbdc, d'origine fb931257, d4d99374, 90a20e4a, f952eb93, 5e37cd27, 43a5a673, 79efd7ae, 78dd6441, 5c8088f6 (« escalier » de 6 bouts de 0,1–0,4 mm, 1 angle aigu d'origine) | F : horizontale y 87,3 (143,5→144,8), R7.1 ↓ en T, ↘ via ; B 1,27 : via ↓ 2,2 ↘ (147,2 ; 91,9) | (145,5 ; 88,0) R06 1,12 |
| P10/P11 | VDD (U1.6) | 582b45ca + a0091969 (275°), 5621865d (272°), 75c68584, e55816c3 | F : U1.6 ↑ droit ; B : via ↓ 2,685 ↙ (138,9 ; 94,9) | (139,865 ; 91,25) |
| P12/P13 | VDD 1,27 | 3d70d5b8 + bbd9b6a2 (178°), 7aab4473 (4°) | F et B horizontaux y 99,4 | (134,65 ; 99,4) R06 1,021 |
| P14 | CTRL_OUT 1,27 | 374f9c32 (43,7°), d5972ace | K4.9 → (124,42 ; 131,07) dans la pastille, ↘ via 7d1bf192 gardé | — |
| P15 | PCB_OUT B | 03671f87 (133°), cb30ced6 | ← 2,2 ↙ 0,71 ↓ 1,2 vers via 02590e03 gardé (contourne CTRL_OUT 1,27) | — |
| P16/P17 | PCB_ADC | 88b8e442 + 2d6bf691 (110°), 31d5c85b (324°), 965c1d7f | F : U1.8 ↓ droit ; B : ← 0,55 ↙ 1,34 | (142,405 ; 94,05) |
| P18/P19/P31/P32 | DIR | baea4cca + db6ffbff, 85ac706d, d'origine 25637963, 9d5477b2 (bout de 0,1 mm, angle aigu de 45° d'origine), 93454329 | B : diagonale droite (145,75 ; 93,45)→via ; jonction en T à 90° (fin de l'angle aigu) ; F ← 0,5 ↖ 0,57 | (142,6 ; 90,3) R06 1,025 |
| P20/P21 | TX1 | b1394119 + cf47d2c5 (166°), 41e1e3cb, c7ffb991 (182°) | F : prolongement de 3d836096 ; B : y 90,05 droit puis ↘ | (144,3 ; 93,6) |
| P22 | TX1 F | 11018c65 (101°), 1f6939c8 | (134,6 ; 88,0) ↙ ↓ vers via 3033516d **gardé** | — |
| P23/P24 | SPI1_SCK | 0329fa1c + 883f3359 (136°), 9ad0f985 (352°), d09952c3 | F : U1.3 ↓ ↙ ; B : (134,3 ; 91,8) → 2,65 ↗ 0,78 | (137,5 ; 91,25) R06 1,026 |
| P25–P28 | RX1 | 077b41f9, 04fcb294 + 530220ac, 74abba58, 7cb733bc, 940cfac8, f11ca794, 8ba00b72 | F horizontaux ; B y 85,3 droit et y 87,1 → ↗ | (142,9 ; 85,3) ; (137,25 ; 87,1) |
| P30 | GND (C3.2) | cc529d82 + 942a39ba (0,21, 194°), 0890b8ee | C3.2 ↓ droit 0,86 | (128,5 ; 84,5) R06 1,050 |
| L01–L09, P29 | liaisons de TP | voir § 4 | | |

Vias gardés tels quels (angles déjà bons) : 27a0c49d, 3033516d, 455cc98b, 7d1bf192, 3b0ffed4, 02590e03, ba3f7987, ab87fd3c ; OSC1 de88887d / 95e8b700 et SPI1_SCK 95c043fb (dérogations) non touchés.

## 4. Points de test (FAITS)
| TP | Statut | Avant | Après |
|---|---|---|---|
| TP2 VDD (requis) | liaison redressée | 138,1° 2,20 mm | 135° 2,19 mm, en T à 90° sur 36aab2e5 |
| TP4 A (requis) | **déplacé** | (156,35 ; 81,65), B.Cu 8,40 mm à 47,7° ; étiquette « A » collée à « …MOTEUR V1 » | (158,6 ; 97,5) rot 180, **posé sur la piste A 44665ddc** (aucune liaison), étiquette à gauche |
| TP5 B | redressée | 91,3° 4,35 | verticale 4,35 en T |
| TP6 DAC | redressée | 178,6° 1,30 | horizontale 1,30 en T |
| TP7 MP (requis) | **déplacé** | B.Cu 1,27, 21,45 mm à 122° | (151,25 ; 133,5), **F.Cu** 1,27 : ↙ 2,33 + ← 11,70 sous K2 jusqu'à CMD_MES (14,03 mm, octilinéaire = plus court chemin libre ; plan GND B.Cu non coupé) |
| TP8 MC | redressée | 135,8° 3,28 | 135° 3,28 en T |
| TP9 5VL (requis) | redressée | 314,2° 5,23 | 315° 5,23 (fin à 0,07 mm du centre de F1.2, dans la pastille) |
| TP11 RE1 (requis) | **gardé**, liaison octilinéaire | B.Cu 14,71 mm à 106,6° | B.Cu ↙ 5,87 + ↓ 9,95 = 15,82 mm vers le nouveau via (128,6 ; 96,0). **Aucune position conforme** trouvée près du net (7 recherches, rayon 4–8 mm, liaison ≤ 10 mm : 0 position ; étiquette F.Cu ou pastille en conflit avec VDD, LOC_5V, Y1, C1, Q5) |
| TP13 5VB (optionnel) | redressée | 214,9° 2,01 | ↖ 1,63 + ← 0,50 vers la jonction (158,6 ; 109,6) |
| TP14 12B (optionnel) | **RETIRÉ** (schéma + PCB) | B.Cu 1,27, 9,33 mm | aucune position à ≤ 5 mm du BUS_12V (courtyards J9/M3x2, piste B) ; le 12 V reste mesurable sur TP3 (après F2) et J9 |
| TP15 DIR (optionnel) | **RETIRÉ** (schéma + PCB) | 4,63 mm à 226° | sa seule place libre est celle de l'étiquette de TP4 (requis) ; toutes les rotations en conflit (piste A, D1, étiquette GND de TP1) |
| TP16 RX | liaison refaite | 4,89 mm en T sur un segment à 180,7° | 4,90 mm verticale en T sur la nouvelle horizontale y 85,3 |
| TP1, TP3, TP10, TP12 | inchangés | | |
Conséquence : `derogations.json` D-002-08 : 16 → **14** étiquettes (copie testée : `derogations_v2.json`) ; 14 TP, les 5 du jeu minimal présents (pcbcheck : 0 « TP requis absent »).

## 5. Borniers et sérigraphie
| Bornier | Fonction (source) | Titre (F.SilkS 1,0/0,15, gauche, place de « ENTRÉE »/« SORTIE ») | Libellés des bornes (existants, 1,2) |
|---|---|---|---|
| J4 | entrée « Commande Avant Arrière » du kart (feuille Relais : « IN entrée / OUT entrée », nets CMD_IN/CMD_OUT, K4 au repos → J5) | **J4 INVERSEUR** | IN / OUT |
| J5 | sortie vers l'entrée de sens du contrôleur (« IN sortie / OUT sortie », CTRL_IN/CTRL_OUT) | **J5 CTRL SENS** | IN / OUT |
| J2 | entrée « Commande POT Moteur » : pédale (GND, curseur CMD_MES, 5 V repris de J3.3) | **J2 PÉDALE** | GND / MES / 5V |
| J3 | sortie vers l'entrée accélérateur du contrôleur (CTRL_MES) | **J3 CTRL ACCÉL.** | GND / MES / 5V |
| J10 | 5 V du contrôleur du kart (note du schéma : « 5V alim : pin 8 weidmuller du controlleur ; GND : pin 1 ») → F1 → LOC_5V | **ALIM 5V** (nouveau, centré (115,3 ; 105,0), sous « +5V ») | 0V / +5V |
Autres corrections : « <- ICSP » (117,932 → 117,1) : n'est plus collé à « U3 » ; référence F1 (111,9 ; 115,1) → (108,0 ; 115,1) : n'est plus collée à « 5VL » ; « A » de TP4 n'est plus collé à « …MOTEUR V1 ». Textes BACNAT/V1 non touchés ; **0 texte dans le disque Ø 7 mm des têtes de vis** (`002_rv2_silk.py`). Rendus regardés : `images_simulation\Z1_borniers_bas.png`, `Z2_J10_ICSP_F1.png`, `Z3_TP4_TP5_bus.png`, photos 2D/3D.
HYPOTHÈSE : « CTRL » = contrôleur moteur du kart (BAC-0501 d'après l'audit, NON VÉRIFIÉ).

## 6. Simulation sur copie (FAITS, `simulation\controles_s2\`)
Copie `simulation\002_Contrôleur_MOTEUR\` (PCB `D49FE0C4…42AC`, sch `DC8A93E6…A5AB`), puis `kicad-cli pcb drc --refill-zones --save-board` **sur la copie** (gouttes + remplissage, comme la FINITION du 16.12).
- `angles_pistes.py` : **0 hors 45°, 0 coude aigu, 0 coude hors 45°** ; 61 segments < 0,3 mm = 59 d'origine inchangés (VDD 32, GND 6, BUS_12V 4, B 4, BUS_12V_F 2, OSC1 2, A 2, CMD_REL_MAN_RC 2, OSC2, RX1, CTRL_MES, CMD_OUT, LOC_5V : sorties de pastille du routage d'origine, 0 défaut d'angle) + 2 nouveaux de 0,283 mm (P01, P02 : sortie des pastilles U3.25/U3.26, pas 0,8 ; deux vias doivent être à ≥ 1,0 mm l'un de l'autre et ≥ 1,0 mm (R06) des pastilles voisines : un décalage de 0,2 mm est inévitable). Segments < 0,5 mm nouveaux : ces 2 + P04 (0,311, TQFP) + P14 (0,42, dans la pastille K4.9).
- `drc_copie.py` (dru du projet, canari OUI 78/78, refill, parité) : **0 erreur, 0 non connecté, parité 0**, 9 avertissements = les 9 `silk_over_copper` de bibliothèque d'avant (F1 ×4, F2 ×4, D2 ×1 ; 002-C01) ; ERC 0 erreur, 7 avertissements = ceux d'avant.
- `audit_JLC.kicad_dru` : 9 avertissements (mêmes), **0 cuivre/perçage**, 0 non connecté.
- `pcbcheck` : 24 violations ; `pcbcheck_derog` (avec `derogations_v2.json`) : **24 couvertes, 0 non couverte, 0 anomalie, code 0** ; vias 78 × 0,7/0,3, R06 7 (= dérogations D-002-04/05/06) ; pistes 466 (317 × 0,508, 149 × 1,27) ; trous 146 (−2 TP).
- `netcompare` : **0** différence (64 composants, 64 empreintes, 209 pastilles, 73 nets).
- Plan GND B.Cu (`002_iles_copie.py`, îles gardées sur copie) : **1 polygone**, 5 013,4 → 5 076,6 mm² (+63 mm² : liaisons B.Cu de TP7 et TP14 supprimées) ; F.Cu 53 → 54 polygones (1 îlot F.Cu de plus, retiré par le mode du projet, non fabriqué).
- `002_rv2_silk.py` : 0 texte sous une tête de vis, 0 texte sur pastille ; 20 paires de boîtes à < 0,25 mm (boîtes prudentes ; les défauts visibles signalés le 16.12 sont corrigés, vérifié sur les rendus).
- `002_rv2_verifie.py` : 2 « défauts » restants = boîtes de texte prudentes TP3/TP13 (étiquettes inchangées, DRC 0).

## 7. Plan d'appels MCP (175 appels, `PLAN_ROUTAGE_V2_appels.json`, uuid complets du PCB `8C527973…`)
| Lot | Appels | Contenu | Contrôle après le lot |
|---|---|---|---|
| S-1 | 2 | `delete_schematic_component(schematicPath=<vrai .kicad_sch>, reference=TP14/TP15, deleteAttachedLabels=true)` | `diff_sch` (−2 symboles, −2 global_label BUS_12V/DIR), ERC 0 erreur |
| P-1 | 4 | `delete_component` TP14, TP15 ; `move_component` TP4 (158,6 ; 97,5) rot 180, TP7 (151,25 ; 133,5) rot 0 | `diff_pcb`, netcompare 0 |
| P-2.1…5 | 84 | `delete_trace(traceUuid)` : 70 segments puis 14 vias | `diff_pcb --types via,segment` |
| P-3 | 14 | `add_via(position{x,y,unit mm}, net)` | lire `size` : 0,7 attendu, sinon `modify_trace(width=0.7)` |
| P-4.1…4 | 63 | `route_trace(start, end, layer, width, net)` (1 segment par appel) | `diff_pcb`, `angles_pistes` |
| P-5 | 7 | 5 `update_graphic` (4 titres, `<- ICSP`), `add_board_text("ALIM 5V", F.SilkS, 1,0, 0,15)`, `move_footprint_text(F1, reference, 108,0 ; 115,1)` | `diff_pcb` textes |
| P-6 | 1 | `refill_zones` | puis close_project, FINITION (Board Setup, gouttes sur copie), contrôle final |
Rappels : jeton MCP, sauvegarde de série `_sauvegarde_2026-12-16_avant_routage_v2`, aucun `.lck`, SHA de départ `8C527973…` ; les appels d'un lot sont indépendants ; `derogations.json` D-002-08 → 14 (texte de `derogations_v2.json`) ; résultat attendu = chiffres du § 6.

## 8. RECOMMANDATIONS et questions pour Nathanaël
1. TP11 (RE1) : la liaison reste longue (15,8 mm en B.Cu sous U3, octilinéaire). Accepter, ou retirer RE1 (la commande de K5 se mesure aussi sur R13.1 / Q5.1) ?
2. TP14 (12B) et TP15 (DIR) retirés : d'accord ? (12 V mesurable sur TP3 et J9 ; DIR sur R8.1.)
3. Titres des borniers : « CTRL » = contrôleur moteur du kart (BAC-0501 ?) ; J10 = 5 V du Weidmüller du contrôleur (broche 8 = +5V, broche 1 = 0V) : à confirmer.
4. Nettoyage facultatif à la main ou dans une passe suivante : 59 bouts < 0,3 mm d'origine (surtout VDD près de U1/U3), sans défaut d'angle.

## 9. Images (toutes regardées)
`images_avant\` : zone_U3_FB, zone_J9_TP, zone_TP6_7_8, zone_gauche, zone_K4, zone_A_JP2, zone_RE1, zone_RE1_F, zone_RE1_B, zoom_borniers_bas, zoom_J10, zoom_bande_J5_J2, photos\002_avant_vue_PCB_dessus/dessous.
`images_simulation\` : R1_zone_U3_U1, R2_zone_U2_A_TP4, R3_zone_K4_K2_TP7, R4_zone_gauche, R5_zone_J9_TP5_TP13, Z1_borniers_bas, Z2_J10_ICSP_F1, Z3_TP4_TP5_bus, photos\002_sim_vue_PCB_dessus/dessous, 002_sim_3D_dessus/dessous.
