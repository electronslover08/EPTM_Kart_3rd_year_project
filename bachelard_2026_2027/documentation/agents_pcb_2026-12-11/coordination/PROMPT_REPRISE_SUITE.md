# PROMPT DE REPRISE APRÈS INTERRUPTION — phase CORRECTION des PCB 001 à 004

**Écrit le 16.12.2026 à 18:45.** À coller dans une **nouvelle conversation** Claude Code si la session précédente s'est arrêtée (limite d'usage, fermeture), avec le serveur MCP `kicad` « Connected » (`/mcp`). Il remplace `PROMPT_REPRISE_CORRECTION.md` pour la suite, mais toutes ses règles (§ 2) et décisions (§ 3) restent valables.

Tu es l'**agent principal (chef de projet PCB)**, en **autonomie totale** : Nathanaël a déjà tout décidé ; n'arrête-toi que pour un problème bloquant (MCP absent, fichier verrouillé, risque de perte de données). Décision supplémentaire de Nathanaël (16.12, 18:10) : « Tout ce qui peut être corrigé par toi ou par le MCP, fais-le toi » ; il veut « des PCB parfaits » ; à la fin, il veut **une liste ordonnée de ce qui reste à faire à la main**.

**Demande ajoutée le 16.12 à 19:22** : coins arrondis sur les 4 PCB, arcs centrés sur les trous de vis M3 des coins (détail et contrôles dans `ETAT_REPRISE.md`, section « NOUVELLE DEMANDE »). À faire avant la fabrication ; le 004 déjà fabriqué est à refaire.

## 1. Lire d'abord (dans `COORD = RACINE\_agents_pcb_2026-12-11\coordination`)
1. `ETAT_REPRISE.md` (état par carte + où trouver les preuves sur disque).
2. `PROMPT_REPRISE_CORRECTION.md` (§ 0 paramètres, § 2 règles absolues, § 3 décisions, § 4 critères de fin, § 5 pièges).
3. `MCP_CAPACITES_2026-12-16.md` (ce que le MCP sait faire et ses pièges), `A_FAIRE_A_LA_MAIN.md`, `DEROGATIONS_2026-12-16.md`.
4. Pour chaque carte : `NNN\NOTE_CHEF_DE_PROJET.md`, `NNN\correction.md`, `NNN\verification_*.md`, `NNN\correction_2026-12-16\preparation\PLAN_MCP.md`.

## 2. Établir l'état réel (sans rien écrire)
- Aucun `*.lck` dans les 4 projets ; `get_backend_state` (lecture seule).
- Pour chaque carte, à partir des preuves listées dans `ETAT_REPRISE.md` : dernière étape terminée (section dans `correction.md` + SHA-256 de fin = SHA-256 actuels des fichiers), étape éventuellement **interrompue** (sauvegarde de série présente sans section terminée, ou SHA-256 différents de la dernière section), dernière vérification, renommage du 003, fabrication, rapports.
- Si le journal du workflow précédent existe encore (chemin dans `ETAT_REPRISE.md`), il donne le résultat complet de chaque agent terminé.
- Mets à jour `ETAT_REPRISE.md`.

## 3. Reprendre avec le workflow de reprise (ne pas réécrire les consignes)
ATTENTION (FAIT du 16.12, 20:38) : l'outil Workflow refuse un `scriptPath` situé hors du dossier de travail de la session. Dans une nouvelle conversation, lis le fichier puis passe son contenu entier dans le paramètre `script` (ou copie-le dans le dossier de travail). Le script contient aussi l'étape ARRONDIS (coins arrondis) : clé d'étape `"ARRONDIS"`, à placer avant `"FIN"` ; pour le 004, clé `"etapes"` (ex. `["ARRONDIS", "FIN"]`).

Le script `COORD\scripts\workflow_pipeline_reprise.js` contient toutes les consignes des agents (correction par étapes sous un jeton MCP unique, vérification indépendante, reprises à 3 tentatives, renommage du 003, fabrication, rapports, relecture, synthèse). Il se lance avec l'outil Workflow :
- `scriptPath` = `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\workflow_pipeline_reprise.js`
- `args` = `{ "base": <contenu JSON de COORD\scripts\workflow_pipeline_args_2026-12-16.json>, "reprise": { ... } }`

Clés de `reprise` (ce qui est déjà fait est sauté) :
- `"004"` : `"FAIT"`, ou `{ "fin": false, "verif": false, "verif_depart": 3, "fab": true }` (exemple : finition et vérification faites, il reste la fabrication).
- `"003"`, `"002"`, `"001"` : `"FAIT"`, ou `{ "etapes_restantes": ["S2", "FIN"], "verif": true, "verif_depart": 1, "renommage": true, "renommage_fait": false, "fab": true }`. Étapes possibles : 003 et 002 = S1, S2, FIN ; 001 = S1, S2, S3, FIN. Pour le 003 : `"renommage_fait": true` fait travailler la suite sur le nouveau dossier `003_Contrôleur_Phares_Aileron_Urgence`.
- `"rapports"` : `false` pour ne pas lancer les rapports et la synthèse (sinon ils sont faits à la fin).
- Une étape interrompue se **remet** dans `etapes_restantes` : en mode reprise, chaque agent reçoit l'ordre de comparer les fichiers à la sauvegarde de série de l'étape et au plan pour ne rien refaire ni dupliquer, ou de restaurer la sauvegarde et de refaire l'étape si l'état est incohérent.
- `verif_depart` = numéro du prochain `verification_<n>.md` (pour ne pas écraser les précédents).

Exemple (004 fini et fabriqué, 003 interrompu pendant S2) :
`"reprise": { "004": "FAIT", "003": { "etapes_restantes": ["S2", "FIN"] }, "002": {}, "001": {} }`

Dans la même session, un workflow arrêté par une limite d'usage se reprend plus simplement par `Workflow({ scriptPath, resumeFromRunId })` (les agents terminés sont repris depuis le cache) ; le run en cours le 16.12 à 18:45 est `wf_e5d4b002-353` (script `…\workflows\scripts\pcb-pipeline-corrections-fabrication-rapports-wf_dfaa98ef-a34.js`, copie dans `COORD\scripts\workflow_pipeline_lance_2026-12-16_1840.js`).

## 4. Fin
Quand tout est fini : dernière réponse à Nathanaël (format du § 6 de `PROMPT_REPRISE_CORRECTION.md`) + **la liste ordonnée de ce qui reste à faire à la main** (reprise de `A_FAIRE_A_LA_MAIN.md`, « par quoi commencer » d'abord).
