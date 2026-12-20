# Carte 002 - Relecture finale n° 9 du routage V2 - verdict : OK (avec réserves et questions pour Nathanaël)

Relecteur : agent Sonnet (high), sans MCP, lecture seule. Copie simulée relue : `COORD\002\routage_v2\simulation\002_Contrôleur_MOTEUR\002_Contrôleur_MOTEUR.kicad_pcb`, SHA-256 `0DA584E5A57233A9...` (identique avant/après mes mesures). Mes fichiers : `COORD\002\routage_v2\relecture_9\` (photos, zooms, drc, json). Scripts créés : `COORD\scripts\002_rv9_*.py`.

## 1. Mesures refaites par moi (FAITS)
| Contrôle | Résultat |
|---|---|
| `angles_pistes.py` | 439 segments ; **0 hors 45°, 0 coude aigu, 0 coude hors 45°**, 0 arc ; 42 segments < 0,3 mm |
| Segments < 0,5 mm hors pastille/via (mon script `002_rv9_court.py`) | 12 : 11 sont du routage d'origine (OSC1 32fd6e8a 0,424 ; OSC2 4c9afd76 0,424 et b2396438 0,100 ; 881c2b0b 0,100 ; etc.), 1 nouveau (230d260d VDD 0,4 mm, colinéaire avec c97c6462, donc pas un coude) |
| `drc_copie.py` (dru du projet, canari 78/78) | 0 erreur, 0 non connecté, parité 0 ; 9 avertissements `silk_over_copper` (F1, F2, D2, bibliothèque) ; ERC 0 erreur, 7 avertissements |
| `audit_JLC.kicad_dru` | 0 erreur, mêmes 9 avertissements |
| `netcompare.py` | 0 différence (64 composants, 209 pastilles, 73 nets) |
| `pcbcheck.py` + `pcbcheck_derog.py` | 24 violations, 24 couvertes, 0 non couverte, code 0 (D-002-08 = 14) |
| Largeurs des nouveaux segments | 0,508 ou 1,27 ; toutes déjà utilisées par le même net et la même couche dans l'état actuel (0 largeur ou couche nouvelle) |
| Rejeu du plan MCP (`002_rv9_replay.py` : PCB `base\` + 297 appels du JSON) | 439 segments et 78 vias, **identiques à la copie simulée** (0 écart, 0 uuid absent de la base) |
| Longueur des nets (origine -> simulé) | augmentations > 1 mm uniquement sur les liaisons de TP : CMD_REL_DIR_MAN_RC +16,7 (TP11), CMD_MES +14,7 (TP7), LOC_5V +5,2 (TP9), RX1 +5,0 (TP16), B +4,3 (TP5), CTRL_MES +3,5 (TP8), BUS_5V +2,3 (TP13). Aucun détour sur le routage d'origine. |

## 2. Images regardées (toutes lues)
Rendus 2D dessus/dessous et 3D dessus (`relecture_9\photos\r9_*`), rendu cuivre sans remplissage F.Cu + B.Cu + sérigraphie de toute la carte (`zooms\Z00_global.png`), 6 zones 50 px/mm simulé et origine côte à côte (`zooms\S_*.png`, `O_*.png`), 6 zones denses 65-85 px/mm (`zooms\D_A1, D_A2, D_B1, D_B2, D_C, D_D`). Rien d'anormal : aucun angle hors 45°, aucun escalier, aucun coude inutile, aucune piste qui frôle une pastille ou un via sans nécessité visible, pistes parallèles alignées (J4 : trois verticales espacées de 2,2 à 2,3 mm), arrivées sur le TQFP dans l'axe. Les zones d'origine propres (J4/J5 bas, K2, K5, U1/U2, J9/J11, F2) sont identiques à l'origine. Les corrections du 16.12 sont conservées (coins arrondis, silhouette kart EE3, textes 1,165 V / 4096 pas, TP, étiquettes).

## 3. Défauts restants que l'on pourrait corriger
**Aucun défaut visible ou mesurable bloquant.** Les points ci-dessous sont des réserves, pas des refus.

## 4. Facultatif (visible ou mesurable, de faible gravité)
1. **Étiquettes de bornes et titres posés sur du cuivre.** Mesure (`bbox` estimée 0,9 mm/caractère) : « IN » J4 sur CMD_IN, « OUT » J4 traversé par la diagonale CTRL_IN, « MES » J2 sur CMD_MES, « GND » J3 sur la diagonale CTRL_MES ; titres « INV AV/AR » (3 pistes), « CTRL SENS » (CTRL_OUT), « PÉDALE » (CMD_MES et CTRL_MES). Le cuivre est sous le vernis, donc imprimable (DRC `silk_overlap` 0), mais le contraste baisse : sur le rendu 3D, « MES 5V PÉD. » et « CTRL SENS » sont plus ternes que « GND ». Même situation qu'à l'origine, et inévitable pour « IN » / « GND » (le texte est dans l'axe de la piste qui entre dans la pastille).
2. **Titre « J10 ALIM 5V » en 1,0/0,15** (les 4 autres titres sont en 1,2/0,2) : coincé à 0,305 mm entre le corps de J10 et celui de F1 ; sur le rendu 3D il est dans l'ombre du bornier. L'angle de la référence J10 après `move_footprint_text` n'est pas vérifié (à lire dans le fichier après le lot P-8).
3. **Deux paires de sérigraphie à moins de 0,30 mm** (seuil du projet, pas une erreur DRC) : TP13 « 5VB » / TP3 « 12V » 0,279 mm (nouveau depuis le 16.12) et JP2 / « BUS RS-485 » 0,29 mm. Un décalage de 0,03 à 0,1 mm d'une des deux étiquettes suffirait.
4. **Étiquette « 5V PÉD. » de J2 à 1,4 mm de « GND » de J3** : à lire « 5V PÉD.  GND » d'un trait ; les deux borniers restent distincts.
5. **TP6 étiqueté « DAC » sur le net PCB_ADC** (valeur du symbole du schéma) : à confirmer que c'est voulu (hors routage).
6. **TP9 5VL** : liaison B.Cu 1,27 mm de 5,23 mm en ligne droite à 45° (TP requis ; juste au-dessus du seuil de 5 mm, sans détour). TP16 RX : 4,9 mm.
7. Petits défauts d'origine non touchés (ne pas corriger sans demande) : vias dans les glyphes de « R8 » et « J11 » ; pistes sous « ICSP », « C1 », « R6 » ; sortie 45° de K4.9 sur une pastille de 1,0 mm avec une piste de 1,27 mm (D6 du plan, justifié par R06).

## 5. Questions que le plan laisse à Nathanaël (décisions, pas des défauts de routage)
- **TP7 « MP » (requis)** : liaison de 14,69 mm (45° puis horizontale de 11,65 mm en 1,27 mm), TP11 « RE1 » (requis) : 15,82 mm en B.Cu sous U3. Accepter, ou retirer TP7 (la tension se mesure aussi sur la vis J2.2) ? Je confirme que le plan a cherché une meilleure position pour TP7 (5 940 essais) sans résultat ; je n'ai pas trouvé de place libre non plus (K5 et K2 à 1,8 mm l'un de l'autre, bande des titres).
- **Libellés de borniers** : J2 « PÉDALE » / J3 « CTRL ACCÉL. » (« Commande POT Moteur » dans le schéma : J2 = « ENTREE MES », J3 = « MES SORTIE », les 3 bornes GND / MES / 5V, vérifié contre les pastilles : J2.1 et J3.1 GND, J2.2 CMD_MES, J3.2 CTRL_MES, J2.3 = J3.3 = Net-(J2-Pin_3)) ; J4 « INV AV/AR » / J5 « CTRL SENS » (« Commande Avant Arrière » : J4 entrée CMD_IN/CMD_OUT, J5 sortie CTRL_IN/CTRL_OUT) ; J10 « ALIM 5V » avec « 0V » (J10.1 GND) et « +5V » (J10.2), cohérent avec la note du schéma (5 V = broche 8, GND = broche 1 du Weidmüller du contrôleur). Les positions des libellés correspondent aux pastilles (écart < 0,6 mm). Les mots « PÉDALE », « CTRL » (= contrôleur BAC-0501 ?), « INV » (inverseur) sont des déductions (NON VÉRIFIÉ) ; « 5V PÉD. » / « 5V CTRL » : la 5 V commune J2.3/J3.3 n'a aucune source sur la carte.
- TP14 et TP15 retirés (schéma + PCB) : d'accord ?

## 6. Réserve sur l'exécution
La copie simulée est une mutation de texte ; le rejeu du JSON reproduit sa géométrie, mais l'exécution réelle par le MCP (297 appels) devra relire : la taille des vias créés (0,7 attendue), l'angle de la référence J10, l'absence de doublons de texte, puis refaire le DRC, `angles_pistes.py` et `netcompare.py` sur le vrai PCB. Le dossier parasite `simulation\002_ContrÃ´leur_MOTEUR\` est toujours présent (non supprimé). Mes fichiers temporaires `relecture_9\_tmp_gr.py` et `_tmp_txt.py` sont conservés.
