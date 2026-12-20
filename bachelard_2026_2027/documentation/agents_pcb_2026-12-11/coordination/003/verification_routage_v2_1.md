# Vérification indépendante n° 1 du routage V2 — carte 003 (17.12.2026)

Verdict : **criteres_ok = false**. Le routage est propre et tous les contrôles automatiques passent. Mais 2 des 4 défauts de `DEFAUTS_RELECTURE_3.md` (D1 et D2) sont toujours présents dans le PCB et se corrigent par le MCP. Ce sont des écarts à corriger en reprise.

Méthode : sans MCP, lecture seule. Travail dans `COORD\003\routage_v2\verif_1\v2\` (logs, JSON, photos, zooms, sous-copies de DRC).

## FAITS — fichier contrôlé
- PCB du projet : SHA-256 `7FE987A7D1B27EEB2051D504FAD041F50DD8643FEA800EC5BAEA30D867FAD651` (1 576 084 o). Identique au début et à la fin de la vérification, et identique à celui annoncé dans `correction.md`.
- Sauvegarde `_sauvegarde_2026-12-16_avant_routage_v2` : PCB `B8BC585E…66EA`. Les 10 autres fichiers (.kicad_sch, Relais.kicad_sch, .kicad_pro, .kicad_dru, prl, tables de bibliothèques, dsn, json, rpt) sont identiques octet par octet au projet. Seul le `.kicad_pcb` diffère.
- 0 fichier `*.lck` dans le dossier de la carte 003.

## Critères
| # | Critère | Résultat | OK |
|---|---|---|---|
| 1 | `angles_pistes.py` | 442 segments ; hors 45° : **0** (0,0 mm) ; coudes aigus : **0** ; coudes hors 45° : **0**. Neufs : 22 segments, tous à 0/45/90/135° à 0,01° près et à 0,508 mm. Segments < 0,5 mm : 11, tous d'origine et non touchés par la V2. Voir ci-dessous. | OUI |
| 2 | Détours (`003_rv3_ratios.py`, 13 chaînes reprises) | Max 1,505 (DB0). DIR 1,156, CMD (U3.27) 1,136, TX1 1,101. Les 9 autres à 1,000. Une seule chaîne > 1,3 : DB0, justifiée (voir ci-dessous). | OUI |
| 3 | netcompare / ERC / DRC / JLC / pcbcheck | netcompare : 0 différence (73 composants, 73 empreintes, 252 pastilles, 86 nets). ERC : 0 erreur, 11 avertissements. DRC règles du projet (refill, parité, canari OUI 67/67) : 0 erreur, 0 non connecté, parité 0, 12 avertissements. audit_JLC : 12 avertissements, 0 cuivre/perçage, canari OUI. DRC sans refill : identique (12, 0, 0). pcbcheck : 20 violations, pcbcheck_derog : 20 couvertes, **0 non couverte**, code 0. | OUI |
| 4 | Corrections du 16.12 conservées | Voir ci-dessous. Aucune perdue. | OUI |
| 5 | Borniers | Titres et libellés exacts contre la netlist. Lisibles (1,2/0,18 et 1,2/0,2), hors pastilles et hors corps. Réserves mineures ci-dessous. | OUI (réserves) |
| 6 | Sérigraphie | **NON** : la référence Q6 touche le via GND neuf 5bc4d47a (D1). Rien sous une tête de vis. | **NON** |
| 7 | SHA, .lck, remplissage | SHA identique avant/après, 0 .lck, DRC avec et sans refill identiques. | OUI |
| 8 | Visuel | Routage propre et esthétique partout où il a été repris. Seuls défauts vus : Q6/via (D1) et JP1 sans repère (D2). | NON (D1, D2) |
| + | Défauts du relecteur n° 3 | D1 non corrigé, D2 non corrigé, N1 et N2 non appliqués (facultatifs). | **NON** |

### Détail critère 1 : segments < 0,5 mm
Aucun n'a été créé par la V2 (le plus court segment neuf mesure 0,566 mm, TX1).
- Les 5 segments VDD < 0,3 mm (548a8522 0,10 ; 661c7935 0,12 ; ec5bbf03 0,22 ; f164e607 0,02 ; f42c61a9 0,16) sont des fragments colinéaires avec un de leurs voisins : aucun n'est un coude. Ils sont d'origine et la V2 n'a pas à les toucher.
- c89f0e7f (0,495, VDD) est colinéaire avec son voisin à 45°.
- Les 5 autres (0,41 à 0,49 mm : 6a1a6c10, bc9b0fb9, d549f812, 9342625e, 6080203b) sont des amorces sur une pastille de composant (R10, R14, R13, R15, K6.8). Ils sont d'origine.

### Détail critère 2 : DB0 à 1,505
Longueur 24,978 mm pour 16,598 mm en octilinéaire. L'aller-retour d'environ 1,7 mm vers le via (126 ; 92) puis le retour vers U3.17 existait à l'origine (ratio d'origine 1,445). Il est justifié par la topologie : DB0 doit croiser /MCLR et passer entre deux diagonales (0,48 mm de passage). Sur le rendu, la chaîne est à 0/45° sans coude parasite.

### Détail critère 4 : corrections du 16.12
Le diff contre la sauvegarde `avant_routage_v2` ne montre que le périmètre de la V2 :
- segments +22/−24 ;
- vias +9/−10 ;
- gr_text +6/−6/~16 ;
- empreintes ~12 (références et TP7) ;
- gouttes (régénérées).

Rien d'autre n'a changé. Les corrections du 16.12 sont donc présentes puisqu'elles étaient déjà dans la sauvegarde.
- `.kicad_pro` identique à la sauvegarde : Board Setup conservé.
- Contour : 4 `gr_arc` R 5 + 4 `gr_line`. Bas concentrique aux trous M3. Haut tangent à 1,0 mm du centre des trous, déjà documenté comme « point de rapport » dans `correction.md` (ARR-1).
- Vias neufs : 9, tous 0,7/0,3. pcbcheck : 4 vias ≠ 0,7/0,3 = D-003-05, couverts.
- 7 TP présents (TP1 B, TP2 A, TP3 BUS_12V_F, TP4 VDD, TP5 GND, TP6 GND, TP7 PCB_ADC). TP7 est en (144,8 ; 94,0).
- JP2 présent (/TERM_B ↔ B).
- Contre la sauvegarde générale (`_sauvegardes\2026-12-16_1631_avant_corrections`) : vias +14/−15, TP ajoutés, 60 largeurs modifiées, 133 `gr_poly`, 4 `gr_arc`. Ce sont les corrections du 16.12, intactes.

## Défauts du relecteur n° 3
- **D1 (BLOQUANT) : non corrigé.**
  - La référence Q6 est en (176,37 ; 119,70), rotation 270°, 1,0/0,15. Le via GND neuf 5bc4d47a est en (176,75 ; 118,5625), cuivre Ø 0,7 jusqu'à y = 118,91. Le haut du texte est à y ≈ 118,85.
  - Mon calcul de boîte donne un contact (écart 0,00 mm). Sur le zoom `v2\zooms\z04_Q6_Q7.png`, le « 6 » touche le rond du via.
  - L'exécution n'a déplacé que 11 références (J4, J5, J2, J3, J6, J7, D8, R15, U3, R8, D1) : pas Q6.
  - Correction MCP : `move_footprint_text` de la référence Q6 vers (176,37 ; 120,10), soit au moins 0,35 mm vers le bas. Pastille la plus proche à gauche : x = 175,25. Ou passer la référence à droite comme Q7. Puis refaire le zoom et mesurer un écart ≥ 0,2 mm au via et à la pastille.
- **D2 (sérigraphie, risque d'erreur de montage) : non corrigé.**
  - JP1 n'a aucun repère de position. D'après la netlist : JP1.1 = LOC_5V (5 V externe, via F1/J10), JP1.2 = VDD, JP1.3 = BUS_5V (U5.3).
  - « BUS RS-485 » (5742789c, en (156,5 ; 95,5)) est juste au-dessus de JP1.1 : il laisse croire que la position haute 1-2 prend le bus. Or 1-2 = 5 V EXT. Rendu : `v2\zoomsF\z07_JP1_BUS.png`.
  - Correction MCP : `add_board_text` « EXT » (1,0/0,15) près de (157,0 ; 99,6) et « BUS » près de (157,0 ; 104,7), sur cuivre, hors pastille. Ou demander à Nathanaël où placer « BUS RS-485 ».
- N1 : J3 porte toujours « CARTE AILERON ». Facultatif, non faux.
- N2 : « ALIM PHARES » est centré en x = 113,0 alors que J4 est centré en x = 114,28. Facultatif, esthétique.

## Borniers (contrôlés contre `netlist.xml` exportée par kicad-cli)
| Bornier | Titre | Libellés | Netlist | OK |
|---|---|---|---|---|
| J4 | ALIM PHARES | + / − | 1 = V_IN (K4.3, K5.5), 2 = GND_IN (K4.10, K5.8) | oui |
| J5 | → PHARES | + / − | 1 = V_OUT (K4.4), 2 = GND_OUT (K4.9) | oui |
| J2 | POT. AILERON | GND / MES / 5V | 1 = GND, 2 = CMD_MES (K2.3), 3 = Net-(J2-Pin_3) | oui |
| J3 | CARTE AILERON | GND / MES / 5V | 1 = GND, 2 = CTRL_MES (K2.4), 3 = Net-(J2-Pin_3) | oui |
| J6 | BOUCLE URGENCE (titre commun à J6 et J7) | BP / BP | 1 = IN_IN (K6.3), 2 = OUT_IN (K6.10) | oui |
| J7 | BOUCLE URGENCE (titre commun à J6 et J7) | KART / KART | 1 = IN_OUT (K6.4), 2 = OUT_OUT (K6.9) | oui |
| J10 | ALIM 5V EXT. | 0V / +5V | 1 = GND, 2 = F1 puis LOC_5V | oui |

- Réponse de Nathanaël sur J6/J7 : seuls les câbles du bouton d'arrêt d'urgence, la carte se met en série dans la boucle. Le libellé BP (côté bouton) / KART (côté faisceau) est cohérent avec la netlist (K6 : communs et repos en série dans la boucle).
- Il n'y a aucune alimentation ni autre signal sur J6/J7.
- Textes de 1,2 mm, à y = 138,3 (titres) et 140,15 (libellés), au-dessus du corps du bornier (haut du corps à environ 0,3 mm du bas des libellés). Aucun texte sur une pastille (boîtes approchées).
- Réserves, non bloquantes :
  - Sur J7, « KART KART » ne laisse qu'environ 0,44 mm entre les deux mots (pas de 5,08 mm). Cela se lit presque comme un seul mot. C'est lisible, mais serré. Le texte de la bibliothèque ne permet pas de les espacer sans changer de libellé.
  - « BP » est une abréviation. Le titre « BOUCLE URGENCE » n'indique pas « bouton coup-de-poing ». La note du chef de projet proposait « ARRÊT D'URGENCE : câbles du bouton » ou « BOUCLE AU — BOUTON COUP-DE-POING » (formulations « du type », non imposées). Question Q2bis de `correction.md` à garder ouverte.
  - Le « 5V » de J2/J3 est le net isolé Net-(J2-Pin_3) (question Q1 ouverte).
  - Des pistes (et leurs dégagements) traversent les libellés « BP », « KART », « PHARES » et « BOUCLE URGENCE » sur le rendu 2D. La sérigraphie s'imprime sur le masque : lisible, mais l'image 2D est moins nette à ces endroits.

## Sérigraphie
- Calcul de boîtes (police approchée) sur les 90 textes F.SilkS (31 `gr_text` plus les références visibles) contre pastilles, vias, trous M3 (rayon 3,5 mm) et autres textes : un seul contact réel, Q6/via 5bc4d47a (D1).
- Textes de 1,0 à 1,5 mm, trait ≥ 0,15 mm.
- Textes BACNAT / V1 (F.Cu et F.SilkS) : « 003_Contrôleur… V1 » finit à environ 3,4 mm du centre de M3x2 (199,3 ; 76). C'est un texte BACNAT/V1 des cartes 001/002 déjà signalé, non modifié.
- Proximité R7 / via RX1 d'origine 0c98cd9c : environ 0,1 à 0,2 mm. R18 / via 83807c63 : environ 0,15 mm. Ces deux références n'ont pas été déplacées par la V2 et les vias sont d'origine. Remarque facultative.

## Visuel (images regardées une par une)
- `v2\photos\v1_vue_PCB_dessus.png`, `v1_vue_PCB_dessous.png`, `v1_3D_dessus.png`, `v1_3D_dessous.png` (photos_pcb.py, SHA inchangé).
- Zooms F.Cu et B.Cu séparés : `v2\zoomsF\` et `v2\zoomsB\` (z01 à z09).
- DB1 : horizontal en B, puis diagonale à 45° en F parallèle à /MCLR. Propre.
- DB0 : un pas à 45° entre deux vias, 0/45° seulement. Propre.
- CMD_REL_URGENCE : deux diagonales à 45°. Propre.
- TX1 / RX1 : pistes parallèles alignées, vias alignés en x = 137,2, petit pas à 45° de 0,566 mm sur TX1. Propre.
- TP7 : liaison courte de 2,395 mm vers le net, dégagé de R8 et D1.
- Rangée Q : vias GND à 0° de 1,1 mm. Propres, sauf la référence Q6 (D1).

## Scripts et outils utilisés
- `angles_pistes.py`, `netcompare.py`, `pcbcheck.py --rules scripts\regles_unifiees.json --card 003`, `pcbcheck_derog.py`, `drc_copie.py` (projet et audit_JLC), `diff_pcb.py` (contre la sauvegarde V2 et contre la sauvegarde générale), `003_rv3_ratios.py`, `photos_pcb.py`, `003_rv2_zoom.py`.
- Analyse géométrique propre (scratchpad) : `v1_geo.py`, `v1_coll.py`, `short.py`, `short2.py`, `nl.py`. Les boîtes de texte sont approchées (avance 0,9 × la hauteur) et à recouper sur les zooms.
- `kicad-cli sch export netlist --format kicadxml` vers `v2\netlist.xml`.

## HYPOTHÈSES
- La boîte du texte Q6 (modèle) est cohérente avec celle du relecteur n° 3 et avec le zoom : contact visible sur `z04`.

## RECOMMANDATIONS (reprise, agent d'exécution sous jeton)
1. Déplacer la référence Q6 vers (176,37 ; 120,10) ou à droite, puis zoom de contrôle (écart ≥ 0,2 mm au via et à la pastille).
2. Poser « EXT » et « BUS » à côté de JP1.1 et JP1.3 (ou décision de Nathanaël sur « BUS RS-485 »), puis zoom de contrôle.
3. Facultatif : N1 (« → CARTE AILERON »), N2 (centrer « ALIM PHARES » en x = 114,28).
4. Après ces textes : sauvegarde de série, refill et gouttes par kicad-cli sur copie, puis Copy-Item du fichier vérifié et nouvelle vérification.
