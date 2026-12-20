# Carte 003 — plan de routage v2, révision après relecture 1 (17.12.2026)

Agent plan, **sans MCP**. Aucun fichier du projet n'a été modifié. Le SHA-256 du PCB du projet est resté `B8BC585E…66EA` du début à la fin, contrôlé à chaque simulation et à chaque zoom. Il n'y a aucun `.lck`.

Le plan du tour 2 est gardé, sans modification, dans `PLAN_ROUTAGE_V2_tour2.md`, `PLAN_ROUTAGE_V2_tour2.json` et `PLAN_MCP_V2_tour2.json`.

**Fichiers de ce tour**
- Plan MCP : `PLAN_MCP_V2.json` (91 appels).
- Synthèse : `PLAN_ROUTAGE_V2.json`.
- Copie simulée : `simulation\tour3_projet\` (PCB `FA0B5F34…7633`).
- Contrôles : `simulation\tour_4\`. Le tour 3 a été un essai, voir le § 7.

## 1. Inventaire avant (FAITS, recalculés aujourd'hui avec `angles_pistes.py`)

| | PCB actuel `B8BC585E` | PCB d'origine `819A771B` |
|---|---|---|
| Segments | 444 | 436 |
| Hors 45° | **15 (26,5 mm)** | 0 |
| Coudes aigus | **1** | 0 |
| Coudes hors 45° | **8** | 0 |
| Segments < 0,3 mm | 5 (les 5 VDD d'origine) | 5 (les mêmes uuid) |

Le détail des chaînes C01 à C12 est dans `PLAN_ROUTAGE_V2_tour2.md` § 3. Il ne change pas, sauf pour C12 (voir D1).

## 2. Réponses au relecteur

### D1 — RX1 (C12) : corrigé
- **Avant (tour 2)** : la piste formait un crochet de 0,4 mm, avec 4 segments et 10,72 mm.
- **Après** :
  - la sortie d'origine `fadfb8e8` (134 ; 86,3)→(134,7 ; 85,6) est **gardée** ;
  - piste F de (134,7 ; 85,6) à (137,2 ; 85,6) ;
  - **via en (137,2 ; 85,6)** ;
  - piste B en ligne droite de (137,2 ; 85,6) à `0c98cd9c` (144,1 ; 85,6).
- **Résultat** : 10,39 mm, rapport 1,00, 1 seul coude (la sortie d'origine à 45°). Cela fait 2 coudes et 1 segment de moins.
- **Choix de X = 137,2**, dans la plage valide du relecteur (135,0 à 137,9). Le via est aligné verticalement sur le via TX1 (137,2 ; 87,6). Les pistes B RX1 et TX1 sont parallèles, avec 1,6 mm d'entraxe.
- **Marges** :
  - R06 U1.4 : 1,479 mm ;
  - piste F : +0,731 ;
  - piste B : +0,496 ;
  - minimum de la chaîne : +0,031, sur la sortie d'origine vers U3.2 (inchangée).
- Ma phrase du tour 2, « une ligne y = 85,6 est impossible », était **fausse** : ma recherche était limitée à 2,5 mm autour de (140 ; 85,6).
- **DRC de la copie : 0 erreur, 0 non connecté.**
- Images : `v4_RX1_TX1.png`, `v4_RX1_TX1_B.png` et vue de dessous `003_sim_v2_t4_vue_PCB_dessous.png`. Je les ai regardées : la piste est droite et les deux pistes sont parallèles.

### D2 — « C6 » collé à TP7 : corrigé
- La référence C6 passe de (140,8 ; 107,25) à **(139,5 ; 107,25)**.
- Le texte, de largeur réelle 1,72 mm, est maintenant à **1,44 mm** de la pastille TP7, contre 0,14 mm avant. Il reste juste au-dessus du « + » de C6.
- Images : `v4_TP7_C6.png` et `t4_3D_U3_C6.png`. DRC : aucun silk_overlap ni silk_over_copper de plus.

### D3 — Titres de borniers : corrigé
- Les largeurs sont maintenant **mesurées** sur un rendu kicad-cli, et non plus estimées : `003_rv3_largeur_textes.py` → `tour_3\textes\largeurs.json`. Par exemple, « ALIM PHARES » mesure 11,63 mm en 1,2.
- Tous les titres sont en **1,2 / 0,2** et centrés sur y = 138,3. Le haut est à 0,34 mm du contour des relais, le bas à 0,25 mm des libellés des bornes.
- La hiérarchie est respectée : les titres sont en 1,2 / 0,2, les libellés des bornes en 1,2 / 0,18.

| Bornier | Titre | Centre x | Étendue (mm) | Écart au titre suivant |
|---|---|---|---|---|
| J4 | ALIM PHARES | 113,0 | 107,19 – 118,81 | 3,09 |
| J5 | → PHARES | 126,4 | 121,90 – 130,90 | 3,07 |
| J2 | POT. AILERON | 139,9 | 133,97 – 145,83 | 3,48 |
| J3 | CARTE AILERON | 156,01 | 149,31 – 162,71 | 3,23 |
| J6 | URGENCE | 169,92 | 165,94 – 173,90 | 3,06 |
| J7 | → SORTIE | 181,09 | 176,96 – 185,22 | 3,06 (jusqu'à « RÉARM. ») |
| J10 | ALIM 5V EXT. | 117,6 (y 95,7) | 111,84 – 123,36 | 0,8 au-dessus de « 0V » |

- Le titre de J4 est décalé de 1,28 mm vers la gauche (il dépasse le corps de 1,9 mm côté trou M3, à 7,8 mm du centre du trou). Celui de J5 est décalé de 0,75 mm vers la droite. C'est ce qui permet d'avoir au moins 3 mm entre les titres.
- Images : `t4_borniers_g.png`, `t4_borniers_d.png`, `t4_borniers_silk.png` et `t4_3D_borniers.png`. Sur le rendu 3D, chaque bloc se lit seul.

### D4 — DB1 (C09) : forme forcée, justifiée ici ; une dérogation est proposée
- **Mesure entre points fixes** (`003_rv3_ratios.py`, avec le PCB d'origine comme référence des vias fixes) : de U3.16 au via d'origine `23baa32d`, la piste fait **4,168 mm**, pour 3,180 mm en ligne octilinéaire, soit un **rapport de 1,311**.
- Ma phrase du tour 2, « 1,00 sur les 17 chaînes », était **inexacte** : elle mesurait chaque tronçon entre des vias déjà déplacés.
- **Pourquoi la forme est forcée** :
  - DB1 doit passer en B pour croiser /MCLR `142dee77`, une diagonale F d'origine qui n'est pas touchée.
  - Sur y = 91,2, le via doit vérifier deux conditions incompatibles :
    - x ≤ 122,70, pour R06 vers U3.15 ;
    - x ≥ 122,91, pour l'isolation de 0,25 mm vers /MCLR.
  - Marges du via sur /MCLR en x = 122,4 / 122,5 / 122,6 / 122,7 : −0,359 / −0,288 / −0,218 / −0,147.
  - Les 117 positions valides trouvées par le relecteur ont toutes y < 91,2, donc toutes font l'aller-retour.
- **Via gardé en (122,5 ; 90,75)** : marge de +0,030 sur /MCLR. La position (122,55 ; 90,8) serait plus courte de 0,10 mm, mais avec une marge de seulement +0,008.
- **Q4 au chef de projet** : accorder une dérogation R06 pour U3.15 (unconnected-(U3-RB5/AN13-Pad15), broche non connectée, sans risque électrique) ?
  - Elle permettrait de remettre le via d'origine `5aea7293` en (123,1 ; 91,2), avec le tracé droit d'origine (rapport 1,00).
  - Elle n'est **pas appliquée** ici, faute de décision.

### D5 — Références posées sur un via : corrigé
- **R15** passe de (190,3 ; 114,55) à **(189,6 ; 113,8)**, à 0,5 mm du via GND `4a33cb5a`.
- **U3** passe de (122,24 ; 92,0) à **(122,6 ; 85,6)**, hors du coin haut-gauche de U3, à 1,55 mm de R1/R2.
  - Un essai en (121,5 ; 87,6) a été **rejeté** au zoom (`tour_3\images\v3_U3.png`) : le texte était collé à la pastille R1.2 et se lisait comme une référence de R1.
- `003_rel1_textes.py` : **vias 2 → 0**.

### D6 — J6 / J7 : en attente de Q2
- Les titres posés sont neutres et exacts : J6 « URGENCE », J7 « → SORTIE ». Les libellés IN / OUT sont gardés.
- Ils suivent le schéma : « IN entrée / OUT entrée » à côté de J6, « IN sortie / OUT sortie » à côté de J7.
- « URG. ENTRÉE » + « URG. SORTIE » ne tiennent pas : il faudrait 25,5 mm, et il y a 19,6 mm de place.
- Si l'hypothèse du relecteur est confirmée (J6 = organe d'urgence existant, J7 = boucle du kart ; brochage du G6S-2F NON VÉRIFIÉ), il suffira de remplacer les deux titres par `delete_graphic` + `add_board_text`, après avoir mesuré les nouvelles largeurs.
- **Q1** reste ouverte : le « 5V » de J2.3 / J3.3 est sur le net isolé Net-(J2-Pin_3). Ce n'est pas le 5 V de la carte.

## 3. Borniers : à quoi ils servent et quoi y brancher

| Bornier | Broches (net) | Titre | Bornes | À brancher |
|---|---|---|---|---|
| J4 | V_IN, GND_IN | ALIM PHARES | + / − | l'alimentation des phares (K4/K5 commutent + et − vers J5) |
| J5 | V_OUT, GND_OUT | → PHARES | + / − | les phares (LED) |
| J2 | GND, CMD_MES, Net-(J2-Pin_3) | POT. AILERON | GND / MES / 5V | le potentiomètre manuel de l'aileron (5V : Q1) |
| J3 | GND, CTRL_MES, Net-(J2-Pin_3) | CARTE AILERON | GND / MES / 5V | l'entrée pot de la carte de l'aileron (K2 : pot ou DAC) |
| J6 | IN_IN, OUT_IN | URGENCE | IN / OUT | la boucle d'urgence qui arrive (Q2) |
| J7 | IN_OUT, OUT_OUT | → SORTIE | IN / OUT | la suite de la boucle d'urgence (Q2) |
| J10 | GND, → F1 → LOC_5V | ALIM 5V EXT. | 0V / +5V | le 5 V local du kart (JP1 en 1-2) |

## 4. Points de test
- **Aucun TP retiré.** Le schéma est inchangé.
- **TP7** (DAC, optionnel) passe de (144,0 ; 106,0) à (142,9 ; 106,4). Sa liaison B passe de 6,1 à **5,0 mm**.
- La référence C6 est déplacée pour ce TP (D2).
- TP1 à TP6 ne changent pas.

## 5. Détours mesurés entre points fixes (`simulation\tour_4\ratios.json`, 13 chaînes)
- **Rapport 1,00** : RX1, GND ×5, CMD_REL_URGENCE (5a86f14d→0ee2a5d7), PCB_ADC.
- **TX1** : 1,101. **DIR** : 1,156. **CMD_REL_URGENCE** (U3.27→0ee2a5d7) : 1,283.
- **DB1** : 1,311, justifié au § D4.
- **DB0** (J1.4→U3.17) : 1,505, justifié.
  - C'est la topologie **d'origine** (1,445 à l'origine, sur 23,98 mm) : DB0 doit croiser DB1 et /MCLR pour passer de J1 à U3.17, entre U3.16 et U3.18.
  - Les +1,0 mm viennent des vias A02 du 16.12 (`777d9224`, `e77838a2`). Ce plan, lui, ne fait que remettre le tronçon B à 45° (C06).

## 6. Simulation retenue (tour 4, sur la copie ; gouttes et remplissage par `kicad-cli pcb drc --refill-zones --save-board`, code 0)

**Routage**
- **angles_pistes** : 446 segments, **0 hors 45°, 0 coude aigu, 0 coude hors 45°**.
- Il reste 5 segments < 0,3 mm. Ce sont les 5 VDD **d'origine** (`548a8522`, `661c7935`, `ec5bbf03`, `f164e607`, `f42c61a9`), non touchés.
- **Objets neufs** (`003_rv2_valide.py`) :
  - segment le plus court : 0,50 mm (C10, B, entre un via et un coude) ;
  - segments TX1 de 0,566 mm ;
  - marge minimale : +0,031 mm, sur des sorties existantes vers U3.

**DRC et contrôles**
- **drc_copie (règles du projet)** :
  - canari OUI 68/68 ;
  - **0 erreur, 0 non connecté, parité 0** ;
  - 12 avertissements, avec `004_drc_compare.py` contre le PCB actuel : **0 seulement après, 0 description changée**. Ce sont 11 silk_over_copper de bibliothèque (F1 ×4, F2 ×4, D2, U4 ×2) et 1 lib_footprint_mismatch C7.
- **audit_JLC** : les mêmes 12 avertissements, **0 cuivre/perçage**, 0 non connecté.
- **ERC** : 0 erreur, 11 avertissements, inchangés.
- **netcompare** : **0** (73 / 73 / 252 / 86).
- **pcbcheck** : 20 violations. **pcbcheck_derog** : 20 couvertes, **0 non couverte**, code 0.
- R06 : minimum 1,05 mm ; 68 vias.

**Sérigraphie** (`003_rel1_textes.py`)
- vis 0 ;
- **vias 0** (2 sur le PCB actuel) ;
- il reste 1 « collé » et 4 « pastilles » sur les `${VALUE}` de TP4, TP5 et TP7. Ce sont des **faux positifs, déjà présents dans l'actuel** : le script compte les 8 caractères de « ${VALUE} » au lieu des 3 caractères du vrai texte (« VDD », « DAC », « GND »). Le zoom de TP7 confirme qu'il n'y a pas de recouvrement.

**Diff** actuel → copie après MCP (`diff_pcb.py`) :
- +39 ajouts, −36 retraits, ~12 modifiés ;
- en détail : segments +24 −22, vias +8 −8, gr_text +7 −6 ~1, footprint ~11 (10 champs Reference + position de TP7).

## 7. Itérations
- **Tour 3** : j'ai rejeté la référence U3 en (121,5 ; 87,6), collée à R1. Le titre J10 est remonté de 96,0 à 95,7, car il était à 0,5 mm de « 0V ». La référence R15 est passée de x = 189,9 à 189,6 pour s'écarter du via.
- **Tour 4** : retenu.

## 8. Plan MCP (`PLAN_MCP_V2.json`, uuid réels du PCB `B8BC585E`)

**Préalables**
- 0 `.lck` ;
- jeton pris ;
- SHA-256 vérifié ;
- sauvegarde de série ;
- copie de `_drc_violations.json` ;
- `get_backend_state`, puis `open_project`.

| Lot | Contenu | Appels | Contrôle après le lot |
|---|---|---|---|
| L1 | GND de la rangée Q (C01–C04) | 16 | `diff_pcb --types via,segment` ; `size` 0,7 dans chaque réponse `add_via` ; drc_copie : 0 non connecté |
| L2 | GND U3.29, DB0, TX1, DIR | 19 | idem + angles_pistes |
| L3 | DB1, CMD_REL_URGENCE ×2 | 19 | idem |
| L4 | **RX1 (nouveau)** : n° 55–57 `delete_trace` de cbe6a119, 1c72f9f2 et e5dd7773 (**fadfb8e8 est gardé**) ; 58 `add_via` RX1 (137,2 ; 85,6) ; 59 F (134,7 ; 85,6)→(137,2 ; 85,6) ; 60 B (137,2 ; 85,6)→(144,1 ; 85,6). Puis TP7 (61–63) | 9 | idem + netcompare 0 |
| L5 | 6 `delete_graphic` (ENTRÉE/SORTIE) puis 7 `add_board_text` en 1,2 / 0,2 (§ D3) | 13 | `diff_pcb --types gr_text` −6 +7 ; DRC ; zoom |
| L6 | 10 `move_footprint_text` (J2–J7, D8, **C6, R15, U3**) + 1 `update_graphic` (« <- ICSP ») | 11 | footprint ~10, gr_text ~1 ; `003_rel1_textes.py` vias 0 ; zoom |
| L7 | `refill_zones`, `save_board` (sans argument), `is_dirty`, `close_project(save=false)` | 4 | — |

- **Total : 91 appels** (+2 de lecture au départ).
- Il faut ajouter au plus 8 `modify_trace(<uuid rendu>, width=0.7)` si un `add_via` rend une taille de 0,6.
- **Après L7** :
  - `pro_board_setup.py` ;
  - gouttes et remplissage par kicad-cli sur une COPIE, puis Copy-Item ;
  - contrôle complet.

## 9. Images (toutes regardées)
- **Tour 4**, dans `simulation\tour_4\images\` :
  - t4_carte, t4_borniers_g, t4_borniers_d, t4_borniers_silk ;
  - t4_3D_borniers, t4_3D_U3_C6 ;
  - t4_TP7_C6, t4_Q6_Q7_R15, t4_J10_ICSP, t4_U3, t4_DB0_DB1, t4_RX1_TX1 (et leurs versions cuivre) ;
  - v4_* (sans remplissage) : RX1_TX1, RX1_TX1_B, DB0_DB1, U3, TP7_C6, Q6_Q7_R15, rangeeQ, CMD_U3_29.
- **Photos**, dans `simulation\tour_4\photos\` : `003_sim_v2_t4_{vue_PCB_dessus, vue_PCB_dessous, 3D_dessus, 3D_dessous}.png`.
- **Tour 3** (essai) : `simulation\tour_3\images\`.

## 10. Risques et hypothèses
- **H1** : on suppose que `add_board_text` pose un texte centré, sans `justify`. À vérifier au zoom après L5.
- **H3** : la flèche « → » (U+2192) passe-t-elle par `add_board_text` ? NON VÉRIFIÉ pour le MCP ; le rendu KiCad est bon dans la copie. Sinon, utiliser « -> » en ASCII, comme dans « <- ICSP » existant, et remesurer : la largeur augmente d'environ 1 mm, donc décaler J5 vers la droite.
- **H2** : `move_footprint_text` sans rotation garde la rotation du champ. Pour U3, qui est tourné de −90°, il faut vérifier que le texte reste horizontal.
- Les écarts verticaux entre titres et libellés sont faibles (0,25 à 0,34 mm), mais sans recouvrement. On pourrait descendre les 17 libellés de 0,15 mm, mais ce n'est pas fait, pour limiter le nombre d'appels.
- Les 14 vias `(free yes)` resteront sans goutte, comme aujourd'hui (à la main, V1-04).
