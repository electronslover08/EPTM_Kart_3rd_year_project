# État d'avancement de la phase CORRECTION — mis à jour par l'agent principal

**Dernière mise à jour : 2026-12-16 18:45.** Si une session s'est arrêtée (limite d'usage), lis `COORD\PROMPT_REPRISE_SUITE.md` : il dit comment reprendre sans tout refaire.

## État par carte (à 18:45)

| Carte | Étapes de correction (sous jeton MCP) | Vérification indépendante | Renommage | Fabrication (Gerbers, implantation, BOM) | Rapport |
|---|---|---|---|---|---|
| 004 | S1, S2, S3 **FAITES** ; FIN (finition) **FAITE** | verification_1 OK ; verification_2 **OK** (3 écarts mineurs) | — | **EN COURS** (18:41) | à faire |
| 003 | S1 **FAITE** ; S2 **EN COURS** depuis 18:40 ; FIN à faire | à faire | à faire (après vérification) | à faire | à faire |
| 002 | S1, S2, FIN à faire (plan prêt : `002\correction_2026-12-16\preparation\PLAN_MCP.json`) | à faire | — | à faire | à faire |
| 001 | S1, S2, S3, FIN à faire (plan prêt : `001\correction_2026-12-16\preparation\PLAN_MCP.json`) | à faire | — | à faire | à faire |

Rapports, relecture des rapports, synthèse finale, liste « à faire à la main » ordonnée : à faire (en dernier).

## Pause de 19:20 (limite de session, reset vers 20:30) — état exact et flags de reprise

Workflow `wf_e5d4b002-353` **arrêté volontairement à 19:19** (TaskStop), juste après la fin de 002-S1 et au tout début de 002-S2 (aucune écriture de 002-S2 : `JETON_MCP.txt` montre « S1 … fin 19:13, jeton libre », aucune sauvegarde `avant_pcb_cuivre` dans le 002).

| Carte | État à 19:20 |
|---|---|
| 004 | **FINI** : S1, S2, S3, FIN ; verification_1 et verification_2 OK ; fabrication FAITE (Gerbers 101 trous, implantation, BOM 52 réf.) |
| 003 | S1, S2, FIN **faites** ; **verification_1 = critères NON remplis** (4 écarts MINEURS : V1-01 `min_track_width` du `.kicad_pro` encore 0,2 au lieu de 0,381 ; V1-02 statuts A08/A09/C01/C03 absents de correction.md ; V1-03 explication des gouttes à corriger ; V1-04 vias recréés sans goutte, non faisable) ; renommage et fabrication **à faire** |
| 002 | S1 **faite** (19:06–19:13, OK) ; S2 et FIN **à faire** |
| 001 | tout à faire (plan prêt) |

Flags de reprise prévus (`args.reprise` de `workflow_pipeline_reprise.js`) :
```json
{ "004": "FAIT",
  "003": { "etapes_restantes": ["FIN"], "verif_depart": 2, "renommage": true, "fab": true },
  "002": { "etapes_restantes": ["S2", "FIN"] },
  "001": {} }
```
- 003 : la FINITION relancée traite les écarts de `verification_1.md` (le script de reprise ajoute `min_track_width` 0,381 aux clés du Board Setup), puis vérification n° 2, renommage, vérification du renommage, fabrication.
- 004 : `min_track_width` du `.kicad_pro` à passer aussi à 0,381 (même script `pro_board_setup.py`) pour l'uniformité ; aucun effet sur les Gerbers (le `.kicad_dru` impose déjà 0,381). Idem 002 et 001 (fait par leur FINITION de reprise).

## Reprise de 20:40 (après le reset)

État vérifié sur disque à 20:33 : aucun `.lck`, KiCad fermé, 002-S2 n'avait rien écrit (seule sauvegarde du 002 : `avant_regles_schema`), 003 non renommé, 001 intact. Workflow relancé à 20:40 : run **`wf_c32a79a6-d15`** (script de reprise copié dans `…\281d638a-…\workflows\scripts\pcb-pipeline-corrections-fabrication-rapports-wf_dfaa98ef-a34.js`), avec :
```json
{ "004": { "etapes": ["ARRONDIS", "FIN"], "verif_depart": 3, "fab": true },
  "003": { "etapes_restantes": ["ARRONDIS", "FIN"], "verif_depart": 2, "renommage": true, "fab": true },
  "002": { "etapes_restantes": ["S2", "ARRONDIS", "FIN"] },
  "001": { "etapes_restantes": ["S1", "S2", "S3", "ARRONDIS", "FIN"] } }
```
Ordre sous le jeton : 004-ARRONDIS, 004-FIN, 003-ARRONDIS, 003-FIN, 002-S2, 002-ARRONDIS, 002-FIN, 001-S1, S2, S3, ARRONDIS, FIN (les reprises après vérification s'intercalent). Les fabrications du 004 (refaite : l'ancienne va dans `CE\_archives\2026-12-16\004_fabrication_avant_arrondis\`) et du 003 tournent en parallèle.

**Piège (FAIT, 20:38)** : l'outil Workflow refuse un `scriptPath` hors du dossier de travail (`COORD\scripts\…` refusé). Pour relancer : copier `COORD\scripts\workflow_pipeline_reprise.js` sur un chemin de script déjà rendu par l'outil dans la session, ou passer le script en entier dans `script`.

## Décisions de 21:55
Codes Farnell : « c'est tout bon » (plus aucune vérification ni mention à la main). « Pas besoin de faire de Gerber ni de BOM » : 002 et 001 n'auront que l'implantation (consigne dans leurs `NOTE_CHEF_DE_PROJET.md`, lue par l'agent fabrication) ; 004 et 003 gardent ce qui est déjà produit. En cas de relance : `"fab": false` n'est pas nécessaire, la note suffit.

État à 21:55 : 004 FINI (fab 21:11) ; 003 FINI (renommé, fab 21:41) ; 002 S2 + ARRONDIS + FIN faits, vérification 1 en cours ; 001 S1 en cours depuis 21:46.

## PASSE 2 « ROUTAGE V2 » (lancée à 23:05) — exigences de Nathanaël après les rendus
« Pas de pistes à des angles autres que 45° ; pas de coudes étranges ni de contournements longs et inutiles ; pistes esthétiques ; borniers : on doit savoir à quoi ils servent et quoi brancher. » 002 jugé « le pire », 003 « coudes inutiles », 004 « n'importe quoi à certains endroits », 001 « pas mal, attention aux angles ».
Mesure (`COORD\scripts\angles_pistes.py`, 22:55) : segments hors 45° actuels / d'origine : 004 23 / 0 ; 003 15 / 0 ; 002 39 / 0 ; 001 187 / 166. Les 77 segments hors 45° des 002-004 viennent de nos corrections (vias « glissés », liaisons de TP, R5/JP2).
Workflow précédent `wf_c32a79a6-d15` **arrêté à 23:00** pendant la vérification n° 1 du 001 (lecture seule ; 001-FIN fini à 22:38, jeton libre) ; ses rapports n'ont pas été faits.
Workflow `wf_41e8c624-a3a` : **ÉCHEC des 19 agents** (coupure d'internet 23:05-00:20 : délais dépassés, connexion refusée) ; vérifié le 17.12 à 07:40 : aucun fichier de projet modifié (SHA-256 des 4 PCB identiques aux photos : 004 664503B6…, 003 B8BC585E…, 002 8C527973…, 001 D2C81214…), jeton libre. **Relancé le 17.12 à 07:45 : run `wf_2343f770-f5c`**, même script (copie du script : `COORD\scripts\workflow_routage_v2.js`) : par carte, plan + simulation sur copie (`COORD\NNN\routage_v2\`), relecture visuelle exigeante (≤ 2 révisions), exécution MCP sous jeton (sauvegarde `_sauvegarde_2026-12-16_avant_routage_v2`), finition (Board Setup, gouttes sur copie), vérification (angles = 0, visuel), sorties (photos, implantation, Gerbers existants régénérés ; anciens archivés), puis rapports, relecture, synthèse, liste à la main. Reprise : `args.reprise = { "NNN": "FAIT" | { "plan": false, "execution": false } , "rapports": false }` (le script doit être passé en entier dans `script` si la session change).

## Photos (22:50) et retouche visuelle prévue
Photos faites par `COORD\scripts\photos_pcb.py` (lecture seule, SHA identiques) dans `<carte>\Documents\Images\2026-12-16\` (`NNN_3D_dessus/dessous.png`, `NNN_vue_PCB_dessus/dessous.png`), envoyées à Nathanaël. Défauts de lisibilité vus sur les rendus, **à corriger par le MCP après la fin du workflow en cours** (passe « RETOUCHE SÉRIGRAPHIE », puis contrôle DRC/netcompare/pcbcheck, nouvelles photos, Gerbers des 004/003/002 régénérés s'ils existent, rapports régénérés) :
- 002 et 003 : « <- ICSP » collé à la référence « U3 » (se lit « ICSPU3 ») ;
- 003 : « D8D9 » collés ; 002 : étiquette « A » de TP collée à « …MOTEUR V1 », « F1 » collé à « 5VL » ;
- 001 : étiquette cuivre « 48V » de TP6 décalée de son étiquette sérigraphie (deux « 48V ») ; « VDD » et le « 1 » de « V1 » sous la tête d'entretoise M3 du coin haut ; « ICSP » au ras de l'entretoise (textes BACNAT/V1 du 001 et 002 : ne pas les modifier, seulement le signaler) ;
- règle générale : aucun texte dans le disque de la tête de vis (Ø 7 mm autour des trous M3) ni collé à un autre texte.

## NOUVELLE DEMANDE DE NATHANAËL (16.12, 19:22) — à intégrer à la reprise, AVANT la fabrication

« J'aimerais que tous mes PCB aient des **coins arrondis alignés avec les trous pour les vis**. »
- Les 4 cartes (004 compris, déjà fabriqué : à rouvrir, puis vérifier et refaire Gerbers / implantation).
- Chaque coin du contour Edge.Cuts devient un arc **centré sur le trou de vis M3 du coin** (NPTH 3,2 mm, empreintes M3x1…), rayon = distance du centre du trou aux deux bords (à mesurer ; si le trou n'est pas à égale distance des deux bords, choisir le rayon et le dire, sans déplacer les trous).
- Outils MCP à lire d'abord (schémas) : `replace_board_outline`, `add_board_outline`, `clear_board_outline`, `list_graphics(Edge.Cuts)`, `update_graphic`, `delete_graphic`. Contour fermé unique (R26), trait 0,15 mm conseillé (JLC [ORD]).
- Contrôles : cuivre ≥ 0,5 mm du nouveau bord (U03, zones re-remplies), sérigraphie et courtyards dans la carte, DRC 0 erreur, netcompare 0, pcbcheck (contour fermé), Gerber Edge.Cuts regardé ; mettre à jour dimensions / LISEZMOI.
- Mise en œuvre prévue : une étape MCP « ARRONDIS » par carte sous le jeton, avant la vérification finale et la fabrication (à ajouter au script de reprise).

## Comment savoir où on en est, sans cette table (preuves sur disque)

- **Étape MCP en cours** : `COORD\JETON_MCP.txt` (ligne 2 = étape et heure de début). Une étape finie a sa section dans `COORD\NNN\correction.md` (titre « S1 », « S2 », « S3 », « Finition », « Reprise n »), avec les SHA-256 de fin.
- **Sauvegardes de série** (dans le dossier projet de la carte) : `_sauvegarde_2026-12-16_avant_<sujet>\` = état AVANT l'étape correspondante (regles_schema = S1, pcb_cuivre = S2 du 004, textes_serigraphie = S3 du 004, finition, gouttes, reprise_n...). Une sauvegarde sans section correspondante dans `correction.md` = étape interrompue.
- **Vérifications** : `COORD\NNN\verification_<n>.md` (critères et écarts).
- **Renommage du 003** : présence de `CE\003_Contrôleur_Phares_Aileron_Urgence\` et de `CE\_archives\2026-12-16\003_Contrôleur_Phares_Aileron\`.
- **Fabrication** : `<dossier carte>\Documents\Gerber_JLC\2026-12-16\` (zip + LISEZMOI.txt), `Documents\Implantation\`, `Documents\BOM\NNN_Liste_Composants.xlsx`.
- **Rapports** : `<dossier carte>\Rapport_NNN_<Nom>_2026-12-16.pdf` récents (après 18:00) et `RACINE\rapports\` ; anciens rapports d'audit déplacés dans `CE\_archives\2026-12-16\rapports_audit\`.
- **Journal du workflow en cours** (session du 16.12, run `wf_e5d4b002-353`) : `C:\Users\Student\.claude\projects\n--A-EPTM-Professionel-EPTM-Troisieme-annee-Inf-Z-PROJET-Conceptions--lectroniques\281d638a-a178-4f9b-8060-077faa8194fa\subagents\workflows\wf_e5d4b002-353\journal.jsonl` (une ligne « result » par agent terminé, avec son résultat complet).

## Reprise du 17.12 à 11:55 (après la limite d'usage de 10:00)
Run `wf_2343f770-f5c` : 18 agents finis, 15 arrêtés par la limite. Fait : plans de routage V2 des 4 cartes (004 révisé 1 fois, 002 révisé 1 fois, 003 révisé 2 fois, 001 révisé 1 fois) ; **003 exécuté par le MCP** (09:34-09:46, PCB 7FE987A7…, finition faite) ; 004, 002, 001 non exécutés (PCB inchangés). Défauts des derniers relecteurs : `COORD\NNN\routage_v2\DEFAUTS_RELECTURE_n.md`.
Demande de Nathanaël : **agents Sonnet, effort high** (sa limite monte trop vite). Relancé à 11:55 : run `wf_b97d498b-e29` (même script, agents en Sonnet), avec `reprise` = 004 : une révision puis relecture finale ; 003 : plan et exécution sautés, vérification avec les 4 défauts restants ; 002 : une révision puis relecture finale ; 001 : relecture finale du plan révisé. Les défauts restants après la relecture finale sont corrigés pendant l'exécution. Puis vérification, reprises, sorties, rapports.

## 17.12 12:50 — réponse de Nathanaël sur le 004 (CL86T)
« PUL et DIR sont des sorties, on met 5 V dessus pour activer ; ALM et PEND sont des interrupteurs normalement fermés (contacts). » Écrit dans `COORD\004\NOTE_CHEF_DE_PROJET.md` (lot L11 « anode commune » NON posé ; libellés à déduire du schéma conformes à cette réponse). **À contrôler à la fin du workflow `wf_b97d498b-e29`** : si la vérification du 004 passe sans reprise, ces libellés n'auront pas été posés : lancer un petit agent Sonnet sous le jeton pour les poser (puis DRC, netcompare, photos du 004).

## ARRÊT FINAL 17.12 13:32 (demande de Nathanaël : tout fini à 14:00, erreurs comprises)
Workflow `wf_b97d498b-e29` arrêté pendant la vérification n° 3 du 001 (lecture seule) et au début de la reprise n° 3 du 002 (sauvegarde `avant_reprise_v2_3` faite, aucune écriture : PCB 002 = 9013B824…). Contrôles finaux faits par l'agent principal (`COORD\NNN\final_2026-12-17\`) : 0 piste hors 45°, 0 coude aigu, netcompare 0, DRC 0 erreur / 0 non connecté sur les 4 cartes. Erreurs restantes : `A_FAIRE_A_LA_MAIN.md` en tête. Synthèse : `SYNTHESE.md`. **Travail clos.**
