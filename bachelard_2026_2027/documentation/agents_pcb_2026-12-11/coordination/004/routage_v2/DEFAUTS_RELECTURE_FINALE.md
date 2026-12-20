# Défauts restants : relecture finale (n° 9) du routage V2 de la carte 004

Verdict : A REPRENDRE (2 défauts corrigibles, tous deux sur la sérigraphie / le plan d'exécution ; le routage lui-même est bon).

## Mesures refaites par le relecteur, sur la copie simulée `simulation\r3_it4\projet` (SHA-256 6A8E8C99...0EE6)
FAITS :
- `angles_pistes.py` : 234 segments, 0 hors 45 deg, 0 coude aigu, 0 coude hors 45 deg, 9 segments < 0,3 mm (d'origine).
- `drc_copie.py` (dru du projet, canari 44/44) : 0 erreur, 0 non connecté, parité 0, 29 avertissements (9 silk_over_copper, 20 silk_overlap, les mêmes qu'avant). ERC : 5 avertissements.
- `netcompare.py` : 0 différence (52 / 52 / 165 / 58).
- `pcbcheck.py --card 004` : 15 violations ; `pcbcheck_derog.py` : 15 couvertes, 0 non couverte, code 0, D-004-01 à 06 OK.
- Contre-vérification libellés / schéma (pastilles du PCB simulé) : J4.1 rect = ALARM + (« ALM+ » à y 77,5), J4.2 rond = PEND + (« PEND+ » à y 72,4) ; J3.1 rect = PULSE - (« PUL- » à y 89,5), J3.2 rond = DIRECTION (« DIR- » à y 84,4) ; J2.1 rect = VDD (« +5V »), J2.2 rond = GND (« GND ») ; J10.1 rect = GND, J10.2 rond = Net-(J10-Pin_2) vers F1 (« 5V EXT »). Tous justes. Texte de la note du schéma (« 5V alim : pin 8 ... GND : pin1 ») respecté.
- PCB du projet (664503B6...E3D7) et schéma (4731296E...4ABA) inchangés, 0 `.lck`.
Mes images (Read) dans `relecture_9\` : `photos\` (2D et 3D dessus / dessous), `zooms\` (carte avec zones), `zsz_f\` et `zsz_b\` (F.Cu seule et B.Cu seule, zones retirées sur une copie `sanszone\sz.kicad_pcb`, grille 1 mm : zones AB_U2, U3, QUARTZ, BAS, J10, GAUCHE), `zsil\` (sérigraphie à 120 px/mm : bas de J2 et TP A/B). Script ajouté : `COORD\scripts\004_rel9_sanszone.py` (pyflakes 0 message, exécuté).

Routage regardé zone par zone : aucun angle hors 45 deg, aucun escalier, aucun détour visible. Le décrochement du net A (via 154,7 ; 77,6 -> 155,1 -> 79,2 -> 154,165 ; 80,135 -> U2.6) est une suite de virages de 45 deg (SE, S, SO, O), imposée par la F.Cu de B (via 154,0 ; 78,865) : accepté. Quartz OSC1 : via 94,0 sous Y1.1, B.Cu 7 mm, via 87,0, F.Cu 1,3 mm dans C1.1, arrivée dans l'axe : acceptable (la F.Cu directe est coupée par la piste 1,27 de VDD en y 90,5). Net B autour de J9.5 (0,333 / 0,306) : géométrie d'origine, acceptée. Les boucles BUS_12V autour de J9 et J11, TX1, LED_PEND : routage d'origine, non dégradé. Corrections du 16.12 conservées (coins arrondis, vias 0,7, largeurs, dérogations).

## Défauts

### D1 (sérigraphie, bornier J2, lot L11) : regroupement ambigu des libellés ALM- / PEND- / +5V
FAIT (image `zsil\s_J2BAS.png`, positions du PCB simulé) : la pile est GND (y 95,3, 1,5/0,3), ALM- (97,275), PEND- (98,925), +5V (100,9, 1,5/0,3), PUL+ DIR+ (102,875), centres à environ 1,65 à 2,0 mm l'un de l'autre. Les pastilles sont à y 96,4 (GND, rond) et 101,5 (+5V, carré). ALM- et PEND- sont à égale distance verticale de « GND » et de « +5V » (PEND- est à 2,5 mm de la pastille GND et à 2,6 mm de la pastille +5V). On peut lire « ALM- PEND- » comme appartenant à GND ou à +5V : c'est exactement l'erreur de câblage que Nathanaël veut éviter (« on peut très facilement se tromper sans schéma »). L'hypothèse de câblage (+5V sur PUL+ DIR+, GND sur ALM- PEND-) est la seule cohérente avec J3/J4, mais le libellé doit la montrer sans équivoque.
À FAIRE (dans le lot L10/L11, `import_svg_logo` du peigne et `add_board_text` / `update_graphic` des textes) :
- ajouter au peigne un trait de séparation horizontal F.SilkS (même type que ceux de y 79,95 / 91,65), de x 178,65 à 188,15, en y 99,95, entre PEND- et +5V ;
- remonter ALM- à y 97,125 et PEND- à y 98,775 (écarts d'encre avec GND et avec le trait >= 0,6 mm) ;
- descendre +5V (textes `b35dfc31` F.Cu et `e22da2b6` F.SilkS) à y 101,15 ; PUL+ DIR+ reste à 102,875 (écart d'encre avec +5V d'environ 0,48 mm ; si l'écart tombe sous 0,45, baisser PUL+ DIR+ de 0,1 mm au plus, car le cadre du bas est à 104,0 et le bas du texte à 103,4) ;
- puis DRC (0 nouveau avertissement), `pcbcheck_derog` (D-004-06 : 5 uuid inchangés), nouvelle image à 120 px/mm.
Autre solution acceptable : tout autre arrangement qui sépare visiblement le groupe « GND + ALM- + PEND- » du groupe « +5V + PUL+ + DIR+ » (accolade, trait, espace double). Le lot reste conditionnel à la réponse de Nathanaël sur l'anode commune.

### D2 (plan d'exécution) : M08 et M09 (étiquette « B » de TP5) ne sont pas atteignables ensemble par le MCP, mais la simulation et les images montrent les deux déplacés
FAIT : dans `simulation\r3_it4`, les DEUX `fp_text user "${VALUE}"` de TP5 (F.Cu `c68aa13a` et F.SilkS `f995b331`) sont à (2,1 ; 0) relatif, soit « B » à x 169,7 sur les images. Le plan lui-même écrit que M09 (F.SilkS) est inaccessible au MCP et que M08 (F.Cu) n'est pas vérifié (schéma de `move_footprint_text` : `reference`, `field` « reference ou value », x, y, rotation, layer, visible ; ces deux textes ne sont ni Reference ni Value : HYPOTHÈSE que `field` les atteigne). Si M08 réussit seul, la carte réelle aura un « B » cuivre à 169,7 et un « B » sérigraphie resté à 171,5, deux « B » décalés de 1,8 mm, donc pire qu'avant (ils coïncidaient). L'état final photographié n'est alors pas celui qui sera obtenu.
À FAIRE : (1) avant L10, tester M08 avec un appel de lecture / un essai sur copie du schéma d'outil (ou `get_component_properties` de TP5) pour savoir quels `field` existent ; (2) rendre M08 et M09 solidaires dans le plan : les exécuter tous deux, ou aucun des deux (état d'avant, étiquette « B » à 171,5 cohérente cuivre + sérigraphie) ; (3) si seul M08 est possible, ne pas l'exécuter et inscrire le déplacement dans `A_FAIRE_A_LA_MAIN.md` avec les deux uuid et la position (169,7 ; 77,6) ; (4) dire dans le plan que les photos finales ne seront valables que si les deux textes sont déplacés.

## Facultatif (non bloquant)
- « 12V » (étiquette de TP3, F.Cu + F.SilkS) : bord droit du « V » à x 178,2, barre du peigne à 178,63 (bord gauche) : écart d'encre d'environ 0,4 mm (mesuré à 120 px/mm), et le cadre blanc du texte cuivre touche la barre. Lisible, mais plus serré que les 0,5 mm du reste. Déplacer l'étiquette de 0,15 mm à gauche relève du même obstacle que D2 (texte de l'empreinte) ; ou décaler la barre de 0,15 mm à droite (écart « P » de PUL+ : 0,47 -> 0,32 mm, pire). À laisser sauf si D2 montre que les textes d'empreinte sont modifiables.
- « Tout droit ! » (108,0 ; 89,05) : à 0,95 mm de « ENTREE 5V EXT », même taille, même couleur : il se lit comme la première ligne du bloc de J10. Le placer vers y 86,5 (cadre de J1 à 83,2, titre à 90,75 : 3 mm de chaque côté) supprimerait la confusion. Choix de Nathanaël (question 4 du plan).
- Titre B.Cu / B.SilkS « 004_Contrôleur_Direction V1 » : à environ 4,0 mm du centre du trou M3 (disque de tête Ø 7 = rayon 3,5 mm), soit 0,5 mm hors disque, et non 4,5 mm comme écrit au plan. Conforme.
- TX1 : décrochement d'origine de 0,645 mm (F.Cu y 82,05 -> 81,405 vers U2.4, 145,4 -> 146,045) : légèrement « marche d'escalier » mais conservé du routage d'origine, non touché.
- OSC1 : le via (128,263 ; 94,0) est à environ 0,15 mm du bord de Y1.1 (stub F.Cu de 0,5 mm) ; conforme au DRC.
- Questions déjà ouvertes (inchangées) : anode commune du CL86T (lot L11), terminaison R5, titres, quartz 5,2 mm d'écart.
