# Carte 004 : plan de routage v2, révision 3 (relecture 2, défauts D1 à D6), 17.12.2026

Agent plan de routage v2 de la carte 004 (Sonnet, effort high). Aucun outil MCP n'a été appelé. Aucun fichier du projet n'a été modifié ; rien n'a été écrit dans le dossier de la carte. Travail dans `COORD\004\routage_v2\` seulement.

Cette révision repart du plan de la révision 2 (archivé sans modification dans `archive_plan_v2_r2_09h14\`, avec la version 1 dans `archive_plan_v1_08h14\`). Les six défauts de `DEFAUTS_RELECTURE_2.md` sont corrigés dans le plan et dans la simulation. Un premier essai interrompu avait déjà produit la simulation `r3_it4` et le plan MCP `plan_mcp_r3` : je les ai **revérifiés** (voir § 0) avant de les reprendre.

- PCB du projet contrôlé au début et à la fin : SHA-256 `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7` ; schéma `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` ; aucun `.lck`. Les deux sont identiques à ceux de la relecture 2.
- Le schéma ne change pas : aucun TP n'est retiré.

Fichiers de cette révision :
- `PLAN_ROUTAGE_V2.json` : données complètes (défauts D1-D6, inventaire, chaînes avant/après, opérations, simulation, appels MCP, images).
- `plan_mcp_r3\appels_mcp.json`, `appels_mcp_liste.md`, `cadre_borniers.svg`, `cumul_L1..L11.json` (`cumul_L10a.json` = L10 sans l'étape à la main M09, reste du premier jet : non utilisé).
- `simulation\r3_it4\` : copie simulée finale (PCB simulé SHA-256 `6A8E8C9960BFF01757C2705DF3250BF3AEE884E0ED02CB6ECD26A9BEC3E00EE6`). Itérations : `r3_it1` à `r3_it3`.
- `simulation\r3_lots_b\` : état simulé après chaque lot (`controles_par_lot.txt`). `simulation\r3_lots\` est un dossier vide du premier jet (le script refuse un dossier existant) : non utilisé.
- `revision_3\courts_r3_it4.json` : segments de moins de 0,5 mm classés.
- `images\r3_final\` (images regardées), `images\r2_avant\` (avant).

Scripts (`COORD\scripts\`, py_compile et pyflakes : 0 message ; exécutés) : `004_rv4_plan.py`, `004_rv4_simule.py`, `004_rv4_iteration.ps1`, `004_rv4_lots.ps1`, `004_rv4_plan_mcp.py` (premier jet, relus), `004_rv5_rapport.py` (nouveau : assemble le JSON), sur la base des `004_rv3_*.py` de la révision 2.

## 0. Ce que j'ai revérifié moi-même

- `plan_mcp_r3` régénéré à partir de `simulation\r3_it4\plan_operations.json` : `appels_mcp.json`, `cumul_L10.json` et `cumul_L11.json` sont **identiques octet pour octet** à ceux du dossier. Le plan d'appels correspond donc à la simulation.
- Simulation lot par lot relancée (`004_rv4_lots.ps1`, 11 lots, `r3_lots_b`) : le PCB après L11 a la même géométrie que `r3_it4` (diff_pcb : segments +0 −0 ~0, vias +0 −0 ~0 ; seuls les uuid changent, et 7 gouttes sont régénérées dans un autre ordre). SHA du PCB du projet identique après la série.
- DRC de `r3_it4` relu : 29 avertissements, tous déjà présents avant ; 0 erreur.
- Images regardées une par une (§ 13).

## 1. Défauts de la relecture 2 (D1 à D6) : traitement

| Défaut | Correction (FAIT dans la simulation) | Vérification |
|---|---|---|
| D1 « PIN8=+5V » collé à « 5V EXT » (0,45 mm) | T05 y 92,5 → 91,35 ; T06 94,2 → 93,05 ; T09 95,65 → 94,65 ; « Tout droit ! » (M01) 89,6 → 89,05. Écarts d'encre réguliers de 0,48 et 0,46 mm. Le bas de « PIN8=+5V » est à environ 0,9 mm du haut de « EXT ». Un essai à +0,6 mm (r3_it2) ne donnait que 0,73 mm : refusé | `s_J10_TXT.png`, 0 nouvel avertissement DRC |
| D2 « VERS WEIDMULLER KART » | T06 = « DU WEIDMULLER KART » (18 caractères, 1,0/0,15). J10 est une entrée qui vient du Weidmüller (note du schéma) | `s_J10_TXT.png` |
| D3 étiquette « B » de TP5 | M08 `move_footprint_text` (TP5, champ `${VALUE}`) (171,5 ; 77,6) → (169,7 ; 77,6). M09 : la 2e étiquette `${VALUE}` (F.SilkS `f995b331`) est inaccessible au MCP : **à la main** (non comptée). B est à 2,1 mm de TP5 et 3,0 mm de TP4 | `sF_TP_AB.png` |
| D4 textes de J2 collés (lot L11) | La proposition du relecteur (GND et +5V à 1,2/0,2) a été **essayée et refusée** : 4 violations `pcbcheck` non couvertes (texte cuivre < 1,5 / trait < 0,3). GND et +5V gardent 1,5/0,3. Pile régulière (écart d'encre 0,5 mm) : SORTIE 5V y 93,2 ; GND 95,30 ; ALM- 97,275 ; PEND- 98,925 ; +5V 100,90 ; PUL+ DIR+ (183,45 ; 102,875), à plus de 0,5 mm de la barre du peigne | `s_J2_TXT.png` |
| D5 quartz : arrivée à 0,163 mm de l'axe de C1.1 | Descente OSC1 décalée en x 128,263 : vias (128,263 ; 94,0) et (128,263 ; 87,0) ; segments F.Cu 92,5→94,0, B.Cu 94,0→87,0, F.Cu 87,0→88,3. Arrivée sur Y1.1 (7,875 mm de large) toujours perpendiculaire. Via 87,0 à 1,000 mm de U3.32 (req. 0,24) ; via 94,0 à 2,915 mm de la VDD ; R06 1,350 (U3.32) et 5,183 (C3.2) | `z_QUARTZ.png` |
| D6 net B : départ par le flanc de J9.4 | B.Cu horizontal (152,19 ; 70,23)→(151,555 ; 70,23), 0,635 mm, 0,508, depuis le centre de J9.4, puis la diagonale du plan. Isolations J9.5 / J9.6 inchangées (0,333 ; 0,306 sur x 149,6) | `z_J9_B.png` |

**Accepté par le relecteur, non refait** : décrochement du net A en x 155,1 ; nœud en T (155,1 ; 79,2) ; deux branches A sur J11.3 ; décalages de 0,05 mm des vias GND D5.1 / U2.5 / D7 ; boucles d'origine LED_PEND (1,010) et TX1 (1,115).
**Signalé, routage d'origine, non corrigé** : DIR `93e92557` entre dans U2.2 avec 0,235 mm de décalage ; écart via GND `12e8fd7f` – PEND+ `f81e6377` de 0,296 mm (conforme parce que la règle U12 de 0,25 s'applique à toute la piste ; il date du passage des vias de 0,6 à 0,7 mm le 16.12).

## 2. Inventaire avant (FAITS, `angles_pistes.py`, inchangé : le PCB du projet n'a pas changé)

| Mesure | PCB actuel | PCB d'origine |
|---|---|---|
| segments | 243 | 234 |
| hors 45° | **23 (53,5 mm)** | 0 |
| coudes aigus | 2 | 2 (doublon GND, DIR dans U2.2) |
| coudes hors 45° | 16 | 0 |
| segments < 0,3 mm | 14 | 13 |

Détail par net, uuid et zooms : `revision_2\inventaire\` (`angles_actuel.json`, `detours_libre_actuel.txt`) et `PLAN_ROUTAGE_V2.json` (`inventaire_avant`).

## 3. Méthode des détours

`004_rv3_libre.py` : pour chaque couple de pastilles d'un net, longueur routée minimale (centre à centre, segments et vias) contre le plus court chemin octilinéaire **libre** (A* sur grille de 0,05 mm, 2 couches, obstacles gonflés des isolations du `.kicad_dru` ; nombre de vias limité à celui du chemin routé ; tolérance permissive de 0,01 mm : borne basse). Pour les rapports > 1,3, les deux trajets directs à un coude sont listés avec leurs objets bloquants.

### Tronçons avant / après (rapport L_routée / L_libre ; limite 1,3)

| Net, tronçon | Actuel | Après (`r3_it4`) | Commentaire |
|---|---|---|---|
| A J11.3 → TP4 | 18,00 / 7,99 = **2,253** | 7,944 / 7,99 = 0,994 | R17 |
| OSC1 Y1.1 → C1.1 | 13,22 / 9,21 = **1,436** | 10,00 / 9,21 = 1,086 | R20 |
| B J9.4 → U2.7 | 17,05 / 12,92 = **1,320** | 13,18 / 12,92 = 1,020 | R18 |
| A J9.3 → U2.6 | 14,18 / 13,30 = 1,066 (1,39 une fois B repris) | 9,87 / 9,72 = 1,015 | R08 |
| DIR R8.1 → U2.2 | — | 22,88 / 18,72 = 1,222 | ≤ 1,3 |
| TX1 U3.44 → U2.4 | 32,61 / 29,24 = 1,115 | inchangé | d'origine ; trajets directs bloqués : R9.1, LED_PULSE, LED_CW, D5.2, D4.1, via LED_CCW, GND `25c32295` |
| LED_PEND U3.4 → R13.1 | 30,53 / 30,30 = 1,008 | 30,53 / 30,23 = 1,010 | d'origine ; trajets directs bloqués : LED_ALARM `724addb2`, pastilles U3.1-U3.3, RX1, LED_CCW, DIR |
| BUS_12V J9.1 → J9.6 / J11.1 → J11.6 | 1,072 / 1,022 | inchangés | d'origine |
| DIR U2.2 → U2.3 | 1,672 | inchangé | artefact : liaison de 1,10 mm d'origine entre deux pastilles voisines |
| Chaînes B.Cu de via à via LED_PEND 2,19 ; TX1 2,06 | — | inchangées | mêmes boucles d'origine, preuves ci-dessus |

Couples non jugés (passent par une autre pastille du net) : A R5.2 → U2.6 / J9.3, A J11.3 → J9.3, B J11.4 → U2.7, OSC1 Y1.1 → U3.30, DIR R8.1 → U2.3, BUS_12V_F C7.1 → TP3.1.

## 4. Règles appliquées

- Directions 0, 45, 90 et 135° seulement ; virages de 45° ; aucun angle aigu.
- Aucun nouveau segment de moins de 0,5 mm (le plus court : le tronçon D6 de 0,635 mm, dans la pastille).
- Arrivée dans l'axe de la pastille (D5 et D6 corrigés).
- Mêmes couche et largeur (0,508 ; 1,27 pour BUS_12V_F). D-004-04 reste intacte avec ses 5 uuid.
- Aucun via neuf net : 11 vias recréés pour 13 retirés (44 au lieu de 46). Chaque via déplacé est posé sur l'axe d'une de ses pistes.
- Isolations : celles du `.kicad_dru` du projet ; R06 ≥ 1,0 (minimum 1,003 sur R14).
- Quartz : repris parce que la règle de longueur est violée (1,436) et pour D5 ; même nombre de vias, longueur plus courte.

## 5. Chaînes reprises (avant → après)

18 chaînes : R01–R09, R11–R18, R20 (R10 et R19 absents). Les uuid supprimés et créés sont dans `plan_mcp_r3\appels_mcp_liste.md` et dans `PLAN_ROUTAGE_V2.json` (`chaines[].del_seg_full`, `del_via_full`).

| ID | Zone | Avant | Après | Isolation min. / R06 |
|---|---|---|---|---|
| R01 | D7.1 → via GND | via `70b990d3` hors axe | via (145,0 ; 71,0), horizontale y 71,0 | 0,339 / 3,95 |
| R02 | D5.1 → via `a1a3c2f8` | `bcf87501` à 1,58° | via (144,75 ; 75,75) aligné sur D6 | RX1 B.Cu 0,346 / 2,391 |
| R03 | C4.2 → via `9e4243f7` | `2e6715b7` à 1,68° | horizontale y 69,25 | — |
| R04 | C1.2 → via `8ab14d7b` | `0e889f97` à 44,33° | via (132,45 ; 86,15) sur l'axe 45° | 0,315 / 2,86 |
| R05 | U3.29 → C3.2 | 2 segments hors 45° | verticale puis 45° | 0,317 ; U3.30 0,271 (U13 : 0,24) |
| R06 | doublon GND `ad125e02` | coude « aigu » | retiré | — |
| R07 | U2.5 → via `4c814d5b` | `52e66c3c` à 1,51° | horizontale y 81,35 | — |
| R08 | net A J9.3 → U2.6 | 9 segments (7 hors 45°), 14,18 mm, 3 vias | B.Cu : verticale depuis J9.3, 45° parallèle à la diagonale du net B ; via (154,7 ; 77,6) ; F.Cu contournant le via B par x 155,1 puis horizontale dans l'axe de U2.6 : 9,87 mm, 1 via ; `e6af9468` et le via `1a768093` retirés | via–BUS_12V 0,315 / R06 1,246 |
| R09 | via A `d28986a0` | (158,65 ; 79,25), 2 segments hors 45° | via (158,6 ; 79,2) ; une F.Cu horizontale y 79,2 | 0,315 / 2,10 |
| R11–R12 | DIR | 2 segments hors 45° ; coude aigu dans U2.2 | B.Cu y 82,3, 45°, via (154,7 ; 84,0), F.Cu y 84,0, 45°, verticale x 163,0 | 0,346 |
| R13 | TX1 | via `f89f6c28` hors axe | via (134,65 ; 82,05) sur la diagonale | D3.1 0,321 / 1,164 |
| R14–R15 | PEND+, LED_PEND | vias hors axe | sur les axes d'origine | 0,279 et 0,266 (U12 : 0,25) / 1,003 et 1,502 |
| R16 | TP3 | liaison 5,5 mm | TP3 en (172,35 ; 102,0), liaison verticale de 4,0 mm | — |
| R17 | A J11.3 → TP4 | T à 90°, retour de 2,5 mm | B.Cu (170,06 ; 72,77)→(170,06 ; 78,96)→(171,3 ; 80,2) | TP5.1 1,106 |
| R18 (D6) | B J9.4 → U2.7 | décrochement de 0,3 mm, via `55278bab` sous U2.7, 17,05 mm | départ horizontal depuis le centre de J9.4 ; diagonale ; verticale x 149,6 ; diagonale ; via (154,0 ; 78,865) sur l'axe de U2.7 ; F.Cu de 1,276 mm : 13,18 mm | J9.5 0,333 ; x 149,6 0,306 (géométrie d'origine) / R06 1,142 |
| R20 (D5) | quartz OSC1 | via 2 mm sous Y1, B.Cu qui passe sous C1.1 et revient : 13,22 mm | vias (128,263 ; 94,0) et (128,263 ; 87,0), B.Cu verticale x 128,263, F.Cu de 1,3 mm dans C1.1 : 10,00 mm | C3.2 2,915 / 1,350 |

**Quartz (HYPOTHÈSE)** : Y1.1 → U3.30 passe de 16,47 à 14,16 mm ; OSC2 reste à 19,40 mm. L'écart de symétrie passe de 2,9 à 5,2 mm, sans effet pratique pour un quartz de quelques MHz ; rétablir la symétrie demanderait de reprendre OSC2 (hors correction minimale). Question pour Nathanaël.
**Terminaison R5 (HYPOTHÈSE)** : le chemin devient J9 → U2 → J11 → TP4 → R5 (R5.2 → U2.6 : 25,49 → 30,79 mm), la terminaison est en bout de bus, topologie RS485 normale. À valider.

### Segments de moins de 0,5 mm après simulation : 16, tous d'origine (`revision_3\courts_r3_it4.json`)

| Classe | Nombre | Segments |
|---|---|---|
| dans la pastille | 5 | `88bcad20`, `f2d48416`, `b1b7d818`, `8adbffb2`, `a1f06a13` |
| arrivée sur pastille | 6 | `f57cca4b` (J11.6), `41d656c6` (D2.1), `65761468` (U5.1), `4fa8b268` (C3.1), `94ee0aaa` (C6.1), `d6d37b17` (R7.1) |
| arrivée sur via GND | 2 | `0c15a876`, `811a5f14` |
| entre deux coudes | 3 | `d2c3b694` LED_ALARM (0,35 mm de la pastille fine U3.5, exception), `5f0133da` VDD (sous U3, invisible, d'origine), `20dc8720` DB0 (0,40 sous J1, couvert par D-004-04) |

Aucun n'est créé par le plan.

## 6. Borniers : fonction et libellé de chaque borne

FAITS (schéma, audit, note du schéma) et vérification contre les pastilles par la relecture 2 :
- **J2 « SORTIE 5V »** : sortie du 5 V de la carte vers le CL86T. J2.1 = VDD (+5V), J2.2 = GND. Bloc « ALIM ».
- **J3 « COMMANDE »** : vers le driver CL86T. J3.1 = PULSE- (carré) = « PUL- », J3.2 = DIRECTION = « DIR- ».
- **J4 « RETOURS »** : retours du driver vers le PIC. J4.1 = ALARM+ (carré) = « ALM+ », J4.2 = PEND+.
- **J10 « ENTREE 5V EXT »** : J10.1 = GND, J10.2 = 5V EXT (vers F1). Le câble vient du Weidmüller du kart : « DU WEIDMULLER KART », « PIN1=GND  PIN8=+5V » (note du schéma).

Textes (F.SilkS, `add_board_text`) :

| ID | Texte | Position | Taille | Rôle |
|---|---|---|---|---|
| T01 | DRIVER CL86T | (183,6 ; 67,6) | 1,2 / 0,2 | en-tête du peigne |
| T02 | RETOURS | (183,15 ; 70,2) | 1,2 / 0,2 | J4 |
| T03 | COMMANDE | (183,7 ; 81,9) | 1,1 / 0,2 | J3 (à 1,2 le texte mord sur le peigne : 0,12 < 0,15) |
| T04 | SORTIE 5V | (183,65 ; 93,2) | 1,2 / 0,2 | J2 |
| T05 | ENTREE 5V EXT | (112,0 ; 91,35) | 1,2 / 0,2 | J10 |
| T06 | DU WEIDMULLER KART | (112,0 ; 93,05) | 1,0 / 0,15 | J10, d'où vient le câble |
| T09 | PIN1=GND  PIN8=+5V | (112,0 ; 94,65) | 1,0 / 0,15 | broches du Weidmüller |

**Peigne de sérigraphie** (lot L10, `import_svg_logo` de `plan_mcp_r3\cadre_borniers.svg` puis `reload_board`) : 5 polygones pleins F.SilkS (barre verticale x 178,7, y 68,95 à 104,05 ; traits horizontaux en y 69,0 / 79,95 / 91,65 / 104,0, de x 178,65 à 188,15), contour 0,15. Chaque bornier est encadré ; l'en-tête DRIVER CL86T coiffe les trois blocs ; la barre sépare « 12V » (TP3) de « +5V » de J2.

**Lot conditionnel L11** (HYPOTHÈSE : câblage anode commune du CL86T, à confirmer par Nathanaël) : ALM- (183,15 ; 97,275) et PEND- (183,15 ; 98,925), 1,0/0,15 ; PUL+ DIR+ (183,45 ; 102,875) ; GND (`a3643244` F.Cu, `b320d5e8` F.SilkS) y 95,30 ; +5V (`b35dfc31` F.Cu, `e22da2b6` F.SilkS) y 100,90, x 183,15, tailles inchangées 1,5/0,3.

## 7. Sérigraphie

- M01 « Tout droit ! » `c35bd8ec` → (108,0 ; 89,05) (D1). Il reste à environ 0,95 mm de « ENTREE 5V EXT » et à la même taille que son titre. RECOMMANDATION du relecteur, maintenue : l'éloigner (il y a de la place jusqu'au cadre de J1, y 83,2) pour qu'on ne le prenne pas pour une consigne de branchement ; non fait ici, car l'emplacement de ce texte est un choix de Nathanaël (question 4).
- M02 / M03 : titre d'identification `e434a957` (B.Cu) et `c85b35d0` (B.SilkS) → (174,8 ; 106,5), hors du disque de tête de vis de M3x4 (miroir conservé). La mesure `004_rv2_mesures.py` signale « 1,75 mm dans le disque » : c'est un rectangle ESTIMÉ (largeur = nombre de caractères × hauteur), trop large ; la boîte réelle (`004_rv3_textes_bbox.py`) et la relecture 2 donnent 4,5 mm, hors disque.
- BACNAT (4,75 mm de M3x4) n'est pas touché.

## 8. Points de test

Aucun TP n'est retiré : les 5 sont requis (GND, VDD, 12 V, A, B). TP3 est déplacé (R16) ; TP4 est atteint par J11.3 en B.Cu sur 7,94 mm (R17), puis relié à R5.2 par la F.Cu de 2,5 mm ; TP5 garde sa liaison de 3,3 mm. L'étiquette « B » de TP5 est déplacée (D3).

## 9. Simulation sur copie (FAITS, `simulation\r3_it4\`)

| Contrôle | Résultat |
|---|---|
| angles_pistes | **234 segments ; 0 hors 45° (0 mm), 0 coude aigu, 0 coude hors 45°** ; 9 < 0,3 mm et 16 < 0,5 mm, tous d'origine et justifiés au § 5 |
| drc_copie (dru du projet ; canari OUI 44/44) | **0 erreur, 0 non connecté, parité 0** ; 29 avertissements, les mêmes qu'avant (`004_drc_compare` : 0 seulement avant, 0 seulement après, 0 changé) : 9 `silk_over_copper` (F1, F2, D2, bibliothèque) et 20 `silk_overlap` (contours des LED), connus |
| audit_JLC (canari 44/44) | 0 erreur cuivre / perçage ; mêmes 29 avertissements de sérigraphie |
| netcompare | 0 différence (52 / 52 / 165 / 58) |
| pcbcheck / pcbcheck_derog | 15 violations, 15 couvertes, **code 0, 0 non couverte** ; D-004-04 garde ses 5 uuid |
| ERC | 5 avertissements, inchangés |
| marge minimale des nouveaux segments | 0,006 mm (R18 x 149,6 contre J9.5 : 0,306, même géométrie que l'origine) |
| R06 minimum | 1,003 (R14, inchangé) |
| diff_pcb (actuel → simulé) | segments 243 → 234 (+40 −49) ; vias 46 → 44 (+11 −13) ; gr_text 29 → 39 (+10, 7 déplacés) ; gr_poly 0 → 5 ; empreintes : TP3 déplacée, 2 étiquettes de TP5 ; gouttes régénérées sur la copie |
| SHA-256 du PCB du projet avant / après chaque itération et la série de lots | identique |

Contrôle après chaque lot (`simulation\r3_lots_b\controles_par_lot.txt`, relancé le 17.12) : 0 erreur et 0 non connecté à chaque lot. Valeurs attendues d'`angles_pistes` (hors 45° / coudes aigus / coudes hors 45° / segments < 0,3 mm) et du DRC :

| Lot | angles_pistes | DRC |
|---|---|---|
| L1 | 20 / 2 / 16 / 14 | 29 |
| L2 | 16 / 1 / 15 / 13 | 29 |
| L3 | 16 / 1 / 15 / 13 | 29 |
| L4 | 10 / 1 / 8 / 11 | **30** : +1 `track_dangling` sur `e6af9468`, attendu, retiré en L5 |
| L5 | 8 / 1 / 8 / 11 | 29 |
| L6 | 6 / 0 / 6 / 10 | 29 |
| L7 | 4 / 0 / 4 / 10 | 29 |
| L8 | 0 / 0 / 0 / 10 | 29 |
| L9 à L11 | 0 / 0 / 0 / 9 | 29 |

Nombre de segments : 243 en L1, 242 en L2, 239 en L3, 237 en L4, 235 en L5 et L6, 236 en L7 et L8, 234 de L9 à L11. Le net B passe avant le net A (le premier ordre essayé en révision 2 donnait 11 erreurs de court-circuit).

Itérations de la révision 3 : r3_it1 (GND/+5V à 1,2/0,2 : refusé, 4 violations pcbcheck) ; r3_it2 (J10 à +0,6 mm : 0,73 mm seulement) ; r3_it3 ; r3_it4 retenue (0 nouvel avertissement).

NON VÉRIFIÉ : le placement réel du peigne par `import_svg_logo` (le schéma de l'outil correspond au plan ; à comparer aux coins de `cadre` à 0,01 mm) ; que `move_footprint_text` atteigne bien l'étiquette F.Cu `c68aa13a` (ordre en mémoire = ordre du fichier : HYPOTHÈSE, la réponse de l'outil indique la couche) ; la DRC réelle après le travail du MCP (les nouveaux vias n'ont pas de goutte).

## 10. Plan d'appels MCP (agent d'exécution, sous le jeton)

Liste complète et exacte (uuid réels du fichier actuel) : `plan_mcp_r3\appels_mcp_liste.md` et `appels_mcp.json`. Total **136 appels d'écriture** (129 sans L11), plus 11 `modify_trace` conditionnels (largeur 0,7 si `add_via` rend 0,6) et 1 étape à la main (M09). Lots indépendants : la carte reste connectée après chacun.

Avant L1 : aucun `.lck`, SHA du PCB `664503B6…E3D7` ; écrire dans `JETON_MCP.txt` ; sauvegarde de série `_sauvegarde_2026-12-16_avant_routage_v2\` ; `open_project`, `get_backend_state`.

| Lot | Contenu | Appels |
|---|---|---|
| L1 | R01–R03 (GND D7, D5, C4) | 10 + 2 |
| L2 | R04–R07 | 11 + 1 |
| L3 | R18 (net B, avec le tronçon D6) | 15 + 1 |
| L4 | R08 (net A) + pont provisoire F.Cu (155,1 ; 79,2)–(156,8 ; 79,2) | 20 + 1 |
| L5 | retrait du pont (uuid rendu en L4) et de `e6af9468` ; R09 ; R17 | 12 + 1 |
| L6 | R11–R12 (DIR) | 10 |
| L7 | R13 (TX1) + R16 (TP3) | 12 + 1 |
| L8 | R14–R15 | 14 + 2 |
| L9 | R20 (quartz, D5) | 12 + 2 |
| L10 | M01–M03 (`update_graphic`), T01–T06 et T09 (`add_board_text`), M08 (`move_footprint_text`), `import_svg_logo` + `reload_board` ; puis M09 à la main | 13 |
| L11 | conditionnel J2 (M04–M07, T07, T10, T08) | 7 |

Après chaque lot : `diff_pcb.py` (seulement les uuid du lot), `drc_copie.py` (0 non connecté, avertissements du tableau du § 9), `angles_pistes.py` (valeurs du § 9).
Fin : `refill_zones`, `save_board` (sans argument), `close_project(save=false)` ; `pro_board_setup.py` (`import_svg_logo` réécrit les fichiers et peut réécrire le `.kicad_pro`) ; gouttes et remplissage par `kicad-cli pcb drc --refill-zones --save-board` sur une copie puis `Copy-Item` ; contrôles finaux du § 9 ; M09 à la main si Nathanaël l'accepte, sinon laisser l'étiquette F.SilkS de TP5 telle quelle et le signaler.

## 11. Risques

- `route_trace` arrondit au nm : les extrémités doivent tomber exactement (contrôle par `track_dangling`).
- `import_svg_logo` : correspondance viewBox / `width` / position non vérifiée (comparer aux coins du plan, sinon `delete_graphic`) ; le fichier passe en LF ; le `.kicad_pro` peut être réécrit.
- M09 : l'étiquette F.SilkS `${VALUE}` de TP5 n'est pas atteignable par le MCP ; si on l'oublie, une étiquette « B » reste en F.SilkS à 171,5 à côté de celle (déplacée) du cuivre.
- Les nouveaux vias n'ont pas de goutte : régénération par kicad-cli sur copie (exception autorisée) ; sinon à la main.
- Marges serrées : R06 1,003 (R14) ; R18 0,306 contre J9.5 ; via A (154,7 ; 77,6) 0,315 contre BUS_12V ; via B (154,0 ; 78,865) 0,41 : coordonnées exactes obligatoires.
- Le nœud A (155,1 ; 79,2) a 3 branches.
- L4 donne 30 avertissements DRC (attendu, `track_dangling`) : il disparaît en L5.

## 12. Questions pour Nathanaël

1. J2 : le +5V va-t-il sur PUL+ et DIR+, et le GND sur ALM- et PEND- (anode commune) ? Si oui, faire le lot L11.
2. Terminaison R5 en bout de bus (J9 → U2 → J11 → TP4 → R5) : acceptée ?
3. Titres « RETOURS » (J4), « COMMANDE » (J3), « SORTIE 5V » (J2), « ENTREE 5V EXT » (J10) : conviennent-ils ?
4. « Tout droit ! » : l'éloigner de la zone de J10 ou le garder ?
5. Quartz : accepter l'écart de longueur OSC1 / OSC2 de 5,2 mm ?

## 13. Images (regardées)

- `images\r3_final\` : `s_J10_TXT`, `s_J2_TXT`, `sF_TP_AB`, `z_QUARTZ`, `z_J9_B`, `z_AB_U2`, `b_BORNIERS`, `b_J10`, `c_CARTE`, `004_sim_r3_vue_PCB_dessus/dessous`, `004_sim_r3_3D_dessus/dessous` (et leurs SVG sources). Regardées par moi : `s_J10_TXT`, `s_J2_TXT`, `sF_TP_AB`, `z_QUARTZ`, `z_J9_B`, `z_AB_U2`, `b_BORNIERS`, `c_CARTE` ; les vues PCB et 3D ont été regardées par le relecteur 2. Verdict : aucun angle hors 45°, aucune arrivée de travers, aucun texte collé ; libellés de borne en face de leur pastille (J4 : ALM+ au carré, PEND+ au rond ; J3 : PUL- au carré, DIR- au rond ; J2 : GND en haut, +5V en bas ; J10 : GND, 5V EXT).
- `images\r2_avant\` : `avant_AB_U2`, `avant_U2droite`, `avant_QUARTZ`, `avant_silk_borniers`, `avant_silk_J10`.
