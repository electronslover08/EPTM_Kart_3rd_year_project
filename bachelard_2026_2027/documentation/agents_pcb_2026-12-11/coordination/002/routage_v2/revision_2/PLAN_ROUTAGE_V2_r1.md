# Carte 002 — Plan de routage V2, révision 1 (relecture_1, points D1 à D10) — 17.12.2026

Agent plan, **sans MCP** (aucun outil `mcp__kicad__*` appelé ; leurs schémas ont seulement été lus avec ToolSearch). Aucun fichier du projet n'a été modifié. Tout le travail est dans `COORD\002\routage_v2\`.
La version d'avant est conservée : `revision_1\PLAN_ROUTAGE_V2_r0.md`, `_r0.json`, `PLAN_ROUTAGE_V2_appels_r0.json`, `spec_v2_r0_avant_revision.json`. La copie simulée r0 a été **déplacée** dans `simulation\r0_D49FE0C4\` (rien n'a été supprimé).
Fichiers à jour : `spec_v2.json` (géométrie), `PLAN_ROUTAGE_V2_appels.json` (**284 appels MCP**, uuid complets du PCB `8C527973…`), `PLAN_ROUTAGE_V2.json` (synthèse), copie simulée `simulation\002_Contrôleur_MOTEUR\` (PCB `D308C906…F01BF0`), contrôles `simulation\controles_s5\` (s3 et s4 sont les itérations).

## 0. Reprise (FAITS)
- SHA-256 du projet relus au début et à la fin : PCB `8C527973E1098567…` = `base\` ; sch `FB56FFD1…`, pro `AB1C369D…`, dru `2386A195…` identiques. `base\origine.kicad_pcb` = sauvegarde générale `32E2995B…`. 0 `*.lck`.
- Outils de r0 réutilisés après contrôle (`002_rv2_geo`, `_verifie`, `_cherche`, `_silk`, outils du relecteur `002_rel1_rendu.py`). Nouveaux scripts (py_compile 0, pyflakes 0, exécutés) : `002_rv2b_textes.py` (textes et boîtes), `002_rv2b_crochets.py` (classement des segments < 0,5 mm et redressement automatique), `002_rv2b_simule.py` (copie de `002_rv2_simule.py` + champs d'empreintes tournées + suppression de `gr_text`), `002_rv2b_pipeline.ps1`, `002_rv2b_plan_mcp.py`.

## 1. Inventaire avant (FAITS, `angles_pistes.py` et `002_rv2b_crochets.py`)
| | segments | hors 45° | coudes aigus | coudes hors 45° | < 0,3 mm | < 0,5 mm | crochets entre deux virages |
|---|---|---|---|---|---|---|---|
| Origine | 459 | 0 | 0 | 0 | 69 | 106 | 33 |
| Actuel (16.12) | 473 | 39 (136,8 mm) | 3 | 24 | 66 | 104 | 33 |
| **Simulation révision 1** | **439** | **0** | **0** | **0** | 42 | 69 | **2 (justifiés)** |

Définition (D7) : un segment < 0,5 mm est classé « sortie » si la ligne droite qui le contient touche une pastille ou un via ; « aligné » si cette ligne droite (segments alignés fusionnés) fait ≥ 0,5 mm ; « crochet » sinon. Mon classement trouve 30 crochets sur la copie r0, comme le relecteur ; l'affirmation de r0 (« 59 d'origine = sorties de pastille ») était fausse.

## 2. Règles appliquées
Segments à 0/45/90/135° ; virages de 45° ; **0 coude à 90°** dans les nouvelles pistes (`virages_90 : []`) ; aucun angle aigu ; aucune ligne droite < 0,5 mm entre deux virages, sauf à la sortie des pastilles fines du TQFP (P01, P02, P04 : 0,283 / 0,283 / 0,311, justifiés en r0) ; arrivée dans l'axe des pastilles ; même couche et même largeur que la piste remplacée ; aucun via ajouté (14 vias déplacés en r0) ; isolations du `.kicad_dru` (marge minimale du modèle +0,015 mm, DRC 0 erreur) ; rapport longueur / octilinéaire ≤ 1,3 (exception C02 = 1,31, ci-dessous) ; quartz OSC1/OSC2 : aucun objet touché.

## 3. Chaînes reprises (63 pistes, 90 segments, 124 segments supprimés, 51 chaînes)
Les 35 chaînes de r0 sont gardées (tableau de `revision_1\PLAN_ROUTAGE_V2_r0.md` § 3), sauf P08/P33/P34 remplacées (D5). Ajouts de la révision :

| Id | Net, couche, largeur | Avant (uuid) | Après | Point |
|---|---|---|---|---|
| P08b/c/d | VDD F 0,508 | 65e5ce9e, 8589fe45, f3f3f76d (escalier de U1.1), 6b82d978, 190b1b57 (« > » à 90°) + P08/P33/P34 de r0 | U1.1 (142,405 ; 87,35) → (145,9 ; 87,35) une seule horizontale ; R7.1 ↓ 0,75 en T ; verticale x 145,9 (84,8 → 87,6) puis 45° 0,566 vers le via (145,5 ; 88,0). L'horizontale passe à 0,346 mm du via GND 74e4ae75 (règle 0,30) ; la verticale à 0,392 de U2.2 | D5 |
| L06b | BUS_5V F 1,27 | 8858cdf4 (r0 : 1,63 + 0,50 en équerre) | TP13 déplacé de 0,5 mm en (160,2 ; 111,2) : une diagonale de 2,263 mm jusqu'au coin (158,6 ; 109,6). Jonction en Y (angle minimal 90°) ; le T proposé en (158,6 ; 109,1) aurait laissé un angle de 45° avec le bout de 0,5 mm | D6 |
| L10 | BUS_12V_F F 1,27 | 706fcd1c (1,50) | TP3 en (162,4 ; 121,33) : 0,615 mm, perpendiculaire à 1d0ba056 | D4 |
| X1 | VDD F 0,508 | 23e9a2c7, e597e5ab (0,30), e2d4c6ce | une diagonale (128,9 ; 81,8) → (130,2 ; 83,1) depuis C3.1 sur la ligne x − y = 47,1 (garde 0,40 mm à C3.2) | D7 |
| X2a/b | VDD F 0,508 | 4d2a29d3, 3a1dfe00, 6db09d58, 1be93fe5 | verticale (130,2 ; 84,2 → 84,6) en T sur une horizontale (129,8 → 130,7 ; 84,6). X2a 0,40 mm est alignée sur 0802022e : une droite de 1,5 mm | D7 |
| X3 | VDD F 0,508 | 61306045, 97453d30 (0,30), c2086982, 95462348, 63897832 | une diagonale (139,0 ; 83,7) → (140,4 ; 82,3) depuis C5.1 (supprime aussi un angle aigu de 45° dans la pastille) | D7 |
| M1 | VDD F 0,508 | 1818469f, 84e940f7 (0,10) | via b07b8cca → (117,65 ; 119,95) en T à 90° sur la diagonale de D5 | D7 |
| M2a/b | VDD F 1,27 | b558d4f9, 9d29b778, 2203aba5, 5176ac5e | verticale x 118 et horizontale y 116,1 jusqu'au nœud (118 ; 116,1) | D7 |
| M3/M4 | A F 0,508 | ef166147, 144323bc, 06fd5fd7 (0,10), b12e3004 | verticale x 158,1 (92,3 → 86,8) en T sur y 86,8 ; diagonale (156,9 ; 93,5) → (158,1 ; 92,3) | D7 |
| M6 | VDD F 1,27 | a830776e, 04cea9f2 | verticale x 142,3 jusqu'à y 95,4 (T) | D7 |
| M7 | VDD F 0,508 | cde0cff6, 26d53254 (0,10) | diagonale prolongée jusqu'à (120,25 ; 83,95), T à 90° | D7 |
| M8 | LOC_5V F 1,27 | aa9e0dfb, d7be73a5 | horizontale y 111,2 jusqu'à x 119,4 (T) | D7 |
| M9a/b | BUS_12V F 1,27 | 1ae03870, cc3b8ab2, 0a124cdb, 1d09d910 | verticale x 162 (91,5 → 98,1) et horizontale y 91,4, toutes deux en T | D7 |
| M10 | BUS_12V_F F 1,27 | 1d7cfd14, eb489fe7 | verticale x 167,2 jusqu'à y 127,3 (T) | D7 |
| M11a/b | VDD F 1,27 | b9e6b10b, ded53ff6, 4d06c990, 98b2c60d, 7acc5b02 | diagonale (144,7 ; 82,3) → (145,7 ; 83,3), horizontale y 83,3 → 149,5 ; verticale x 145,9 depuis y 83,3 (T) | D7 |
| C01 | CTRL_MES B 1,27 | 1bc5ed3e, 8923a063, 6f9c5561 | (138,6 ; 133,1) ↓ 3,5 puis 45° vers le via (139,6 ; 137,6) | D7 |
| C02 | CMD_OUT B 1,27 | 97195291, be7dd3b5 (0,283), 4fa53ff7 | → 3,1 ; 45° 0,566 ; ↓ 2,45 vers le via (125,6 ; 124,85). Rapport 1,31 : c'est l'équerre d'origine (1,33 avant), raccourcie de 0,12 mm | D7 |
| C03 | SPI1_SCK F 0,508 | 09bc6790, f487f2a4 (0,424), a29d7082 | via 95c043fb ↓ 1,4 ; 45° 0,566 ; → U3.37 dans l'axe. Marge 0,031 mm sur U3.38 (règle 0,24) | D7 |

C01 à C03 viennent du redresseur automatique (`revision_1\crochets\essai_sur_sim_r0.json`). Les autres ont été calculés à la main, puis contrôlés par `002_rv2_verifie.py` (isolation, angles, raccordement) et par le DRC.

## 4. Points de test
| TP | Statut | Détail |
|---|---|---|
| TP7 MP (requis) | **gardé** (151,25 ; 133,5), liaison 14,03 mm (r0) | D8, recherches (`revision_1\requetes\`) : 0 position avec une liaison ≤ 5 mm dans un rayon de 6 mm autour de (138,5 ; 140) ; 0 position ≤ 12 mm dans un rayon de 5 mm autour de (139 ; 119), au-dessus de K2 ; 0 position < 13,9 mm dans un rayon de 9 mm autour de (138 ; 140). Raisons : courtyards K5/K2 (1,8 mm entre eux, un TP en demande 3,2), CTRL_MES en B.Cu sous la pastille, et la bande des titres de borniers. **Question avec TP11** |
| TP11 RE1 (requis) | gardé, 15,82 mm (r0) | question déjà posée ; compromis accepté par le relecteur |
| TP13 5VB | déplacé de 0,5 mm | D6 |
| TP3 12V | déplacé (162,4 ; 121,33) | liaison 0,615 mm ; étiquette 1,25 mm plus bas |
| TP16 RX | tourné de 180° | « RX » à droite du TP, plus sous « …MOTEUR V1 » (V1 non touché) |
| TP14, TP15 | retirés (r0) | inchangé |
| TP4 | déplacé (r0) | inchangé |
14 TP, D-002-08 = 14 (`derogations_v2.json`, comme en r0).

## 5. Borniers et sérigraphie
Bande disponible (FAIT, fichier) : trait bas des relais y 137,30 (bord 137,36) → trait haut des borniers y 141,14 (bord 141,08) = 3,72 mm. Titres 1,2/0,2 centrés (`add_board_text`) sur y 138,32, libellés des bornes 1,2/0,18 déplacés sur y 140,13 (`update_graphic`). Boîtes : 0,20 mm sous les relais, **0,30 mm entre les deux lignes**, 0,20 mm au-dessus des borniers. Références Jx (1,0/0,15, taille non modifiable par le MCP) placées en tête de chaque titre.

| Bornier | Titre | Bornes | Source |
|---|---|---|---|
| J4 | **J4 INV. AV/AR** (104,4 → 117,65) | IN / OUT | feuille Relais « Commande Avant Arrière », « IN entrée / OUT entrée » ; audit : J4.1 = CMD_IN, inverseur du kart |
| J5 | **J5 CTRL SENS** (119,65 → 131,82 ; **2,0 mm** après J4) | IN / OUT | « IN sortie / OUT sortie » ; J5 = entrée de sens du contrôleur |
| J2 | **J2 PÉDALE** | GND / MES / 5V | « Commande POT Moteur », J2.2 = CMD_MES |
| J3 | **J3 CTRL ACCÉL.** (157,0 → 171,3) | GND / MES / 5V | J3.2 = CTRL_MES. Le titre commence après « MC » (TP8, 0,65 mm), car TP8 occupe la bande au-dessus de J3.1 |
| J10 | **J10 ALIM 5V** sous le corps (y 106,51) | « 0V » (111,2 ; 97,84) et « +5V » (111,2 ; 102,92), en face de chaque borne, à 0,28 mm du corps | note du schéma : 5 V = broche 8 du Weidmüller du contrôleur, GND = broche 1. TP2 à 1,06 mm, TP10 à 3,3 mm |

Autres textes : C5 → (141,2 ; 82,32) (RE1–C5 1,5 mm, D3) ; Q4 et Q5 horizontaux en (126,3 ; 119,2) et (137,8 ; 119,2) (K5 et K2 à ≥ 0,84 mm, D4 ; la 1re position était à 0,08 mm du triangle de la broche 1, corrigée) ; U3 au centre du boîtier (n'est plus sur la ligne de « <- ICSP », qui reste à sa position d'origine) ; C7 → (155,2 ; 81,6) (« RX » est maintenant à droite de TP16) ; F1 (108,0 ; 115,1) (r0).
« 5V CTRL » (D9) a été essayé en 1,0/0,15 (`controles_s4`, `S01` de s4) puis abandonné : collé au « MES » de J2 et au « GND » de J3. « 5V » est gardé ; question ci-dessous.
Résultat (`002_rv2_silk.py --ecart 0.30`, DRC) : 0 texte sous une tête de vis, 0 texte sur une pastille, DRC `silk_overlap` = 0. Seules 2 paires sont à moins de 0,30 mm : 5VB/12V 0,279 (≥ 0,25 demandé ; étiquettes décalées de 2,3 mm en hauteur, chacune à 0,72 mm de son TP) et JP2/« BUS RS-485 » 0,29 (d'avant, non touché).

## 6. Segments courts restants (D7, tous justifiés)
- 63 « sorties » de pastille ou de via, dont 5 nouvelles : P01 et P02 (0,283), P04 (0,311), P14 (0,42 dans K4.9), X2a (alignée, droite de 1,5 mm).
- 4 « alignés », dont la droite fait ≥ 0,5 mm : X2a 0,40 (1,5), c772c4bf 0,20 (4,3), c97c6462 0,20 (1,5), 1f1e3247 0,40 (3,34).
- 2 crochets : **32fd6e8a OSC1** 0,424 (quartz, à ne pas toucher : NOTE_CHEF_DE_PROJET ; invisible, 0,424 < 0,508) ; **881c2b0b B** 0,100 (routage d'origine ; jonction en Y à 45° près de U2.7 : toute variante garde un angle de 45° ; 0,1 < w/2 = 0,254, invisible).

## 7. Simulation sur copie (FAITS, `simulation\controles_s5\`)
- `kicad-cli pcb drc --refill-zones --save-board` sur la copie (gouttes et remplissage).
- `drc_copie.py` (dru du projet, canari OUI 78/78) : **0 erreur, 0 non connecté, parité 0**, 9 avertissements = les 9 `silk_over_copper` de bibliothèque d'avant (F1 ×4, F2 ×4, D2 ×1) ; ERC 0 erreur, 7 avertissements (ceux d'avant).
- `audit_JLC.kicad_dru` : **0 cuivre/perçage**, les mêmes 9 avertissements.
- `pcbcheck` : 24 violations ; `pcbcheck_derog` (`derogations_v2.json`) : **24 couvertes, 0 non couverte, code 0**.
- `netcompare` : **0** (64 composants, 209 pastilles, 73 nets).
- `angles_pistes` : **0 hors 45°, 0 coude aigu, 0 coude hors 45°** (439 segments).
- Plan GND B.Cu (`002_iles_copie.py`) : **1 polygone**, 5 077,7 mm² ; F.Cu 53 polygones (54 en r0).
- `002_rv2_verifie.py` : 3 remarques (C02 1,31 ; étiquettes F.Cu TP13/TP3 à 0,279 contre la règle prudente de 0,30 du modèle ; DRC 0) ; 0 virage à 90°.

## 8. Plan d'appels MCP (284 appels, `PLAN_ROUTAGE_V2_appels.json`)
| Lot | Appels | Contenu | Contrôle après le lot |
|---|---|---|---|
| S-1 | 2 | `delete_schematic_component` TP14, TP15 (deleteAttachedLabels) | diff_sch, ERC 0 erreur |
| P-1 | 7 | `delete_component` TP14/TP15 ; `move_component` TP4, TP7, TP13, TP3, TP16 (position + rotation) | diff_pcb footprint, netcompare 0 |
| P-2.1 … 2.7 | 124 | `delete_trace(traceUuid)` des segments | diff_pcb segment |
| P-3 | 14 | `delete_trace` des vias | diff_pcb via |
| P-4 | 14 | `add_via` | taille 0,7 lue, sinon `modify_trace(width 0.7)` |
| P-5.1 … 5.5 | 90 | `route_trace` (1 segment par appel) | diff_pcb, angles_pistes |
| P-6 | 4 | `delete_graphic` des 4 anciens titres (ENTRÉE/SORTIE 1,0/0,15) | diff_pcb gr_text |
| P-7 | 17 | 5 `add_board_text` (4 titres + « ALIM 5V », 1,2/0,2) ; 12 `update_graphic(position)` (10 libellés des borniers, « 0V », « +5V ») | justification gardée, 0 texte en double, silk |
| P-8 | 11 | `move_footprint_text(reference)` J2, J3, J4, J5, J10 (rotation 0), C5, C7, Q4/Q5/U3 (rotation 0), F1 | angle écrit à lire (absolu attendu ; **NON VÉRIFIÉ** : le MCP peut l'ajouter à l'angle de l'empreinte) |
| P-9 | 1 | `refill_zones` | puis close_project, FINITION (gouttes sur copie), contrôle final = § 7 |
Rappels : jeton MCP, sauvegarde de série avant chaque série, SHA de départ `8C527973…`, aucun `.lck`. Les lots s'enchaînent dans l'ordre (suppressions avant ajouts), et les appels d'un même lot sont indépendants. `derogations.json` D-002-08 → 14.

## 9. HYPOTHÈSES, RISQUES et questions pour Nathanaël
1. TP7 (14,03 mm) et TP11 (15,82 mm) : accepter ces liaisons, ou retirer TP7 (la tension de la pédale se mesure aussi sur la vis J2.2) ?
2. TP8 « MC » (optionnel) : le retirer pour centrer « J3 CTRL ACCÉL. » au-dessus de J3 ? (CTRL_MES se mesure sur la vis J3.2.)
3. J2.3 et J3.3 : « 5V » est le 5 V du contrôleur (J3.3 → J2.3), pas le 5 V de la carte. Écrire « 5V CTRL » en police 1,0, ce qui serre les libellés ?
4. « INV. AV/AR » = inverseur avant/arrière du kart (audit) ; « CTRL » = contrôleur BAC-0501 (**NON VÉRIFIÉ**).
5. Le titre « J10 ALIM 5V » est serré entre le corps de J10 et le porte-fusible F1 (boîtes à 0,17 mm des traits, encre à ≈ 0,23 mm ; DRC `silk_overlap` 0). Sur le rendu 3D, il est lisible mais dans l'ombre du bornier.
6. `move_footprint_text(rotation)` : le sens absolu ou relatif est NON VÉRIFIÉ ; lire l'angle dans le fichier après le lot P-8.
7. D10 : dossier parasite `simulation\002_ContrÃ´leur_MOTEUR\` (1 `.kicad_prl`, 2 311 octets, 17.12 08:28:11, créé pendant l'essai r0). Signalé, pas supprimé ; cette révision n'en a pas créé d'autre.

## 10. Images (toutes regardées)
`revision_1\images_avant\` : A01_bande_borniers, A02_haut_U3_C5_RX, A03_droite_TP13_TP3, A04_J10_TP2_TP10, A05_droite_TP7_TP8_J3.
`revision_1\images_simulation\` : S01_titres_borniers, S02_J10, S03_U1_R7_VDD, S04_TP13_TP3, S05_refs_Q_K_C5_U3, S06_C3_C5_escaliers, S07_K4_D5_LOC5V, S08_A_B_BUS12V, S09_K2_K5_B, S10_U3_SCK, S11_BUS12VF_F2, S12_3D_J10, S13_3D_borniers, essai_TP16_C7 (itération s3) ; `photos\002_rev1_vue_PCB_dessus/dessous.png`, `002_rev1_3D_dessus/dessous.png`.
