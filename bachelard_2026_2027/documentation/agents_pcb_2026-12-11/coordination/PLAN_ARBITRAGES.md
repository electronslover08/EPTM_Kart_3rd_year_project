## 0. Statut et ordre d'application

- **Statut au 16.12.2026 : aucune correction appliquée.** Le serveur MCP KiCad n'était pas chargé dans cette session (il a été ajouté à Claude Code à 11:15 : `MCP_KICAD_NON_CHARGE.md`). Toutes les corrections A sont « NON CORRIGÉ — à appliquer en phase CORRECTION ».
- Ordre des cartes : **004, 003, 002, 001**, comme le conseille la consigne. Les mesures le confirment : le 004 a 10 points MAJEURS de modifications locales ; le 001 est le plus sensible (48 V, double face) et attend la décision Q1.
- Dans chaque carte : règles (`.kicad_dru`, `.kicad_pro`) → schéma (JP2, TP, valeurs) → PCB (vias, pistes, TP, textes, sérigraphie) → easter eggs → DRC final → Gerbers JLC, implantation, BOM.
- Préalables : **KiCad fermé** (le 16.12, l'audit 001 a vu le PCB 001 ré-enregistré à 13:47, zones seules, KiCad ouvert ; `005_Contrôleur_LEDS` était ouvert à 16:07) ; aucun `.lck` ; sauvegarde locale `_sauvegarde_AAAA-MM-JJ_avant_<sujet>\`. Ne pas faire écrire Claude Desktop dans la même carte en même temps.

## 1. Cohérence entre cartes (FAITS des 4 audits)

| Point | 001 | 002 | 003 | 004 | Conclusion |
|---|---|---|---|---|---|
| Brochage RJ12 bus (1/6 = 12 V, 2/5 = GND, 3 = A, 4 = B) | ✓ (VBUS, RS485_A/B) | ✓ | ✓ | ✓ | identique ; seul le nom des nets du 001 diffère |
| RJ12 programmation J1 (RESET, VDD, GND, DB0, DB1, NC) | ✓ | ✓ | ✓ | ✓ | identique |
| Terminaison | maître : R5 120 Ω permanente + polarisation R3/R4 390 Ω (A−B = +0,667 V) | JP2 SolderJumper ✓ | JP2 SolderJumper ✓ | **R5 permanente** | ajouter JP2 sur le 004, même empreinte et même symbole (`Jumper:SolderJumper_2_Open`) |
| Empreinte de TP `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` | présente | **absente** | **absente** | **absente** | copier `lib_TestPoint` du 001 dans les 3 projets (`${KIPRJMOD}`) et l'ajouter au `fp-lib-table` |
| TP « 12 V du bus » | `+12V` (TP7) | `BUS_12V_F` | `BUS_12V_F` | `BUS_12V_F` | toujours après le fusible F2 |
| Valeur du PIC | à vérifier | `PIC18F45K22-IP` ✗ | ✗ | ✗ | corriger en `PIC18F45K22-I/PT` (TQFP-44, DS40001412G p. 537) |
| Règles plus fines que JLC (trou–cuivre, trou–trou, texte, sérigraphie) | ✗ | ✗ | ✗ | ✗ (+ pas de `.kicad_dru`) | même `.kicad_dru` unifié sur les 4 cartes (§ 2) |
| Trou–cuivre minimal mesuré | 0,5485 | 0,477 | ≥ 0,35 | 0,400 (avec vias 0,7) | **0 violation à 0,35 → R11 passe à 0,35 mm** (arbitrage A8) |

## 2. Arbitrages du chef de projet

1. **`.kicad_dru` unifié** (les 4 cartes ; texte, LF, sauvegarde avant) : base `scripts\audit_UNIFIE.kicad_dru`, avec quatre changements trouvés par les audits :
   - **U04 trou–cuivre = 0,35 mm** (0 violation sur les 4 cartes) ;
   - **U12/U13 réécrites** : `intersectsCourtyard('U3')` ne filtre pas la face et exempte des pistes entières loin du TQFP (FAIT 001 et 004). Pastilles : `A.memberOfFootprint('U3')` ; pistes : `A.intersectsFrontCourtyard('U3')` (ou `Back` sur le 001 si U3 est en B.Cu) ;
   - **001** : règles J01/J02 (courtyard −1,1 mm, sérigraphie −1,0 mm) limitées aux paires J2–J8 (embases au pas de 2,54 mm, voulu) ; fichier testé : `001\audit_travail\dru\001_PROPOSE.kicad_dru` ;
   - **exception RJ12** : la piste B entre les deux rangées de broches RJ12 donne 0,256 mm sur le 004. Recommandé : réduire ces 5 segments à 0,40 mm, ce qui rend 0,30 mm (décision Q). Vérifier le même passage sur 002 et 003.
2. **`.kicad_pro`** (Board Setup, par le MCP si possible, sinon `A_FAIRE_A_LA_MAIN.md`) : `min_hole_clearance` 0,35, `min_hole_to_hole` 0,50, texte 1,0/0,15, `min_silk_clearance` 0,15, trait de sérigraphie par défaut 0,15, classe Default 0,508/0,30 et via 0,7/0,3 (sauf 001 tant que Q1 est ouverte).
3. **Largeurs du 001 (Q1)** : la recommandation reste la **dérogation** (courants ≤ 162 mA sur des pistes de 0,30 mm qui admettent 1,0 A ; JLC fabrique 0,10 mm). Si Nathanaël la refuse, l'audit 001 a chiffré l'élargissement sur place : 341/341 segments à 0,381 mm, dont 331 à 0,508.
4. **R06 (vias à < 1,0 mm d'une pastille)** : déplacer ce qui se déplace sans re-routage, et proposer une dérogation nommée pour le reste. Restent : 001 C02 (2 vias), 002 OSC1/SPI1_SCK (re-routage), 003 selon l'audit.
5. **003, vias 1,0/0,5 (A9 corrigé)** : `IN_OUT` et `CMD_MES` sont des nets de bornier ; `CMD_IN` (× 2) est la **boucle d'urgence** K6.5–K7.3. On garde les 4 vias en 1,0/0,5 (courant de la boucle non chiffré, question posée).
6. **Points de test** : jeu minimal partout. 002 : 11 points requis + 5 optionnels, que Nathanaël choisit. 003 : 7 points. 004 : 5 points. 001 : TP6 `+48V` et TP7 `+12V` (coordonnées dans `001\audit.md`).
7. **Textes** : 004 → `004_Contrôleur_Direction V1` + `BACNAT - JJ.MM.AAAA` ; date proposée : celle de la version corrigée (Q). 003 : nouveau nom après le renommage (étape 4). 001 et 002 : inchangés.
8. **Notes de schéma** : 002, gardées (refus de Nathanaël). 003, mêmes notes et « F1 : 150 mA » fausse (F1 = 250 mA) : question, car le refus du 11.12 ne visait que le 002.
9. **Sérigraphie de bibliothèque à 0,12 mm** (1 486 traits) : classe C ; option JLC « haute précision » à chiffrer, ou acceptation écrite (Q).
10. **Farnell** : ch.farnell.com a refusé l'accès automatisé (HTTP 403 et délais dépassés, 3 essais par carte). **Les 30 codes sont « NON VÉRIFIÉ »** ; seul `2793057` (D3 du 001) est classé FAUX, car il contredit le schéma et `bon_commande.xlsx` (2763057). À vérifier à la main avant la commande.

## 3. Décisions à reconsidérer (§ 6 de la consigne), classement final

| N° | Carte | Classement | Conclusion chiffrée (source : `NNN\audit.md`) |
|---|---|---|---|
| 6.1 | 003 | **MAJEUR** | Hors pilotage (bus 12 V perdu avec JP1 en 2-3, PIC en reset, carte non alimentée), K6/K7 restent au repos : **la boucle d'urgence reste fermée**, moteur autorisé. C8 ne tient qu'environ 1,0 ms. |
| 6.2 | 002 | INFO, NON VÉRIFIÉ | Manuel BAC-0501 introuvable (le PDF local est celui des BAC-0281/0282/0283). Faire un essai d'inversion roues levées avant tout essai en roulant. |
| 6.3 | 001 | INFO | Consommation estimée des 3 esclaves ≈ 233 mA sur le 12 V, soit 14,6 % de F2 T1,6 A. « 5 × 500 mA » est une somme de calibres de fusibles. |
| 6.4 | 001 | INFO, risque réel | Brochage symétrique : un câble plat serti pareil des deux côtés **permute A et B** (bus muet, sans dégât). Schéma de sertissage et test de continuité dans `001\audit.md`. RJ12 Amphenol 54601 signalé obsolète chez les distributeurs (indice web). |
| 6.5 | 004 | **MAJEUR** | Seul ALM remonte au PIC. Manuel CL86T p. 10 : une erreur de suivi met le driver en défaut, **l'arbre devient libre**, et le défaut ne s'efface qu'en coupant l'alimentation du driver. La prise d'origine « en butée » perd donc l'asservissement : essai au banc indispensable. |
| 6.6 | 003 | INFO, MAJEUR si 48 V | G6S-2F : 2 A sous 30 VDC, environ 1,25 A sous 48 V (lecture de courbe). Si la boucle est à 48 V, l'isolation IN_IN–IN_OUT de 0,55 mm est sous 0,60. |
| 6.7 | 003 | INFO | RB2 = entrée TTL, INT2 = entrée ST (DS40001412G p. 20, 134, 428). Le filtre de 10 ms suffit si le firmware utilise INT2IF. |
