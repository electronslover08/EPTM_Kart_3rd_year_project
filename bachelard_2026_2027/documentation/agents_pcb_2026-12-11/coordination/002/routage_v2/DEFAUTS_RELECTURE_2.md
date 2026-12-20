# Défauts restants — relecture n° 2 du routage V2 de la carte 002 (verdict : A REPRENDRE)

Source : journal du workflow wf_2343f770-f5c (agent a38fcc258f66a636d), extrait le 17.12.2026 à 11:50.

## Mesures du relecteur
FAITS, mesures refaites sur la copie simulée (SHA-256 D308C90608E4DA07374070551D83393F3E4F9B6AEA6B43FB04FB3A6255F01BF0, conforme). Le PCB du projet est toujours 8C527973E1098567… et il n'y a aucun *.lck.

**Angles** (angles_pistes.py) : 439 segments ; 0 hors 45° (0,0 mm) ; 0 coude aigu ; 0 coude hors 45° ; 42 segments < 0,3 mm ; 0 arc. Les chiffres du plan sont confirmés.

**DRC** (drc_copie.py, .kicad_dru du projet, canari OUI 78/78) : 9 avertissements silk_over_copper de bibliothèque (F1 ×4, F2 ×4, D2 ×1), 0 erreur, 0 non connecté, parité 0. ERC : 7 avertissements (6 lib_symbol_mismatch, 1 multiple_net_names), 0 erreur.

**netcompare** : 0 différence (64 composants, 209 pastilles, 73 nets).

**pcbcheck** : 24 violations. **pcbcheck_derog** (derogations_v2.json) : 24 couvertes, 0 non couverte, code 0. D-002-08 = 14 TP.

**diff_pcb (actuel → simulé)** : aucun objet Edge.Cuts modifié, donc les coins arrondis sont conservés. Il y a 2 empreintes retirées (TP14, TP15), 16 modifiées, 5 gr_text ajoutés et 4 retirés (anciens titres), et les gouttes régénérées. BACNAT et V1 ne sont pas touchés. Rien de perdu de la correction du 16.12.

**Mon outil** (COORD\scripts\002_rel2_mesures.py : py_compile 0, pyflakes 0, exécuté), sur les 90 segments nouveaux :
- **Isolation minimale bord à bord** : 0,271 mm aux pastilles fines de U3 (sorties de TQFP justifiées, règle 0,24). Ensuite 0,292 à 0,346 mm, au-dessus des règles.
- **Rapport longueur / octilinéaire** : C02 1,307 (justifié : équerre d'origine), P15 1,206, C03 1,246 ; toutes les autres chaînes ≤ 1,15.
- **T arrivant à moins de 0,5 mm du bout de la piste porteuse** : 12 cas. 10 sont à 0,07 à 0,1 mm (invisibles). Les vrais cas sont (145,9 ; 87,35) à 0,25 mm (défaut D3), (130,2 ; 84,6) à 0,40 mm (X2a, justifié par l'alignement) et (146,75 ; 85,3) à 0,45 mm.
- **Coudes à 90°** : 002_rel1_analyse.py en signale 8 sur les segments nouveaux. Ce sont tous des nœuds à 3 branches (Y ou T : BUS_5V en 158,6 ; 109,6 ; VDD en 118 ; 116,1 ; A en 156,9 ; 93,5 ; DIR en 145,75 ; 93,45), pas des virages simples. C'est acceptable.
- **Pistes parallèles** : 13 paires ; LOC_5V et VDD à 0,33 mm sur 5,8 mm (y 111,2), comme à l'origine.

**Images** (toutes regardées), dans COORD\002\routage_v2\relecture_2\ :
- photos\002_rel2_vue_PCB_dessus/dessous.png et 002_rel2_3D_dessus/dessous.png ;
- zooms S01 à S10 (simulé, nouveaux segments en vert), Z01 à Z08 et Z10 (origine / actuel / simulé), H01 à H06 (nœuds), 3D_J10_F1, 3D_borniers, 3D_haut, 3D_relais_TP.

Attention : dans les zooms de 002_rel1_rendu.py, la sérigraphie est décalée d'environ 0,5 mm (artefact d'échelle du SVG). Les distances de sérigraphie sont donc prises dans les rendus kicad-cli et dans le DRC.

**Ce qui est bon** : le routage est propre (0 angle hors 45°, plus d'escaliers), la zone du quartz n'est pas touchée et les vias sous U3 sont symétriques. Les libellés des borniers correspondent au schéma :
- J4 : IN/OUT = CMD_IN/CMD_OUT, « IN entrée / OUT entrée » ;
- J5 : CTRL_IN/CTRL_OUT, « IN sortie / OUT sortie » ;
- J2 : GND / CMD_MES / 5V, « ENTREE », « Commande POT Moteur » ;
- J3 : GND / CTRL_MES / 5V, « SORTIE » ;
- J10 : 0V = GND, +5V = Net-(J10-Pin_2), note « pin 8 / pin 1 du Weidmüller ».

**Ce qui reste** : les défauts D1 à D7.

RECOMMANDATIONS :
- Corriger D1, D2 et D3 sur une nouvelle copie simulée, puis refaire DRC, silk à 0,30 et angles.
- Obtenir les réponses de Nathanaël sur D4 (TP7, TP11) et D5 (« 5V CTRL ») avant d'exécuter.
- Après le lot P-8, lire l'angle de la référence J10 dans le fichier : `move_footprint_text` en rotation absolue ou relative est NON VÉRIFIÉ.
- Le dossier parasite simulation\002_ContrÃ´leur_MOTEUR existe toujours (D10, signalé, non supprimé).

## Défauts
- D1 (bornier J3, sérigraphie, à corriger) : le titre « J3 CTRL ACCÉL. » (gr_text fac5d2b2, centre 165,29 ; 138,32, il va de 157,0 à 171,3) n'est pas au-dessus de J3. Les pastilles de J3 sont à x 150,93 / 156,01 / 161,09 (centre 156,01). Le centre du titre est décalé de +8,1 mm. Sur le rendu 3D, il commence à environ 9 mm du bord gauche du corps et dépasse le bord droit d'environ 7 mm. La cause est TP8 « MC » (151,0 ; 136,75, Ø 2,2) : le bas de sa pastille est à y 137,85, dans la ligne des titres (137,72 à 138,92). Correction proposée, NON VÉRIFIÉE (à simuler) : remonter TP8 d'environ 0,5 mm (y ≈ 136,25 ; il resterait 0,55 mm entre les pastilles de TP7 et TP8), refaire sa liaison L04 en 45°, puis centrer le titre au-dessus de J3, d'environ 149,5 à 163,8. Autre solution : retirer TP8, mais seulement si Nathanaël l'accepte (question 2 du plan).
- D2 (bornier J10, sérigraphie collée) : le titre « J10 ALIM 5V » (référence J10 en 107,225 ; 106,51 et gr_text 706d11a2 en 112,83 ; 106,51) est coincé entre le trait du corps de J10 et le porte-fusible F1. Les boîtes sont à 0,17 mm des traits et l'encre à environ 0,23 mm (chiffres du plan, risque 5). Sur le rendu 3D (relecture_2\zooms\3D_J10_F1.png), « J10 » est en partie caché dans l'ombre du bornier et le bas du texte touche le haut de F1. C'est le défaut « texte collé » que Nathanaël a refusé. À faire : trouver une place avec au moins 0,30 mm de chaque côté, ou réduire le titre à « ALIM 5V » et poser J10 ailleurs. Il faut le mesurer avec 002_rv2_silk.py --ecart 0.30.
- D3 (VDD près de R7/U1, coude écrasé, à corriger) : la nouvelle horizontale 28464ee6 (142,405 ; 87,35 → 145,9 ; 87,35) arrive en T sur la verticale 509a4dff (x 145,9, y 84,8 → 87,6) à 0,25 mm du virage à 45° (8a979eed vers le via bbe87084 en 145,5 ; 88,0). Il reste donc une droite de 0,25 mm (< 0,5) entre deux changements de direction, au milieu d'un nœud dense : T de R7.1 a006ad3a en (144,2 ; 87,35), via GND 74e4ae75 à 0,346 mm. Le classement des crochets du plan ne compte pas ce cas. À faire : arriver directement sur le via ou sur le bout de la diagonale. Par exemple, la verticale s'arrête en (145,9 ; 87,35) et la diagonale part de là vers le via. C'est à recalculer avec l'isolation de 74e4ae75.
- D4 (TP7 MP, liaison longue, décision nécessaire) : la liaison L09 CMD_MES (F.Cu 1,27) fait 14,03 mm. Elle va de TP7 (151,25 ; 133,5) en 45° jusqu'à (149,6 ; 135,15), puis suit une horizontale de 11,7 mm le long du bas de K2 jusqu'au T en (137,9 ; 135,15), sur la verticale CMD_MES qui descend à J2.2. Vue sur relecture_2\zooms\S08 et S09, c'est exactement le « contournement long et inutile » que Nathanaël a refusé. TP7 est requis (Q4 : 11 requis), donc le plan ne peut pas le retirer seul. Il faut la réponse de Nathanaël (question 1 : la vis J2.2 donne la même mesure) avant l'exécution, ou une 4e recherche dans la bande x 132 à 137, y 136 à 141 en décalant les libellés de J2. Même question pour TP11 RE1 : liaison B.Cu de 15,82 mm sous U3 (92ed8aa6 et f909b57e).
- D5 (libellé ambigu, décision nécessaire) : J2.3 et J3.3 sont sur le net Net-(J2-Pin_3). C'est un passage du 5 V du contrôleur vers la pédale, qui n'est relié à aucun 5 V de la carte. Ils sont pourtant marqués « 5V » (gr_text en 144,64 et 161,09 ; 140,13), comme le « +5V » de J10, qui est une autre entrée. On peut se tromper en câblant, ce que Nathanaël veut éviter. Il faut un libellé distinct, par exemple « 5V CTRL » en 1,0/0,15, ou « 5V→PÉD. », sans recouvrement. C'est la question 3 du plan, à trancher avant d'exécuter.
- D6 (mineur, arrivée de travers) : 49d7a0ce CTRL_OUT (F.Cu 1,27) part en 45° de l'intérieur de K4.9 (pastille 2,2 × 1,0, point 124,42 ; 131,07). La piste de 1,27 mm sort par le bord bas de la pastille, qui ne fait que 1,0 mm. Ce n'est pas une arrivée dans l'axe. À faire si la place le permet : une sortie horizontale d'au moins 0,5 mm hors de la pastille avant le 45°.
- D7 (mineur, esthétique des titres) : « J4 INV. AV/AR » (centre 112,15) est décalé de −2,1 mm par rapport à J4 (pastilles 111,74 et 116,82, centre 114,28). Il commence environ 4,7 mm à gauche du corps (rendu 3D). C'est acceptable à cause de la place prise par le titre de J5, mais il faut le signaler. Les références Jx sont en 1,0/0,15 et les titres en 1,2/0,2 : les tailles sont mélangées dans un même titre (limite du MCP, notée dans le plan).
