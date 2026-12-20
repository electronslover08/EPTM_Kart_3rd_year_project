# Carte 002 — Plan de routage V2, révision 2 (relecture_2, défauts D1 à D7) — 17.12.2026

Agent plan Sonnet (effort high), **sans MCP** (aucun outil `mcp__kicad__*` appelé). Aucun fichier du projet modifié (SHA-256 du PCB du projet relu au début : `8C527973E1098567…` = `base\`). Tout le travail est dans `COORD\002\routage_v2\`.
Versions d'avant conservées : `revision_2\PLAN_ROUTAGE_V2_r1.md/.json`, `revision_2\PLAN_ROUTAGE_V2_appels_r1.json`, `revision_2\spec_v2_r1_avant_revision2.json`, `revision_2\derogations_v2_r1.json`. Le plan r1 (§ 0 à 4 : reprise, règles, chaînes P01…C03) reste valable : cette révision ne change que ce qui est listé ci-dessous.
Fichiers à jour : `spec_v2.json` (généré par `scripts\002_rv2d_spec.py --entree revision_2\spec_v2_r1_avant_revision2.json --tp16`), `PLAN_ROUTAGE_V2_appels.json` (**297 appels MCP**, uuid complets du PCB actuel, généré par `scripts\002_rv2d_plan_mcp.py`), copie simulée `simulation\002_Contrôleur_MOTEUR\` (PCB `0DA584E5A57233A9…`), contrôles `simulation\controles_s9\` (s6 à s8 = itérations).
Nouveaux scripts (py_compile 0, pyflakes 0, exécutés) : `002_rv2d_spec.py`, `002_rv2d_plan_mcp.py`, `002_rv2d_scan_tp.py` (balayage de positions de TP : le seul pyflakes restant, `import math` inutile, est sans effet).

## 1. Inventaire avant (FAITS, `angles_pistes.py`, inchangé depuis r1)
| | segments | hors 45° | coudes aigus | coudes hors 45° | < 0,3 mm | crochets entre virages |
|---|---|---|---|---|---|---|
| Origine | 459 | 0 | 0 | 0 | 69 | 33 |
| Actuel (16.12) | 473 | 39 (136,8 mm) | 3 | 24 | 66 | 33 |
| **Simulation r2** | **439** | **0** | **0** | **0** | 42 | 2 (justifiés, § 6) |

## 2. Correction de chaque défaut de la relecture n° 2
| Défaut | Décision | Détail chiffré |
|---|---|---|
| **D1** J3 : titre décalé de +8,1 mm | **Corrigé** | TP8 « MC » (optionnel, gardé) déplacé de (151,0 ; 136,75) à **(151,5 ; 136,25)** : sa pastille ne touche plus la bande des titres. Pour garder les courtyards de TP (cercle de 1,6 mm, centres ≥ 3,2 mm, `courtyards_overlap` = erreur) TP7 passe de (151,25 ; 133,5) à **(151,7 ; 133,0)** (distance TP7-TP8 3,32 mm, marge +0,056). Liaison L04 : (151,5 ; 136,25) → (148,68 ; 139,07), 3,99 mm, en T sur la diagonale CTRL_MES existante. Liaison L09 : (151,7 ; 133,0) → 45° → (149,55 ; 135,15) → horizontale → (137,9 ; 135,15), marge +0,105 mm. Le titre « J3 CTRL ACCÉL. » est maintenant **centré sur J3** (corps 148,33 à 163,69 ; groupe réf. + titre de 148,85 à 163,18). |
| **D2** J10 : titre collé | **Corrigé** | Le titre passe à 1,0/0,15 (comme la réf. J10, mêmes tailles dans la ligne) à y 106,51, centre 112,175 (de 108,95 à 115,40). Il reste 0,305 mm du trait du corps (105,58) et du porte-fusible (107,44 ; 108,0 pour x 107 à 116,8). `002_rv2_silk.py --ecart 0.30` : J10 ne figure pas dans les paires < 0,30 ; DRC `silk_overlap` = 0. Limite : sur le rendu 3D le bornier projette son ombre sur « J10 » (artefact de rendu ; l'encre réelle est blanche). |
| **D3** VDD R7/U1 : coude écrasé | **Corrigé** | Via V05 déplacé de (145,5 ; 88,0) à **(145,5 ; 87,35)** (sur l'axe de l'horizontale de U1.1 ; marge R06 +0,046 : centre-bord de U2.2 = 1,046 mm). P08b : (142,405 ; 87,35) → (145,5 ; 87,35) directement dans le via. P08d : verticale (145,9 ; 84,8) → (145,9 ; 86,95) puis 45° de 0,566 mm vers le via. P09 (B.Cu 1,27) part de (145,5 ; 87,35). Il n'y a plus de droite de 0,25 mm ; l'isolation du via GND 74e4ae75 reste 0,346 mm (inchangée) ; marges des 4 pistes ≥ +0,015 mm (DRC 0). |
| **D4** TP7 (14,69 mm) et TP11 (15,82 mm) | **Décision de Nathanaël requise** (inchangé) | 4e recherche faite (`002_rv2d_scan_tp.py`, bande x 126-137, y 134-142, pas 0,25 mm, 4 rotations, 5 940 essais) : seules des positions autour de (136-137 ; 138-139,5), à 0,9-1,4 mm du cuivre CMD_MES, passent cuivre et courtyard, mais elles occupent la ligne des titres de J2 : il faudrait pousser le groupe « J2 PÉDALE » (8,93 mm) contre « J3 » (écart de 0,5 mm seulement) et « MP » n'aurait aucune place hors cuivre. Non retenu. La liaison L09 garde 14,69 mm (+0,66 mm à cause du déplacement de TP7). Options pour Nathanaël : (a) accepter ; (b) retirer TP7 (mesure possible sur la vis J2.2) ; (c) accepter un titre J2 décalé à droite. Même question pour TP11 (B.Cu 15,82 mm sous U3, compromis déjà accepté). |
| **D5** « 5V » ambigu | **Corrigé (libellé à confirmer)** | J2.3 devient « 5V PÉD. » (5 V fourni à la pédale) et J3.3 « 5V CTRL » (5 V venant du contrôleur ; J3.3 est relié à J2.3 sur la carte et à aucun 5 V de la carte), en 1,0/0,15 comme tous les libellés de bornes, décalés de +0,6 mm pour garder 1,0 mm d'écart avec « MES ». Question : confirmer « CTRL = contrôleur BAC-0501 » (NON VÉRIFIÉ). |
| **D6** CTRL_OUT sort de travers de K4.9 | **Non corrigé, justifié** | Une sortie horizontale de 0,5 mm au-delà du bord (x ≥ 125,6) imposerait un via à (125,6 + d ; 131,07 + d), donc à moins de 1,0 mm du bord de K5.4 (PCB_OUT, coin 126,4 ; 131,57) pour tout d (R06) ; le via (125,5 ; 132,15) est à 1,07 mm. La piste de 1,27 mm est de toute façon plus large que la pastille (1,0 mm). |
| **D7** J4 décalé de −2,1 mm | **Amélioré** | Titres raccourcis (« INV AV/AR ») : groupe J4 de 107,05 à 119,22 (décalage −1,2 mm), groupe J5 de 120,72 à 132,89 (+1,15 mm), 1,5 mm entre les deux ; le titre « INV AV/AR » est centré sur J4 (114,26). Tailles : références 1,0/0,15, titres 1,2/0,2 (limite du MCP : la taille d'un champ de référence ne se modifie pas). |
| **D10** dossier `simulation\002_ContrÃ´leur_MOTEUR\` | Signalé, non supprimé | 1 `.kicad_prl` parasite ; la révision n'en a pas créé d'autre. |

## 3. Borniers et sérigraphie (texte final)
Titres 1,2/0,2 centrés, y 138,42 (réf. Jx 1,0/0,15 en tête) ; libellés de bornes tous en **1,0/0,15 centrés**, y 140,15 (0,345 mm sous le titre, 0,305 mm au-dessus du corps).
| Bornier | Titre | Libellés (net) | Source |
|---|---|---|---|
| J4 | J4 INV AV/AR | IN (CMD_IN) / OUT (CMD_OUT) | feuille Relais « Commande Avant Arrière », audit : inverseur du kart |
| J5 | J5 CTRL SENS | IN / OUT (CTRL_IN / CTRL_OUT) | « IN sortie / OUT sortie » : entrée de sens du contrôleur |
| J2 | J2 PÉDALE | GND / MES (CMD_MES) / 5V PÉD. | « Commande POT Moteur » |
| J3 | J3 CTRL ACCÉL. | GND / MES (CTRL_MES) / 5V CTRL | sortie vers le contrôleur |
| J10 | J10 ALIM 5V | « 0V » (GND), « +5V » (Net-(J10-Pin_2)) en face de chaque borne | note du schéma : 5 V = broche 8 du Weidmüller, GND = broche 1 |
Résultat (`002_rv2_silk.py --ecart 0.30`, DRC) : 0 texte sous tête de vis, 0 texte sur pastille, **DRC `silk_overlap` 0** (un premier essai à y 138,32 donnait 0,1476 mm entre « INV AV/AR » et le trait de K4 ; corrigé en y 138,42). Seules 2 paires à < 0,30 mm : TP13 « 5VB » / TP3 « 12V » 0,279 (inchangé) et JP2 / « BUS RS-485 » 0,29 (d'origine, non touché). Les textes BACNAT et V1 ne sont pas touchés.
TP16 « RX » passe de x 146,75 à 147,2 : sa liaison B.Cu devient une verticale droite qui arrive directement sur le via RX1 (147,2 ; 85,3), sans T à 0,45 mm du bout (point signalé par le relecteur) ; marge TP +0,000.

## 4. Simulation sur copie (FAITS, `simulation\controles_s9\`)
- `drc_copie.py` (dru du projet, canari OUI 78/78) : **0 erreur, 0 non connecté, parité 0**, 9 avertissements = les 9 `silk_over_copper` de bibliothèque d'avant (F1 ×4, F2 ×4, D2 ×1) ; ERC 0 erreur, 7 avertissements (ceux d'avant).
- `audit_JLC.kicad_dru` : **0 cuivre/perçage**, mêmes 9 avertissements.
- `pcbcheck` : 24 violations ; `pcbcheck_derog` (`derogations_v2.json`, D-002-08 = 14) : **24 couvertes, 0 non couverte, code 0**.
- `netcompare` : **0** (64 composants, 209 pastilles, 73 nets).
- `angles_pistes` : **0 hors 45°, 0 coude aigu, 0 coude hors 45°** (439 segments).
- `002_rv2_verifie.py` : 3 remarques connues (C02 rapport 1,31 = équerre d'origine ; étiquettes TP13/TP3 à 0,279 mm), 0 virage à 90° isolé.
- `002_rv2b_crochets.py` : 69 segments < 0,5 mm (63 sorties de pastille ou de via, 4 alignés, 2 crochets justifiés).
- `diff_pcb` actuel → simulé : footprints −2 (TP14, TP15) ~17 (TP4, TP7, TP8, TP13, TP3, TP16, Jx, C5, C7, Q4, Q5, U3, F1), gr_text +17 −16, segments +90 −124, vias +14 −14, aucun objet Edge.Cuts modifié (coins arrondis conservés).

## 5. Plan d'appels MCP (297 appels, `PLAN_ROUTAGE_V2_appels.json`)
| Lot | Appels | Contenu | Contrôle |
|---|---|---|---|
| S-1 | 2 | `delete_schematic_component` TP14, TP15 | diff_sch, ERC |
| P-1 | 8 | `delete_component` TP14/TP15 ; `move_component` TP4, TP7 (151,7 ; 133,0 rot 90), TP13, TP3, TP16 (147,2 ; 80,4), TP8 (151,5 ; 136,25) | diff_pcb footprint, netcompare 0 |
| P-2.1 à 2.7 | 124 | `delete_trace(traceUuid)` des segments | diff_pcb segment |
| P-3 | 14 | `delete_trace` des vias | diff_pcb via |
| P-4 | 14 | `add_via` (dont V05 en 145,5 ; 87,35) | taille 0,7 lue, sinon `modify_trace(width 0.7)` |
| P-5.1 à 5.5 | 90 | `route_trace` (1 segment par appel) | diff_pcb, angles_pistes |
| P-6 | 16 | `delete_graphic` : 4 anciens titres + 12 anciens libellés | diff_pcb gr_text |
| P-7 | 17 | `add_board_text` : 4 titres 1,2/0,2, « ALIM 5V » 1,0/0,15, 12 libellés 1,0/0,15 | 0 doublon, silk à 0,30, DRC silk_overlap 0 |
| P-8 | 11 | `move_footprint_text(reference)` J2, J3, J4, J5, J10 (rot 0), C5, C7, Q4, Q5, U3, F1 | angle écrit à lire (**NON VÉRIFIÉ** : absolu ou relatif) |
| P-9 | 1 | `refill_zones` | puis FINITION (gouttes sur copie) et contrôle final = § 4 |
Les lots s'enchaînent dans l'ordre, les appels d'un lot sont indépendants. Rappels : jeton MCP, sauvegarde de série, SHA de départ `8C527973…`, aucun `.lck`, `derogations.json` D-002-08 → 14.

## 6. Risques et questions pour Nathanaël
1. TP7 (14,69 mm) et TP11 (15,82 mm) : accepter, ou retirer TP7 ? (D4)
2. « 5V PÉD. » / « 5V CTRL » : bons libellés ? « CTRL » = contrôleur BAC-0501 ? (NON VÉRIFIÉ)
3. TP14, TP15 retirés : d'accord ?
4. TP7 et TP8 ont été déplacés de 0,5 mm environ pour libérer la ligne des titres de J3.
5. Rendu 3D : « J10 » dans l'ombre du bornier ; angle de la référence J10 après `move_footprint_text` à lire dans le fichier.
6. Crochets restants : 32fd6e8a OSC1 0,424 mm (quartz, à ne pas toucher) ; 881c2b0b B 0,100 mm (routage d'origine, invisible).

## 7. Images (toutes regardées)
`revision_2\zooms\` : R01_borniers_J4_J5_J2, R02_borniers_J2_J3_TP7_TP8, R03_J10_F1, R04_VDD_U1_R7, R05_TP16_C7 (actuel à gauche, simulé à droite, nouveaux segments en vert ; la sérigraphie des zooms est décalée d'environ 0,5 mm, artefact de l'outil). `revision_2\photos\` : 002_rev2_vue_PCB_dessus/dessous.png, 002_rev2_3D_dessus/dessous.png.
