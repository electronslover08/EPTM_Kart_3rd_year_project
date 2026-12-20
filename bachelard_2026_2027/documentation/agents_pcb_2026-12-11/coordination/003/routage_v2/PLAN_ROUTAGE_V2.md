# Carte 003 — plan de routage v2, tour 5 (relecture 2 et réponse de Nathanaël sur J6/J7), 17.12.2026

Ce plan a été fait **sans MCP**, et aucun fichier du projet n'a été modifié.
- **PCB du projet** : SHA-256 `B8BC585E…66EA`, identique au début, à chaque simulation, à chaque zoom et à la fin. Il n'y a aucun `.lck`.
- **Schémas** : `60836D4E…` et `Relais 2E72575F…`, inchangés.
- **Plan du tour 4** : gardé dans `PLAN_ROUTAGE_V2_tour4.md`, `PLAN_ROUTAGE_V2_tour4.json` et `PLAN_MCP_V2_tour4.json`.

**Fichiers**
- Plan MCP : `PLAN_MCP_V2.json`, **109 appels**.
- Synthèse : `PLAN_ROUTAGE_V2.json`.
- Copie simulée : `simulation\tour5_projet\`.
- Contrôles et images : `simulation\tour_5\`.
- Scripts neufs dans `COORD\scripts\` : `003_rv4_plan.py`, `003_rv4_simule.ps1`, `003_rv4_zoom.py` et `003_rv4_largeur.py`. Les fichiers .py passent py_compile, pyflakes renvoie 0, et tous les scripts ont été exécutés.

## 1. Inventaire avant (FAITS, mesurés avec `angles_pistes.py`)

| | PCB actuel `B8BC585E` | PCB d'origine |
|---|---|---|
| Segments | 444 | 436 |
| Hors 45° | **15 (26,5 mm)** | 0 |
| Coudes aigus | **1** | 0 |
| Coudes hors 45° | **8** | 0 |
| < 0,3 mm | 5 | 5 |
| Vias | 68 | — |

Les 5 segments de moins de 0,3 mm sont les segments VDD d'origine. Ils ne sont pas touchés.

## 2. Réponses au relecteur

### D1 — DB1 : l'aller-retour est supprimé, avec un via de moins que la variante proposée

**Avant**, la piste fait un crochet :
- F `2ab5d0ad` puis F `0a0f7ae2` jusqu'au via `23baa32d` ;
- B `b70b1808` / `ef42b6f1` jusqu'au via `22a0a3c5` ;
- F `33ebfab8`, puis `b5bed25d`.

Le rapport de détour est de 1,311.

**Après** :
- J1.5 est une pastille traversante, elle existe donc aussi en B.Cu. La piste part en **B.Cu, en ligne droite**, de (112 ; 89,2) à (121,1 ; 89,2), sur 9,100 mm.
- **Un seul via**, en (121,1 ; 89,2).
- Puis une piste **F à 45°**, de (121,1 ; 89,2) à (123,1 ; 91,2), sur 2,828 mm, parallèle à /MCLR.
- Puis `b5bed25d`, **gardé** (piste d'origine, dans l'axe de U3.16).

**Résultat** :
- 13,128 mm, **rapport 1,000** ;
- **67 vias** au lieu de 68 ;
- angle F/B au via : 135°.

**Marges** :

| Vers | Distance | Marge |
|---|---|---|
| U3.15 | 0,435 | +0,195 |
| U3.17 | 0,437 | |
| /MCLR (piste) | 0,482 | |
| via → /MCLR | 0,386 | +0,136 |
| trou-cuivre | | +0,236 |

Aucun texte ne tombe sur un via.

**Comparaison avec la variante du relecteur** (2 vias en 116,9 et 121,2, 68 vias) :
- Elle est gardée en repli : `003_rv4_plan.py --variante-db1 relecteur`.
- Ma version a 1 via et 2 appels de moins. La marge vers U3.15 est de 0,435 au lieu de 0,365.

**Écart à la règle « même couche »** :
- 9,1 mm passent de F à B. Le tronçon B existait déjà, car DB1 doit croiser /MCLR en B.
- Le plan GND_BOT reste d'un seul tenant : je l'ai vérifié sur `003_sim_v2_t5_vue_PCB_dessous.png`, et le DRC donne 0 non connecté.

### D2 — Q4 retirée
- FAIT : le via d'origine (123,1 ; 91,2) était aussi à 0,69 mm de U3.17 (DB0).
- D1 rend la question inutile.

### D3 — CMD_REL_URGENCE vers U3.27 : variante du relecteur, appliquée
**Tracé** :
- F de (129,2 ; 97,7) à (129,2 ; 96,55) : c'est `ebb81a72`, recréé plus court ;
- F à 45° jusqu'au **via (128,575 ; 95,925)** ;
- B à 45° jusqu'au via `0ee2a5d7`.

**Résultat** :
- 4,332 mm au lieu de 4,894, rapport 1,136 ;
- aucun palier ; le segment le plus court fait 0,884 mm.

**Marges, serrées mais positives** :
- R06 vers U3.26 : 1,025 (+0,025) ;
- via → VDD : 0,280 (+0,030) ;
- piste → U3.26 : 0,271 (+0,031).

**Coude de 90° au via (justifié)** :
- C'est la topologie d'origine (via `284e9262`).
- Le chemin vers le nord est pris par VDD `df903139` / `6e2b2a02`, dont le nœud est en (129,2–130 ; 95,3–96,1).
- Un via plus haut sur x = 129,2 tomberait sur VDD. Deux coudes de 45° sont donc impossibles.

### D4 — Titre de J10
- « ALIM 5V EXT. » est centré en (117,1 ; 95,7). Largeur mesurée : de 111,34 à 122,86.
- Il est à **0,69 mm** de U3.21/22 et à 0,44 mm du contour de J10 au rendu.

### D5 — Libellés trop près des titres
- Les **14 libellés** de J4, J5, J2, J3, J6 et J7 descendent de 0,2 mm : y passe de 139,95 à 140,15, par `update_graphic`.
- Écarts mesurés au rendu (50 px/mm) : **0,46 mm** du titre au libellé, **0,38 mm** du libellé au contour du bornier. Les deux sont au-dessus du seuil de 0,3.
- RÉARM. n'est pas déplacé : c'est le libellé du bouton SW2, et sa référence est juste en dessous. 0V et +5V (J10) ne sont pas déplacés non plus.

### D6 — J6 / J7, selon la réponse de Nathanaël (« seulement les câbles qui vont au bouton d'urgence »)

**FAITS (netlist)** :

| Borne | Net | Contact |
|---|---|---|
| J6.1 | IN_IN | K6.3 |
| J6.2 | OUT_IN | K6.10 |
| J7.1 | IN_OUT | K6.4 |
| J7.2 | OUT_OUT | K6.9 |

Les contacts K6.5 et K6.8 (CMD_IN et CMD_OUT) vont au contact K7 3–4.

**Ce qu'on en déduit** :
- J7 est sur les communs de K6 : il est toujours dans la boucle.
- J6 est coupé en mode RC.
- Donc **J6 = les 2 fils du bouton coup-de-poing**, et **J7 = les 2 fils du faisceau du kart** qui allaient au bouton.
- C'est un contact sec, il n'y a pas de polarité.

**HYPOTHÈSE NON VÉRIFIÉE** (fiche technique) : NF = 3/10 et NO = 5/8. La déduction ne dépend pas de ce point.

**Sérigraphie posée** :
- Titre commun **« BOUCLE URGENCE »** (1,2 / 0,2), centré en x = 175,605, de 167,68 à 183,53.
- Libellés J6 : **BP / BP**. Libellés J7 : **KART / KART**.
- Le titre est sans accent, car un titre accentué mesure 1,857 mm de haut au lieu de 1,40 et toucherait le contour des relais.

**Q2bis pour Nathanaël** : « BP » est-il clair ? Sinon « BTN » (2,98 mm).

**Sécurité** (question de schéma, pas de routage) : en mode RC, le bouton n'est plus dans la boucle.

### D7 — TP7 déplacé (pas retiré)
- **Position** : TP7 en **(144,8 ; 94,0)**, à 0°.
- **Liaison** : F horizontale de 2,395 mm, en T sur `b72c79c5` (la sortie de U1.8).
- **Marges** : pastille +0,446, liaison +0,367.
- **Recherche** (`003_rv2_tp.py`, boîte 132–148 × 90–118) : 269 positions valides. Elles sont toutes dans cette zone, sauf (142,9 ; 106,4), qui est à 5,0 mm.

**Sérigraphie corrigée** :

| Texte | Avant | Après | Raison |
|---|---|---|---|
| Référence R8 | (144,2 ; 92,95) | (146,0 ; 91,9) | elle était sous la pastille de TP7 |
| Référence D1 | (147,0 ; 94,9) | (143,4 ; 97,6), à gauche de D1.2 | elle était sous l'étiquette DAC |
| « BUS RS-485 » | | +1,0 mm à droite | 1,18 mm de DAC au lieu de 0,2 |

- C6 n'est plus déplacé.
- Le schéma est inchangé.

## 3. Borniers : à quoi ils servent et quoi y brancher

| Bornier | Nets | Titre | Bornes | À brancher |
|---|---|---|---|---|
| J4 | V_IN, GND_IN | ALIM PHARES | + / − | l'alimentation des phares |
| J5 | V_OUT, GND_OUT | → PHARES | + / − | les phares (LED) |
| J2 | GND, CMD_MES, Net-(J2-Pin_3) | POT. AILERON | GND / MES / 5V | le potentiomètre manuel de l'aileron (Q1 ouverte sur le « 5V ») |
| J3 | GND, CTRL_MES, Net-(J2-Pin_3) | CARTE AILERON | GND / MES / 5V | l'entrée potentiomètre de la carte de l'aileron |
| J6 | IN_IN, OUT_IN | BOUCLE URGENCE (commun) | BP / BP | les 2 fils du bouton d'arrêt d'urgence |
| J7 | IN_OUT, OUT_OUT | BOUCLE URGENCE (commun) | KART / KART | les 2 fils du faisceau du kart qui allaient au bouton |
| J10 | GND, → F1 → LOC_5V | ALIM 5V EXT. | 0V / +5V | le 5 V local du kart (JP1 en 1-2) |

## 4. Chaînes : avant → après (rapport entre points fixes, `ratios.txt`)

Chaînes C01 à C05 (GND : Q5, Q2, Q6, Q7 et U3.29), C07, C08, C11 et C12 : **inchangées** par rapport au tour 4.

| Chaîne | Net | Rapport |
|---|---|---|
| C01–C05 | GND | 1,000 |
| C06 | DB0 | 1,505 (justifié) |
| C07 | TX1 | 1,101 |
| C08 | DIR | 1,156 |
| C09 | DB1 | **1,000** (était 1,311) |
| C10 | CMD (U3.27) | **1,136** (était 1,283) |
| C11 | CMD | 1,000 |
| C12 | RX1 | 1,000 |
| TP7 | PCB_ADC | 1,000 |

**Pourquoi DB0 est à 1,505** :
- On ne peut atteindre U3.17 que par l'intérieur du TQFP. Entre les diagonales /MCLR et DB1, le canal ne fait que 0,48 mm.
- R06 impose au via `e77838a2` une position x ≥ 125,9.
- Le retour F de 1,7 mm vers la pastille est donc inévitable. C'est la topologie d'origine, qui était déjà à 1,445.
- `003_rel2_analyse.py` signale ce via comme le seul aller-retour.

## 5. Simulation retenue (tour 5, copie `tour5_projet`, gouttes et remplissage par kicad-cli, code 0)

**Routage**
- **angles_pistes** : 442 segments, **0 hors 45°, 0 coude aigu, 0 coude hors 45°**. Il reste 5 segments < 0,3 mm : ce sont les VDD d'origine.
- **Objets neufs** : 22 segments et 9 vias.
  - aucun segment hors 45° ;
  - aucun segment < 0,5 mm (le plus court fait 0,566 mm : TX1) ;
  - marge minimale : +0,025 (R06 du via CMD).
- **67 vias**.

**DRC et contrôles**
- **drc_copie, règles du projet** : canari 67/67, **0 erreur, 0 non connecté, parité 0**.
  - 12 avertissements : 11 silk_over_copper de bibliothèque (F1 ×4, F2 ×4, D2, U4 ×2) et 1 lib_footprint_mismatch C7.
  - `004_drc_compare` contre le PCB actuel : **0 nouveau, 0 disparu, 0 changé**.
- **audit_JLC** : 0 cuivre/perçage, 0 non connecté.
- **ERC** : 0 erreur, 11 avertissements, inchangés.
- **netcompare** : **0** (73 / 73 / 252 / 86).
- **pcbcheck** : 20 violations. **pcbcheck_derog** : 20 couvertes, **0 non couverte**, code 0.

**Sérigraphie**
- `003_rel1_textes` : vis 0, **vias 0**.
- Il reste 2 « collés » et 4 « pastilles » : ce sont des faux positifs du script, qui compte les 8 caractères de `${VALUE}`.
  - TP4/R5 et les 4 « pastilles » existent déjà sur le PCB actuel.
  - TP7/BUS mesure 1,18 mm au rendu.

**Diff** actuel → copie après MCP :
- segments +22 / −24 ;
- vias +9 / −10 ;
- gr_text +6 / −6 / ~16 (dont 4 textes changés) ;
- footprint ~12 ;
- total : +37 / −40 / ~28.

## 6. Plan MCP (`PLAN_MCP_V2.json`, uuid réels du PCB `B8BC585E`)

**Préalables**
- 0 `.lck` ;
- jeton pris ;
- SHA-256 du PCB et des schémas vérifiés ;
- sauvegarde de série ;
- `get_backend_state`, puis `open_project`.

Le schéma n'est **pas** touché.

| Lot | n° | Contenu | Appels |
|---|---|---|---|
| L1 | 1–16 | GND de la rangée Q (C01–C04) | 16 |
| L2 | 17–35 | GND U3.29, DB0, TX1, DIR | 19 |
| L3 | 36–45 | DB1 (détail ci-dessous) | 10 |
| L4 | 46–57 | CMD (C10 + C11, détail ci-dessous) | 12 |
| L5 | 58–66 | RX1, puis TP7 (détail ci-dessous) | 9 |
| L6 | 67–78 | titres : 6 `delete_graphic`, puis 6 `add_board_text` en 1,2 / 0,2 (dont BOUCLE URGENCE et ALIM 5V EXT. en x = 117,1) | 12 |
| L7 | 79–92 | 14 `update_graphic` (y = 140,15), avec `text` BP / BP / KART / KART pour `2e9aea9f`, `00431bcd`, `6582ee4b`, `aafc3684` | 14 |
| L8 | 93–105 | 11 `move_footprint_text` (J4, J5, J2, J3, J6, J7, D8, R15, U3, **R8, D1**), puis `update_graphic` de `cdd73f1b` (ICSP) et de `5742789c` (BUS RS-485 en 156,5 ; 95,5) | 13 |
| L9 | 106–109 | `refill_zones`, `save_board`, `is_dirty`, `close_project(save=false)` | 4 |

**Détail des lots L3 à L5**
- **L3 (DB1)** :
  - `delete_trace` de 2ab5d0ad, 0a0f7ae2, b70b1808, ef42b6f1 et 33ebfab8, et des vias 22a0a3c5 et 23baa32d ;
  - `add_via` DB1 en (121,1 ; 89,2) ;
  - `route_trace` B de (112 ; 89,2) à (121,1 ; 89,2) ;
  - `route_trace` F de (121,1 ; 89,2) à (123,1 ; 91,2).
- **L4 (CMD)** :
  - C10 : `delete_trace` de ebb81a72, eb238ffd, 869b8edb et 16f21102 ; `add_via` en (128,575 ; 95,925) ; 3 `route_trace`.
  - C11 : 2 `delete_trace` et 2 `route_trace`.
- **L5 (RX1, TP7)** :
  - RX1 : comme au tour 4.
  - TP7 : `delete_trace` de ff087482 ; `move_component` TP7 en (144,8 ; 94,0), rotation 0 ; `route_trace` F PCB_ADC de (144,8 ; 94) à (142,405 ; 94).

**Total : 109 appels.**
- Il faut ajouter **au plus 9** `modify_trace(<uuid rendu>, width=0.7)` si un `add_via` rend une taille de 0,6.
- Après chaque lot : `diff_pcb --types via,segment` (ou gr_text), `drc_copie` (0 non connecté, 0 clearance de plus) et `angles_pistes`.
- Après L9 :
  - `pro_board_setup.py` (ARR-4) ;
  - gouttes et remplissage par kicad-cli sur une COPIE, puis Copy-Item ;
  - contrôle complet.

## 7. Images (toutes regardées)

**Avant** (`tour_5\avant\`) : `vue\v_U3_DB1_CMD.png`, `vue\v_TP7_haut.png`, `a_borniers_d.png`, `a_J10.png`.

**Après, sans remplissage** (`simulation\tour_5\images_vue\`) :
- v5_U3_DB1_CMD : DB1 est droit et parallèle à /MCLR, plus de crochet ;
- v5_DB1_zoom ;
- v5_DB1_B : piste B droite depuis J1.5 ;
- v5_CMD_zoom : deux diagonales, sans palier ;
- v5_TP7_R8_D1_BUS : TP7, DAC, R8, D1 et BUS sont séparés ;
- v5_borniers_g, v5_borniers_d : blocs titre/libellés aérés ;
- v5_J10.

**Après, avec remplissage** (`simulation\tour_5\images\`) : t5_carte, t5_U3, t5_TP7_R8_D1_BUS, t5_borniers_g/d, s5_borniers_g/d (sérigraphie seule).

**Photos** (`simulation\tour_5\photos\`) : `003_sim_v2_t5_{vue_PCB_dessus, vue_PCB_dessous, 3D_dessus, 3D_dessous}.png`.
- Sur la 3D, chaque bloc de bornier se lit seul : ALIM PHARES, → PHARES, POT. AILERON, CARTE AILERON et BOUCLE URGENCE (BP BP | KART KART).

## 8. Risques et hypothèses
- **H1** : on suppose que `add_board_text` pose un texte centré. À vérifier au zoom après L6.
- **H3** : la flèche « → » (U+2192) passe-t-elle par le MCP ? NON VÉRIFIÉ. Sinon, utiliser « -> » et remesurer.
- **Textes identiques** : il ne faut jamais créer deux textes identiques à la même position. Les deux « BP » et les deux « KART » sont à des x différents.
- **Jonction en T de la liaison de TP7** : elle est connectée selon le DRC de la copie. À revérifier après L5.
- **Marges serrées du via CMD** : +0,025 / +0,030.
- **Vias neufs sans goutte** : les 9 vias neufs (`free yes`) n'en auront pas (à la main, V1-04).
- **Questions ouvertes pour Nathanaël** :
  - **Q1** : le « 5V » de J2/J3 est sur le net isolé Net-(J2-Pin_3) ;
  - **Q2bis** : libellé « BP » ;
  - sécurité du mode RC (le bouton n'est plus dans la boucle).
