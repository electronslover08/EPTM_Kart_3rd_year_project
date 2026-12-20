# Carte 004 : plan de routage v2 (« routage esthétique »), 17.12.2026

Agent plan de routage v2 de la carte 004. Aucun outil MCP n'a été appelé. J'ai lu les schémas des outils avec ToolSearch, sans les appeler. Aucun fichier du projet n'a été modifié et rien n'a été écrit dans le dossier de la carte. Tout le travail se trouve dans `COORD\004\routage_v2\`.

- PCB du projet contrôlé au début et à la fin : SHA-256 `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7`. Il est identique à celui de la photo du 16.12 et n'a pas changé depuis la coupure d'internet. Aucun `.lck`.
- Le schéma ne change pas : aucun point de test n'est retiré.

Fichiers produits :
- `PLAN_ROUTAGE_V2.json` : données complètes (avant / après, isolations, appels MCP, images).
- `plan_mcp\appels_mcp.json` et `plan_mcp\appels_mcp_liste.md` : les appels MCP.
- `simulation\it5\` : la copie simulée finale.
- `simulation\lots\` : l'état simulé après chaque lot.
- `images\` : les images avant et après.

## 1. Inventaire avant (FAITS)

Mesures faites par `angles_pistes.py`. Fichiers : `inventaire\angles_actuel_17-12.json` et `inventaire\angles_origine_17-12.json`. Les fichiers partiels du 16.12 ont été vérifiés : ils donnent le même détail.

| Mesure | PCB actuel | PCB d'origine (avant le 16.12) |
|---|---|---|
| segments | 243 | 234 |
| hors 45° | **23 (53,5 mm)** : A 8, GND 7, TX1 2, PEND+ 2, DIR 2, LED_PEND 2 | 0 |
| coudes aigus | 2 (origine : doublon GND 811a5f14/ad125e02, DIR 20c39e05/3a7bc704 dans U2.2) | 2 |
| coudes hors 45° | 16 | 0 |
| segments < 0,3 mm | 14 | 13 |

Le script `004_rv2_inventaire.py` compte les écarts entre les deux PCB :
- segments : 46 nouveaux, 37 retirés ;
- vias : 15 ajoutés, 14 retirés ;
- 47 chaînes contiennent un segment nouveau ou signalé (fichier `inventaire\inventaire_chaines.json`).

Origine des défauts : ce sont les vias « glissés » de 0,05 à 0,27 mm pour R06 et l'isolation des vias 0,7 (A08), ainsi que les décalages A10. Chaque via déplacé hors de l'axe de ses pistes a laissé des segments à 0,5–6,7°. S'y ajoute le détour du net B laissé par le départ de R5 (rapport 1,594).

## 2. Règles appliquées

- Directions des segments : 0, 45, 90 ou 135° seulement.
- Virages de 45° ; aucun angle aigu.
- Aucun nouveau segment de moins de 0,5 mm.
- Arrivée dans l'axe de la pastille.
- Couche et largeur conservées (0,508, et 1,27 pour BUS_12V_F).
- Pas de via neuf. Les 7 vias concernés sont recréés : 4 déplacés **sur l'axe** d'une de leurs pistes, 3 à la même place que l'actuel.
- Isolations selon le `.kicad_dru` du projet : U01 0,30 ; U12 0,25 (piste qui touche le courtyard de U3) ; U13 0,24 (pastilles de U3). Également R06 ≥ 1,0, trou–cuivre ≥ 0,35 et cuivre ≥ 0,5 mm du bord.
- Rapport longueur / plus court chemin octilinéaire ≤ 1,3.
- Le quartz n'est pas touché : aucun de ses segments ne viole les règles.

## 3. Chaînes reprises (avant → après)

Il y a 16 interventions : 15 sur le cuivre, plus TP3.
- 36 segments retirés et 34 créés (2 segments en moins au total).
- 7 vias retirés et 7 créés.

Les coordonnées sont en mm. Les isolations sont mesurées sur la copie simulée (`simulation\it5\mesures.json`).

| ID | Zone | Avant | Après | Isolation min. / R06 |
|---|---|---|---|---|
| R01 | D7.1 → via GND | via 70b990d3 (144,85 ; 71,05) ; d92943d4 à 1,54° | via (145,0 ; 71,0) sur l'axe y 71,0 de D7.1 ; horizontale (142,988 → 145,0 ; 71,0) | via–ALARM+ 0,339 (≥ 0,30) |
| R02 | D5.1 → via a1a3c2f8 | bcf87501 à 1,58° | horizontale y 75,75, via inchangé. y 75,8 est impossible : RX1 B.Cu passe à 0,296. Écart de 0,05 avec le centre de la pastille (pastille haute de 1,75) | — |
| R03 | C4.2 → via 9e4243f7 | 2e6715b7 à 1,68° | horizontale y 69,25, via inchangé. y 69,2 est impossible sur tout l'axe : LED_PEND B.Cu y 68,3 | — |
| R04 | C1.2 → via 8ab14d7b | 0e889f97 à 44,33° | via (132,45 ; 86,15) **sur l'axe 45° d'origine** x+y = 218,6 | via–OSC2 0,315 |
| R05 | U3.29 → C3.2 | b1f463cc 2,49°, 22689ed7 0,64° | verticale (125,8 ; 84,9 → 87,8) puis 45° vers (126,3 ; 88,3) | 0,317 (VDD 4fa8b268) ; U3.30 0,271 (U13 0,24) |
| R06 | GND sous U3 | doublon ad125e02 = 811a5f14 (coude « aigu » de 0°) | doublon retiré | — |
| R07 | U2.5 → via 4c814d5b | 52e66c3c à 1,51° | horizontale y 81,35, via inchangé. y 81,405 est impossible : DIR B.Cu passe à 0,291 | — |
| R08 | net A autour de U2 | 9 segments, dont 7 hors 45° et 2 de moins de 0,3 mm ; via 6e0ba236 (151,15 ; 80,4) | via (151,4 ; 80,135) sur l'axe de U2.6 ; F.Cu horizontale vers U2.6 ; B.Cu : verticale x 148,65, puis 45°, puis 45° et horizontale y 81,3 jusqu'au via 1a768093 ; F.Cu : horizontale y 74,65 puis 45° jusqu'au centre de J9.3. Le via 72e3d98e reste en place | via–VDD 0,3125 ; R06 1,166 ; rapports 1,000 |
| R09 | via A d28986a0 | (158,65 ; 79,25), 2 segments hors 45° | via (158,6 ; 79,2) **sur l'axe** y 79,2 des 2 pistes | via–RX1 0,315 ; R06 2,10 |
| R10 | net B, via 55278bab → U2.7 | montée, retour et crochet de 0,42 : rapport 1,594 | verticale 0,7, puis 45° (0,898), puis horizontale 1,141 vers le centre de U2.7 : rapport 1,176. Le trajet à 2 segments est impossible : U2.6 serait à 0,251 | ≥ 0,746 |
| R11 | DIR, via 5ef256bc | 48af6416 0,87°, 31a02c65 3,58° | B.Cu : coin en (153,0 ; 82,3) puis 45° jusqu'au via, qui reste en place ; F.Cu : horizontale y 84,0, puis 45°, puis arrivée verticale sur R8.1 (rapport 1,077) | 0,346 |
| R12 | DIR U2.2/U2.3 | coude aigu de 45° dans U2.2 (20c39e05) | 20c39e05 retiré ; les deux autres pistes restent sur la pastille | — |
| R13 | TX1 | via f89f6c28 (134,6 ; 82,05) ; c28e19ba 1,01° ; b3eb0195 2,73° | via (134,65 ; 82,05) **sur la diagonale d'origine** ; F.Cu horizontale y 82,05, puis 45°, puis horizontale y 81,405 vers U2.4 | D3.1 0,321 ; via 0,598 ; R06 1,164 |
| R14 | PEND+, via ce3de840 | (123,05 ; 75,3), 2 segments hors 45° | via (123,05 ; 75,25) **sur l'axe F.Cu d'origine** x−y = 47,8 ; B.Cu : coin (125,8 ; 72,5), horizontale 86ab3eae refaite à la même place | 0,279 (U12 0,25) ; **R06 1,003** (U3.8) |
| R15 | LED_PEND, via 3ad0e870 | (125,45 ; 75,8), 2 segments hors 45° | via (125,45 ; 75,75) **sur la diagonale d'origine** x+y = 201,2 (F.Cu et B.Cu) | 0,266 (U12 0,25) ; R06 1,502 |
| R16 | TP3 (12 V après F2) | (176,5 ; 87,0) ; liaison 5,5 mm ; étiquette « 12V » entre « DIR- » et « PUL- » du bornier J3 | TP3 en (172,35 ; 102,0) ; liaison verticale de 4,0 mm (1,27) dans l'axe de D2.1 | courtyards : 0,05 mm du courtyard de C7, 0,15 mm de celui de D2 |

Toutes les chaînes créées ont un rapport longueur / chemin octilinéaire de 1,000, sauf R10 (1,176) et R11-F.Cu (1,077).

Deux détours d'**origine**, non repris (HYPOTHÈSE : ils sont imposés par les croisements B.Cu) :
- LED_PEND B.Cu, rapport 2,19 : il contourne les horizontales PEND+ (y 72,5) et ALARM+ (y 70,2).
- TX1 B.Cu, rapport 2,06 : il contourne les vias LED_CCW et DIR (y 75,3).
Les reprendre demanderait de re-router plusieurs nets d'origine. Recommandation : ne les reprendre que si Nathanaël le demande.

## 4. Borniers (étiquetage) — fonctions tirées du schéma

FAITS du schéma :
- J2 se trouve sous le texte « ALIM », dans le bloc « Connexions au driver ».
- J3 se trouve sous « Gestion Moteur ».
- J4 se trouve sous « Entrée Données ».
- J10 est près de la note « 5V alim : pin 8 weidmuller du controlleur sur le kart / GND : pin1 ».

Nets du PCB :

| Bornier | Broche 1 | Broche 2 |
|---|---|---|
| J2 | VDD | GND |
| J3 | PULSE - | DIRECTION |
| J4 | ALARM + | PEND + |
| J10 | GND | 5V EXT (LOC_5V) |

Les libellés de broche existants (cuivre et sérigraphie, h 1,5) sont conservés. Textes ajoutés, tous en F.SilkS avec `add_board_text` :

| Texte | Position | Taille | Rôle |
|---|---|---|---|
| DRIVER CL86T | (183,6 ; 67,9) | 1,2 / 0,2 | titre commun de J4, J3 et J2 |
| SORTIES | (183,15 ; 70,0) | 1,2 / 0,2 | titre de J4 (ALM+ et PEND+ du driver) |
| COMMANDE | (183,15 ; 81,9) | 1,2 / 0,2 | titre de J3 (PUL- et DIR-) |
| ALIM 5V | (183,15 ; 93,6) | 1,2 / 0,2 | titre de J2 |
| ALIM 5V EXT | (115,55 ; 93,3) | 1,2 / 0,2 | titre de J10 |
| WEID. p1=GND p8=+5V | (113,0 ; 95,1) | 1,0 / 0,15 | J10 : broches du Weidmüller du kart (note du schéma) |

**Lot conditionnel L9 (HYPOTHÈSE, à confirmer par Nathanaël)** :
- « ALM- PEND- » sous GND de J2, en (183,3 ; 98,3).
- « PUL+ DIR+ » sous +5V de J2, en (183,15 ; 103,1).
- Le champ « J2 » est remonté en (187,64 ; 95,2) pour laisser la place à « ALM- PEND- ».

Source de cette hypothèse :
- le manuel du CL86T, p. 9, figure 3 « Common-anode » : le +5V du contrôleur va sur PUL+ et DIR+ ;
- les résistances de tirage R3/R4 de 10 k sur ALARM+ et PEND+, qui supposent ALM- et PEND- reliés à GND.

Les lettres « EXT » et « BUS » de JP1 restent inchangées.

## 5. Sérigraphie

- E3 « Tout droit ! » (c35bd8ec) passe de (108,0 ; 94,6) à (108,0 ; 89,6), pour laisser la place au titre de J10.
- Titre d'identification « 004_Contrôleur_Direction V1 » (e434a957 B.Cu et son jumeau c85b35d0 B.SilkS) : il passe de (175,4 ; 106,5) à (174,8 ; 106,5).
  - FAIT (boîte MCP de S3 : bord droit à 191,77) : le coin de la boîte était à 3,41 mm du centre de M3x4, donc dans le disque de 3,5 mm de la tête de vis.
  - Après déplacement : 3,98 mm.
  - Le miroir et la taille sont conservés (`update_graphic` ne change que la position).
- Aucun autre texte n'est dans les disques de 3,5 mm des trous M3. Le test du script n'est qu'une estimation de boîte : `004_rv2_mesures.py` signale seulement ce titre, et cette estimation surévalue la largeur.
- BACNAT n'est pas touché.

## 6. Points de test

- Aucun TP n'est retiré : les 5 TP du 004 sont REQUIS (GND, VDD, 12 V, A, B).
- TP3 est déplacé (R16).
- Liaisons des autres TP :

| TP | Liaison |
|---|---|
| TP1 | par la zone GND |
| TP2 | sur la piste VDD |
| TP4 | 2,5 mm depuis R5.2 |
| TP5 | 3,3 mm depuis la dérivation vers JP2 |

## 7. Simulation sur copie (FAITS)

Copie finale : `simulation\it5\projet\` (PCB simulé SHA `1629BE84…ED75`). Ce sont 5 itérations, it1 à it5 :
- it1 → it2 : la marge R05 passe de 0,006 à 0,017 mm ;
- it3 et it4 : positions de textes refusées par le DRC (« ALM- PEND- » sur D2.2, puis sur « J2 ») ;
- it5 : version retenue.

La mutation de texte se fait par `004_rv2_simule.py`. Les gouttes et le remplissage sont régénérés sur la copie par `kicad-cli pcb drc … --refill-zones --save-board`.

| Contrôle | Résultat |
|---|---|
| angles_pistes | **0 hors 45°, 0 coude aigu, 0 coude hors 45°** ; 241 segments ; 10 segments de moins de 0,3 mm et 18 de moins de 0,5 mm, tous d'origine (aucun nouveau segment de moins de 0,5) |
| drc_copie (dru du projet, canari OUI 46/46) | 0 erreur, 0 non connecté, parité 0, 29 avertissements. Ce sont les mêmes qu'avant, à l'uuid près (`004_drc_compare` : 0 seulement avant, 0 seulement après, 0 changé) : 9 `silk_over_copper` (F1/F2/D2, bibliothèque) et 20 `silk_overlap` (contours des LED), tous connus et à faire à la main |
| audit_JLC | 0 cuivre/perçage, 29 avertissements de sérigraphie |
| netcompare | 0 (52 / 52 / 165 / 58) |
| pcbcheck | 15 violations ; pcbcheck_derog : 15 couvertes, **0 non couverte**, code 0 (D-004-04 garde ses 5 uuid) |
| R06 | minimum 1,003 mm (via PEND+ et U3.8), contre 1,046 avant |
| marge d'isolation minimale (nouveaux objets) | 0,0166 mm (R05, 0,317 pour 0,30 requis) |
| diff_pcb (actuel → simulé) | segment 243 → 241 (+34 −36) ; via 46 → 46 (+7 −7) ; gr_text 29 → 37 (+8, ~3) ; footprint ~2 (TP3, champ de J2) ; gouttes régénérées |
| ERC | 5 avertissements, inchangés |

Le contrôle a aussi été simulé après chaque lot (`simulation\lots\controles_par_lot.txt`). Le DRC donne 29 avertissements à chaque lot, 0 non connecté et 0 nouvelle violation. Valeurs attendues de `angles_pistes` (hors 45° / aigus / hors 45° en coude / segments de moins de 0,3 mm) :

| Après le lot | Valeurs attendues |
|---|---|
| L1 | 20 / 2 / 16 / 14 |
| L2 | 16 / 1 / 15 / 13 |
| L3 | 10 / 1 / 9 / 11 |
| L4 | 8 / 1 / 8 / 11 |
| L5 | 6 / 0 / 6 / 10 |
| L6 | 4 / 0 / 4 / 10 |
| L7 à L9 | 0 / 0 / 0 / 10 |

## 8. Plan d'appels MCP (agent d'exécution, sous le jeton)

La liste complète, avec les paramètres et les uuid réels, est dans `plan_mcp\appels_mcp_liste.md` et `appels_mcp.json`. Il y a **104 appels d'écriture** (101 sans L9). Il faut y ajouter environ 15 appels de gestion :
- `get_backend_state` avant chaque lot ;
- `open_project` ;
- `refill_zones` ;
- `save_board` sans argument ;
- `is_dirty` ;
- `close_project(save=false)`.

Le schéma n'est pas modifié.

**Avant le lot L1** :
1. Vérifier qu'il n'y a aucun `.lck`.
2. Vérifier le SHA du PCB : `664503B6…E3D7`.
3. Écrire dans `JETON_MCP.txt`.
4. Faire la sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_routage_v2\`.
5. Appeler `open_project`, puis `get_backend_state` : vrai chemin, `dirty` false.

| Lot | Contenu | Appels |
|---|---|---|
| L1 | R01–R03 (GND D7, D5, C4) | 9 |
| L2 | R04–R07 (GND C1, C3, doublon, U2.5) | 12 |
| L3 | R08 (net A autour de U2) | 19 |
| L4 | R09–R10 (via A d28986a0, net B → U2.7) | 13 |
| L5 | R11–R12 (DIR) | 10 |
| L6 | R13 (TX1) | 10 |
| L7 | R14–R15 (PEND+, LED_PEND) | 16 |
| L8 | R16 (TP3) et textes : 3 `update_graphic`, 6 `add_board_text` | 12 |
| L9 | conditionnel J2 | 3 |

Chaque lot ne touche que ses propres objets, et chaque chaîne est complète à l'intérieur de son lot.

**Après chaque `add_via`** :
- noter l'uuid et la taille rendus par l'outil ;
- appeler `modify_trace(<uuid>, width 0.7)` si la taille rendue est 0,6.

**Contrôle après chaque lot** :
- `diff_pcb.py` entre la sauvegarde de série et le projet : seulement les uuid du lot ;
- `drc_copie.py` : 0 non connecté et les 29 avertissements connus ;
- `angles_pistes.py` : les valeurs du § 7.

**Fin** :
1. `refill_zones`, `save_board`, `close_project(save=false)`.
2. `pro_board_setup.py` (exception a) : le MCP réécrit le Board Setup à la 1re mutation.
3. Gouttes et remplissage sur une copie (exception b), puis `Copy-Item`.
4. Contrôles finaux du § 7.

## 9. Risques et points à surveiller

- `route_trace` arrondit au nm (déjà vu : 133,199999). Une extrémité doit tomber sur l'autre : contrôle par le DRC (`track_dangling`).
- La nomenclature de couche pour `add_board_text` (« F.SilkS ») n'est pas vérifiée. Si la réponse donne une autre couche, utiliser « F.Silkscreen ».
- Comportement de `update_graphic(position)` sur un texte miroir de face B : déjà fait le 16.12 (S3, texte et position), avec le miroir conservé. Relire `justify mirror` dans le fichier.
- `move_component` de TP3 doit déplacer ses deux étiquettes `${VALUE}` (F.Cu et F.SilkS), car elles sont relatives à l'empreinte (HYPOTHÈSE). Contrôle : DRC et `diff_pcb`.
- Marges : R06 à 1,003 (PEND+) et isolation R05 à 0,317. Tout écart de position, même de 0,01, peut créer une violation : saisir les coordonnées exactes.
- Les 7 vias recréés n'ont pas de goutte (`free yes`). Ils rejoignent les 15 déjà signalés dans `A_FAIRE_A_LA_MAIN` (V1-05).
- L'étiquette « 12V » de TP3 se trouve 2,5 mm à gauche de « +5V » de J2, à une hauteur proche (102,0 contre 101,5). L'image montre qu'elle reste attachée à TP3, mais c'est à juger par Nathanaël.
- « PUL+ DIR+ » (L9) coupe le bord de dégagement de la zone autour de la piste VDD, à y 104,2. Le texte reste lisible.

## 10. Questions pour Nathanaël

1. J2 : le +5V va-t-il bien sur PUL+ et DIR+, et le GND sur ALM- et PEND- du CL86T ? Si oui, il faut faire le lot L9.
2. Accepte-t-il les deux détours d'origine (LED_PEND B.Cu et TX1 B.Cu, § 3), ou faut-il les re-router ?

## 11. Images (regardées)

- `images\avant\` : `avantSR_carte`, `avantSR_F_U2`, `avantSR_B_U2`, `avantSR_F_U3g`, `avantSR_B_U3g`, `avantSR_F_DIR_R8`, `avantSR_F_TX1_LED`, `avantSR_B_A_droite`, `avant_Fsilk_borniers_droite`, `avant_Fsilk_J10_gauche`, `avant_Bsilk_ID_M3x4`.
- `images\apres\` : les mêmes vues (`apresSR_*`, `apres_Fsilk_*`, `apres_Bsilk_ID_M3x4`), plus `004_sim_vue_PCB_dessus/dessous` et `004_sim_3D_dessus/dessous`.
- `images\apres_it2\` et `images\apres_it4\` : itérations intermédiaires.

Les vues « SR » sont faites sur une copie sans remplissage GND, pour que les pistes soient visibles.

Scripts nouveaux dans `COORD\scripts\` (py_compile et pyflakes : 0 message, exécutés) :
- `004_rv2_lib.py`
- `004_rv2_inventaire.py`
- `004_rv2_zoom.py`
- `004_rv2_region.py`
- `004_rv2_sans_remplissage.py`
- `004_rv2_plan.py`
- `004_rv2_simule.py`
- `004_rv2_mesures.py`
- `004_rv2_plan_mcp.py`
- `004_rv2_rapport.py`
- `004_rv2_iteration.ps1`
