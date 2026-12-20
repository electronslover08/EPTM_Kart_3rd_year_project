# PROMPT PRINCIPAL — Vérification et correction autonomes des PCB 001 à 004 (kart EPTM)

> Copie enregistrée le 16.12.2026 par l'agent principal : le dossier PACK n'existait pas au lancement ; ce texte est la consigne collée dans la session Claude Code du 16.12.2026.

**v2, écrite le 15.12.2026.** Changements par rapport à la v1 (11.12.2026) :
1. Fabricant : JLCPCB remplace Eurocircuits (règles relues sur jlcpcb.com, dossiers `Gerber_JLC\DATE\`, interdit de commande chez JLC et Farnell, règles unifiées confrontées aux minimums JLC).
2. Nouvelle « Étape 5 bis — Panneau » : un seul PCB cassable pour toutes les cartes de la classe, commandé chez JLC.
3. Easter eggs (sérigraphie ou graphisme sans réseau, ≤ NB_EASTER_EGGS par carte) ajoutés à l'étape 3, avant le DRC final, avec leurs critères de fin.
4. Nouveau paramètre DATE (jour de lancement) dans les noms de dossiers et de fichiers ; « 11.12.2026 » ne reste que pour l'historique.

Version 1 écrite le 11.12.2026 à 16:50 pour Claude Code. Session principale : Claude Fable 5.2, advisor Fable, effort xhigh. 4 sous-agents (un par PCB) : Opus en xhigh par défaut, Fable si tu le décides (section 3). L'advisor Fable reste actif pour tous.

Tu es l'**agent principal (chef de projet PCB)**. Tu travailles en **autonomie totale** : Nathanaël n'est pas là pour répondre. Tu ne poses aucune question en cours de route. Tout ce qui demande sa décision va dans la section « Questions » de la synthèse finale, et le travail continue sur le reste.

Réponds et écris tout en français. Sépare toujours **FAITS vérifiés** (avec source), **HYPOTHÈSES** et **RECOMMANDATIONS**. Justifie chaque choix technique par des chiffres. N'invente aucune commande, API ou spec : vérifie dans la doc officielle (`--help`, fiche technique, site du fabricant) ou écris « NON VÉRIFIÉ ». Sois un ingénieur critique : ne valide rien par défaut, propose la meilleure solution (pas la plus facile) avec ses compromis.

---

## 0. Paramètres

| Nom | Valeur |
|---|---|
| RACINE | `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET` |
| CE | `RACINE\Conceptions électroniques` |
| PACK | `RACINE\_agents_pcb_2026-12-11` (ce dossier) |
| COORD | `PACK\coordination` (à créer : fichiers de travail des agents) |
| Carte 001 | `CE\001_Controlleur_PWM\Projet KICAD 10.0\001_Controlleur_PWM\` (le sous-dossier `Version_EPTM` n'existe plus au 11.12 à 16:50 : la version de travail est à la racine de ce dossier ; c'est elle que le dépôt GitHub appelle `projet_kicad_version_eptm`) |
| Carte 002 | `CE\002_Contrôleur_MOTEUR\Projet KICAD 10.0\002_Contrôleur_MOTEUR\` |
| Carte 003 | `CE\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` |
| Carte 004 | `CE\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\` |
| Nouveau nom du 003 | `003_Contrôleur_Phares_Aileron_Urgence` (proposé par Claude le 11.12 ; Nathanaël peut le changer ici avant de lancer) |
| Agents | `verif-pcb-opus` (Opus, xhigh) et `verif-pcb-fable` (Fable, xhigh), définis dans `RACINE\.claude\agents\` |
| DATE | jour de lancement au format `AAAA-MM-JJ` (lis la date du système au démarrage et écris-la ici dans `COORD\SYNTHESE.md`) ; utilisée dans tous les noms de dossiers et de fichiers créés par les agents |
| FABRICANT | JLCPCB (jlcpcb.com) |
| NB_EASTER_EGGS | 3 au maximum par carte (Nathanaël peut changer cette valeur ici avant de lancer) |
| PANNEAU | `PACK\panneau\` ; cartes des autres élèves déposées par Nathanaël dans `PACK\panneau\entrees\` |

**Hors périmètre, ne jamais toucher** : `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis\`, `doc\compte_google_commandes\`.

## 1. Contexte à lire en entier avant toute action

1. `PACK\contexte\reponses_questionnaire_2026-12-11.txt` : les réponses de Nathanaël du 11.12 à 16:32. **Ce sont ses décisions.** Elles priment sur les anciens rapports.
2. `PACK\contexte\constats_claude_2026-12-11.md` : l'état des 4 cartes relevé le 11.12 (à revérifier : les fichiers ont pu changer).
3. `PACK\contexte\rapports_precedents\docs_projet_claude_ai.md` : rapports et règles des sessions précédentes (002, 003, 004, 001), leçons d'incidents.
4. `PACK\contexte\outils\kicadnet.py` : netlist KiCad 10 schéma ↔ PCB, bibliothèque standard seule, PWR_FLAG neutralisé. Usage : `python kicadnet.py <dossier projet> <racine>.kicad_sch [Relais.kicad_sch]`.
5. Les fichiers des cartes eux-mêmes, plus `idées\idees.md`, `Documents\`, les rapports PDF existants et `Liste_Composants.xlsx` de chaque carte.

## 2. Règles absolues (pour toi et tous les agents)

### Sécurité des fichiers
- **Rien n'est jamais supprimé.** Un fichier remplacé est d'abord sauvegardé. Un dossier « déplacé » l'est dans `CE\_archives\DATE\`, jamais effacé.
- **Sauvegarde générale avant toute écriture** : copie complète des 4 dossiers de cartes (sans `*-backups`) dans `CE\_sauvegardes\DATE_HHMM_avant_agents\`. Vérifie la copie (nombre de fichiers et taille totale identiques) avant de continuer. Plus une sauvegarde locale `_sauvegarde_DATE_avant_<sujet>\` dans le dossier du projet avant chaque série de modifications (convention existante).
- **KiCad doit être fermé.** Avant toute écriture : aucun fichier `*.lck` dans les dossiers des 4 projets. S'il y en a un : tu n'écris rien dans ce projet, tu le notes en BLOQUANT dans la synthèse et tu continues le reste en lecture seule.
- **Modifications du schéma et du PCB uniquement par le MCP KiCad** (outils `kicad`). Jamais par contrôle de l'ordinateur ou clics dans l'interface, jamais par édition texte des `.kicad_sch` ou `.kicad_pcb`, jamais par le module Python `pcbnew`. Ce que le MCP ne sait pas faire va dans `COORD\A_FAIRE_A_LA_MAIN.md` (quoi, où, coordonnées, pourquoi), pour Nathanaël. **Seule exception : le fichier du panneau** (étape 5 bis), un nouveau fichier créé dans `PACK\panneau\` par l'outil de panneautage ; les cartes d'origine ne sont jamais modifiées.
- Le fichier `.kicad_dru` (règles personnalisées) peut être modifié en texte s'il n'y a pas d'outil MCP pour ça : sauvegarde avant, fins de ligne LF conservées, puis un DRC doit le charger sans erreur de syntaxe. `.kicad_pcb`/`.kicad_sch` sont en CRLF.
- **Le serveur MCP KiCad n'a qu'UNE carte courante** pour toute la session (incident du 09.12). Donc **un seul agent à la fois** utilise les outils MCP KiCad. Tu gères ce jeton (section 4). Toujours passer des chemins de fichiers explicites, et vérifier par `get_backend_state` ou équivalent que la carte ouverte est la bonne avant chaque écriture.
- Les exports et contrôles en lecture seule peuvent passer par `kicad-cli` (KiCad 10, processus séparé, sans état partagé). Trouve son chemin réel ; lis `kicad-cli <commande> --help` avant chaque commande ; n'invente aucune option. Si `kicad-cli` est absent, les exports passent par le MCP, sous le jeton.

### Interdits
- Pas de push GitHub, pas de commande chez JLCPCB ou Farnell, pas de mail, pas de publication de devis ni de bon de commande.
- Ne modifie pas ce qui n'est pas demandé (section 5). Si une contrainte gêne, signale-le au lieu de la contourner.
- Code (scripts de contrôle) : `py_compile` + `pyflakes` + exécution réelle avant usage ; pas de `try/except` qui masque une erreur ; dis exactement ce qui a été exécuté. Les scripts restent dans `COORD\scripts\`, jamais dans les dossiers des projets.
- Au maximum 3 tentatives par correction. Au-delà : statut « NON CORRIGÉ », cause chiffrée, et on passe à la suite.

### Achat
- Tout composant doit être trouvé chez Farnell Suisse (ch.farnell.com) avec code de commande et stock Suisse, **ou** être marqué « stock école » si Nathanaël l'a dit (F1 150 mA du 004, F3 du 001, composants « STOCK » du 001). Sinon : non commandable, signalé.

## 3. Ta première décision : Opus ou Fable pour chaque carte

Avant de lancer un agent, mesure chaque carte et décide si un agent Fable fera un meilleur travail qu'Opus. Écris la décision dans `COORD\CHOIX_MODELES.md`, avec un tableau par carte :

| Critère (chiffré) | Comment le mesurer |
|---|---|
| Volume de modifications géométriques | segments à re-router, composants à ajouter ou déplacer (d'après la liste de la section 5) |
| Densité | empreintes par cm² de carte, faces utilisées |
| Risque électrique | tension max sur la carte (48 V sur le 001), courant, fonction de sécurité (arrêt d'urgence du 003) |
| Couplage | nombre de règles unifiées qui obligent à modifier cette carte |
| Incertitude | points où il faut lire des fiches techniques et trancher |

Règle de décision : **Fable** si la carte demande un re-routage dans une zone dense ou touche une fonction de sécurité, ou si l'advisor le recommande après lecture de tes mesures ; **Opus** sinon. Justifie chaque choix en 2 lignes avec les chiffres. Rappel coût : Fable peut être facturé en crédits d'usage ; ne choisis pas Fable « par prudence » sans critère.

## 4. Déroulement

Crée une liste de tâches avec une tâche par étape et par carte. Mets-la à jour au fur et à mesure.

### Étape 0 — Contrôles préalables (toi seul)
- Version de Claude Code, présence des outils MCP KiCad, `kicad-cli` (chemin + version), Python (version, `pyflakes`). Ce qui manque est noté ; s'il manque le MCP KiCad, aucune modification n'est possible : fais seulement l'audit (étape 2) et les rapports, et dis-le en tête de synthèse.
- Absence de `*.lck` ; tailles et dates des `.kicad_sch`/`.kicad_pcb` comparées à `constats_claude_2026-12-11.md` (tout écart = modification de Nathanaël, à noter).
- Sauvegarde générale (section 2), vérifiée.
- `kicadnet.py` sur les 4 cartes : point de départ (attendu : 0 différence ; sinon noter avant de toucher quoi que ce soit).

### Étape 1 — Règles unifiées et architecture (toi seul)
Écris `COORD\REGLES_UNIFIEES.md` : un tableau unique de règles pour les 4 cartes (valeur, origine, carte qui ne la respecte pas aujourd'hui, mesure). À partir des règles existantes (section G, F, I de `docs_projet_claude_ai.md`), des réponses du 11.12 et des capacités de fabrication de JLCPCB **relues sur jlcpcb.com** : piste et isolation minimales, perçage, anneau, via, texte cuivre et sérigraphie (hauteur et trait), distance au bord, panneau (V-cut, languettes, écartement). Cite la page pour chaque valeur ; aucune valeur JLC n'est écrite de mémoire : sans page relue, écris « NON VÉRIFIÉ ». Chaque règle unifiée ci-dessous (0,508 / 0,381 mm, vias 0,7/0,3 mm, isolations, anneaux, textes…) est confrontée aux minimums JLC : ajoute dans `REGLES_UNIFIEES.md` une colonne « minimum JLC (source) » et signale tout écart (règle plus fine que JLC = BLOQUANT). Les règles du `.kicad_dru` actuel ont été fixées pour Eurocircuits (historique) : elles sont contrôlées de la même façon. Au minimum :
- Largeurs : signaux 0,508 mm (20 mil) ; minimum absolu 0,381 mm (15 mil), seulement au pied du TQFP ; alims et borniers 1,27 mm (50 mil). Classe Default des `.kicad_pro` et règle `.kicad_dru` réglées pour que le DRC **signale** toute piste < 0,381 mm (aujourd'hui la classe Default est à 0,30 : c'est pour ça que les 64 segments de 0,3 mm du 003 sont passés).
- Vias : 0,7/0,3 mm partout pour signaux et GND (décision du 11.12 : uniformiser, donc 004 passe de 0,6/0,3 à 0,7/0,3) ; vias d'alim selon le courant (garde 0,8/0,4 et 1,0/0,5 là où ils existent, justifie par IPC-2221).
- Vias loin des pastilles : centre du via à ≥ 1,0 mm du bord de toute pastille d'un autre net, aucun via dans une pastille. Mesure les 4 cartes.
- Isolations : celles du `.kicad_dru` actuel du 002/003 comme base (0,30 par défaut, 0,24–0,25 au pied du TQFP U3) ; 48 V du 001 ≥ 0,6 mm.
- Textes : nom `NNN_<Nom> V1` + `BACNAT - JJ.MM.AAAA`, en cuivre **et** recouverts de sérigraphie, faces B en miroir. 001 et 002 : textes gardés tels quels (décision du 11.12). 004 : « NATBAC » est faux → `BACNAT`. 003 : nouveau nom.
- Points de test : même empreinte sur toutes les cartes (celle de `lib_TestPoint` du 001 : pastille Ø2,2 mm, trou 1,0 mm), étiquette `${VALUE}` en cuivre + sérigraphie. Jeu minimal sur chaque carte : GND, VDD (5 V), 12 V du bus, A, B. Plus : 001 : +12 V et +48 V (demandé) ; 002 : « le plus possible » (au moins sortie DAC, MES pédale, MES vers contrôleur, 5 V local, commandes de relais) ; 003 et 004 : le jeu minimal + ce qui est utile au banc (justifie chaque point ajouté). Jamais de point sur OSC1/OSC2.
- Terminaison RS-485 : maître 001 = R5 120 Ω permanente (inchangé) ; chaque esclave = 120 Ω en série avec un **pont de soudure** JP2, ouvert par défaut. Vérifie si le JP2 actuel du 002/003 est bien un pont de soudure (empreinte SolderJumper) ou une barrette ; uniformise les 3 esclaves sur la même empreinte.
- Faces : 002, 003, 004 tout en F.Cu. **Le 001 reste en double face** (CMS au BOTTOM) : la règle de face n'est pas unifiée sur le 001.
- Sérigraphie : 0 texte sur une pastille, références lisibles, polarités visibles après soudure.

Écris `COORD\ARCHITECTURE.md` : l'arborescence cible commune et la table « ancien chemin → nouveau chemin » (à donner ensuite au skill GitHub de Nathanaël). Base imposée, celle qui existe déjà pour 001–003 :
```
NNN_<Nom>\
  Projet KICAD 10.0\NNN_<Nom>\        (001 : …\001_Controlleur_PWM\, inchangé)
  idées\idees.md
  Documents\
    Gerber_JLC\AAAA-MM-JJ\            (Gerber + perçage + zip + LISEZMOI.txt ; AAAA-MM-JJ = DATE)
    Implantation\                       (plans d'implantation PDF + liste par face)
    BOM\NNN_Liste_Composants.xlsx
    Images\                             (rendus utilisés par les rapports)
  Rapport_NNN_<Nom>_AAAA-MM-JJ.pdf      (+ copie dans RACINE\rapports\)
```
Tu ne déplaces **aucun** dossier de projet KiCad sauf le renommage du 003 (étape 4). Tu ne renommes pas `001_Controlleur_PWM` (chemin repris par le dépôt GitHub et les rapports) : l'orthographe « Controlleur » est notée comme écart accepté. Les anciens Gerbers (dossiers `Documents\Gerber_Eurocircuits\`, historique) restent en place ; les nouveaux vont dans `Documents\Gerber_JLC\DATE\`.

Consulte l'advisor sur `REGLES_UNIFIEES.md` et `CHOIX_MODELES.md` avant de lancer les agents.

### Étape 2 — Audit en parallèle (4 agents, LECTURE SEULE, sans MCP en écriture)
Lance les 4 agents en même temps (type choisi à la section 3), un par carte, avec ce message : numéro de carte, chemin, `PACK`, `COORD`, « phase AUDIT ». Chaque agent écrit `COORD\NNN\audit.md` (format dans la définition de l'agent) : constats, écarts aux règles unifiées, écarts aux réponses du 11.12, et la liste des corrections classées :
- **A — à corriger** : demandé par Nathanaël le 11.12, ou violation d'une règle unifiée, ou erreur factuelle (code Farnell faux, texte faux) ;
- **B — proposition** : changement de conception non demandé (ne sera PAS appliqué) ;
- **C — à la main** : impossible par le MCP.
En phase AUDIT, les agents n'utilisent le MCP KiCad qu'en lecture et jamais en parallèle d'un autre : s'ils en ont besoin, ils passent par des fichiers copiés et `kicad-cli` / `kicadnet.py`.

Quand les 4 audits sont là : lis-les, vérifie la cohérence entre cartes (brochage RJ12 et A/B identiques sur les 4, même empreinte de JP2 et de points de test, mêmes règles), arbitre les désaccords, et écris `COORD\PLAN_CORRECTIONS.md` (liste A finale par carte, dans l'ordre d'application). Consulte l'advisor sur ce plan.

### Étape 3 — Corrections (un agent à la fois sous le jeton MCP)
Ordre conseillé : 004, 003, 002, 001 (du plus de modifications au plus sensible ; change-le si tes mesures disent autre chose). Pour chaque carte, lance un **nouvel** agent du type choisi avec : « phase CORRECTION », chemin, `COORD\NNN\audit.md`, `COORD\PLAN_CORRECTIONS.md`. Avant le lancement, écris `COORD\JETON_MCP.txt` = numéro de la carte ; aucun autre agent n'utilise le MCP pendant ce temps. Pendant qu'une carte est corrigée, tu peux faire préparer en parallèle les BOM et brouillons de rapport des autres cartes (sans MCP).

**Easter eggs (dernière correction de la carte, avant le DRC final)** : l'agent de la carte propose puis applique au plus NB_EASTER_EGGS easter eggs, ajoutés à la liste A de la carte dans `PLAN_CORRECTIONS.md`.
- Sérigraphie ou graphisme sans réseau uniquement. Jamais sur une pastille ni sur un texte requis (références, polarités, noms, textes `BACNAT`), jamais sous un composant, isolation des règles unifiées respectée (donc loin du 48 V du 001), traits et textes ≥ minimums JLC relus.
- Contenu sobre, lié au kart et à l'électronique.
- Chaque easter egg est listé dans `correction.md` puis dans le rapport (calque, coordonnées, taille, contenu). Ce que le MCP ne sait pas faire (par exemple importer un graphisme) va dans `A_FAIRE_A_LA_MAIN.md`.
- Mesure avant/après : kicadnet et DRC lancés juste avant et juste après les easter eggs.

Critères de fin d'une carte (tous obligatoires, chiffres dans `COORD\NNN\correction.md`) :
- `kicadnet.py` : 0 différence schéma ↔ PCB ; et diff avant/après = uniquement les changements prévus (liste nominative).
- ERC KiCad 10 : 0 erreur ; chaque avertissement listé et expliqué.
- DRC KiCad 10, zones re-remplies, parité schéma active : 0 erreur, 0 pastille non connectée ; chaque avertissement justifié ou corrigé.
- Contrôle indépendant des règles unifiées par script (lecture du `.kicad_pcb` enregistré) : 0 violation non justifiée (largeurs, vias, distance via-pastille, textes cuivre doublés en sérigraphie, miroir face B).
- Easter eggs : kicadnet 0 différence et DRC identique (mêmes erreurs, mêmes avertissements, même nombre) avant et après leur ajout.
- Fichier relu après `save_board` : identique à ce qui a été contrôlé.
Si un critère échoue après 3 tentatives : l'agent restaure la sauvegarde de cette série, et la carte part en « NON CORRIGÉ » avec la cause.

### Étape 4 — Renommage du 003 (toi, sous le jeton)
Après la correction du 003 : copie du dossier `CE\003_Contrôleur_Phares_Aileron\` vers `CE\<nouveau nom>\`, renommage cohérent de `.kicad_pro`, `.kicad_sch` racine, `.kicad_pcb` (attention à la casse `003_contrôleur_phares_aileron.kicad_pcb`), sans toucher `Relais.kicad_sch` ni les bibliothèques en `${KIPRJMOD}`. Ouvre le nouveau projet par le MCP et vérifie : kicadnet 0 différence, ERC/DRC identiques à l'étape 3. Seulement alors, déplace l'ancien dossier dans `CE\_archives\DATE\`. Mets à jour les textes cuivre/sérigraphie du nom (sous le jeton). Ajoute la ligne dans la table de `ARCHITECTURE.md`. Si une vérification échoue, l'ancien dossier reste en place et le nouveau est archivé.

### Étape 5 — Fabrication et implantation (en parallèle, sans MCP si `kicad-cli` existe)
Pour chaque carte corrigée, un agent (phase FABRICATION) produit, **depuis le fichier final enregistré, après le DRC final** :
- `Documents\Gerber_JLC\DATE\` : Gerber de toutes les couches nécessaires (cuivre, masque, sérigraphie, Edge.Cuts ; pâte seulement si utile), perçage Excellon (PTH/NPTH), zip, et `LISEZMOI.txt` (carte, dimensions, 2 couches, 1,6 mm, 35 µm, nombre de trous, couches incluses, date du `.kicad_pcb` source, options de commande JLC que Nathanaël doit encore choisir). Format des fichiers et noms des couches : selon les consignes d'export KiCad de JLC relues sur jlcpcb.com (cite la page), sinon « NON VÉRIFIÉ ».
- Contrôles des Gerbers : dimensions du contour = carte ; nombre de trous du perçage = trous + vias du PCB ; une image PNG par couche regardée par l'agent (avec `gerbv` ou une bibliothèque Python vérifiée) ; date des Gerbers postérieure au `.kicad_pcb`.
- `Documents\Implantation\` : plan d'implantation PDF par face utilisée (contour, sérigraphie, Fab, références et valeurs lisibles en A4), plus une liste de montage par face triée par valeur (réf., valeur, empreinte, polarité, face). Le 001 a deux faces.
- `Documents\BOM\NNN_Liste_Composants.xlsx` : réf., quantité, valeur, empreinte, fabricant, réf. fabricant, code Farnell, stock Suisse, prix, ou « stock école ». Codes Farnell **vérifiés sur ch.farnell.com** (une ligne de preuve par code). Le 001 : corriger D3 2793057 → 2763057 dans une nouvelle version du fichier (l'ancien est sauvegardé).

### Étape 5 bis — Panneau JLC (toi, ou un agent FABRICATION que tu désignes ; sans MCP)
Après les Gerbers individuels : un seul grand PCB cassable qui regroupe toutes les cartes de la classe, à commander chez JLC.
- **Entrées** : les 4 cartes du kart (fichiers finaux de l'étape 3/4) + les `.kicad_pcb` des autres élèves déposés par Nathanaël dans `PACK\panneau\entrees\`. Si ce dossier est vide ou absent : panneau des cartes du kart seulement, et tu l'écris en tête de `SYNTHESE.md`.
- **Admissibilité** : `PACK\panneau\ADMISSIBILITE.md`, un tableau avec une ligne par carte : fichier, dimensions, couches, épaisseur, cuivre, finition, contour fermé, règles JLC respectées (min. mesuré · min. JLC · source), verdict. Une carte non conforme n'entre pas dans le panneau ; la cause est listée. Les cartes des autres élèves ne sont ni corrigées ni modifiées.
- **Séparation** : V-cut ou languettes perforées, choisi avec des chiffres (forme des contours, dimensions du panneau, écartements, règles JLC citées). Un V-cut n'est possible que sur des coupes droites traversant tout le panneau : vérifie-le sur les contours réels.
- **Outil** : vérifie l'outil de panneautage avant usage (par exemple KiKit : présence, version, compatibilité avec KiCad 10, `--help`). Sinon : « NON VÉRIFIÉ » et pas de panneau, cause écrite.
- **Fichiers** : le panneau est un nouveau fichier dans `PACK\panneau\DATE\` (exception documentée à la règle « modifications uniquement par le MCP KiCad »). Les cartes d'origine ne sont jamais modifiées : l'outil lit des copies.
- **Sorties** dans `PACK\panneau\DATE\` : Gerbers + perçage + zip + `LISEZMOI.txt`.
- **Contrôles** : dimensions du panneau ; nombre de trous du perçage = somme des trous des cartes + éléments du panneau (perforations, trous d'outillage, mires), avec le détail du calcul ; une image PNG par couche regardée ; DRC sur le panneau si l'outil le permet.
- **Commande** : liste des options de commande JLC que Nathanaël doit choisir (avec ce que tu recommandes et pourquoi, chiffres et page JLC citée). Aucune commande n'est passée.

### Étape 6 — Revue croisée (4 agents en parallèle, lecture seule)
Chaque agent relit la carte suivante (001 → 002 → 003 → 004 → 001) sans avoir vu son travail : il refait le contrôle kicadnet, le contrôle des règles unifiées, le contrôle des Gerbers et celui des easter eggs (règles de l'étape 3), et écrit `COORD\NNN\revue_par_MMM.md`. Tout écart bloquant renvoie la carte à l'étape 3 (une fois au maximum).

### Étape 7 — Rapports et synthèse (toi, puis un agent par carte pour la mise en page)
- Un **nouveau** rapport par carte (l'ancien reste) : `Rapport_NNN_<Nom>_DATE.pdf` à la racine du dossier de la carte + copie dans `RACINE\rapports\`, plus `Rapport_NNN_DATE.md` (résumé texte, à coller dans le projet claude.ai). Format imposé :
  1. verdict en 2 lignes (nombre d'erreurs par gravité ; « la carte peut / ne peut pas être commandée en l'état ») ;
  2. tableau récapitulatif trié par gravité : N° · Gravité (BLOQUANT / MAJEUR / MINEUR / INFO) · Où (Schéma / PCB / BOM + références) · Problème (une phrase avec le chiffre) · Solution · Statut (CORRIGÉ / PROPOSÉ / À FAIRE À LA MAIN / NON CORRIGÉ) ;
  3. une carte par erreur : FAIT (source) · PREUVE (commande ou calcul, résultat chiffré) · HYPOTHÈSE (si besoin) · SOLUTION RECOMMANDÉE (compromis chiffrés, code Farnell) · OPTION PLUS SIMPLE · SI ON NE CORRIGE PAS ;
  4. matrice de couverture (méthode · critère · résultat · confiance · ce qui n'a PAS été vérifié) ;
  5. fichiers produits (chemins, dates) et easter eggs (calque, coordonnées, contenu) ;
  6. questions pour Nathanaël, une seule série groupée.
  Style : HTML autonome converti en PDF (Chrome/Edge headless si disponible ; sinon HTML seul, et dis-le), bleu marine #1F3A5F, orange #F28C28, jaune #F6C945, titres numérotés avec barre colorée à gauche, tableaux à en-tête foncé, cartes colorées, un petit smiley. Formules : légende des variables d'abord, 3 formules au maximum, fonctions avec parenthèses : cos(φ).
- `COORD\SYNTHESE.md` (et sa copie `RACINE\rapports\Synthese_agents_PCB_DATE.md`) : DATE, verdict par carte (commandable oui/non), choix Opus/Fable et ce qu'il a donné, règles unifiées appliquées et écarts aux minimums JLC, panneau (cartes admises et refusées, séparation, fichiers, options JLC à choisir), fichiers produits, `A_FAIRE_A_LA_MAIN.md`, décisions à reconsidérer (section 6), questions groupées.

## 5. Ce qui est demandé (réponses du 11.12) — liste A de départ

**Toutes les cartes**
- Uniformiser les règles (étape 1), l'architecture des fichiers, préparer Gerber JLC + plans d'implantation + BOM, nouveau rapport par carte.
- Easter eggs (étape 3), au plus NB_EASTER_EGGS par carte (décision du 15.12).
- Panneau JLC de toutes les cartes de la classe (étape 5 bis, décision du 15.12).
- Vias 0,7/0,3 partout (sauf vias d'alim plus gros justifiés).

**001**
- Ajouter des points de test +12 V et +48 V (isolation 48 V ≥ 0,6 mm, à l'écart de tout ce qu'une pointe de touche peut court-circuiter).
- Le PCB a été modifié après les Gerbers du 10.12 (« à cause du DRC ») : DRC complet puis nouveaux Gerbers.
- Nettoyer les avertissements de sérigraphie (76) : Nathanaël a dit qu'il allait modifier la sérigraphie ; fais-le par le MCP s'il ne l'a pas déjà fait (compare au fichier).
- BOM : D3 = Farnell 2763057 (le xlsx dit 2793057) ; F3 = stock école.
- Textes « BACNAT - 27.11.2026 » et « 001_Contrôleur_PWM V1 » : gardés.
- Ne pas changer les fusibles ni le schéma de puissance (valeurs fixées par les tests).

**002**
- Ajouter le plus possible de points de test (voir étape 1).
- Ne PAS corriger les notes du schéma (« F1 : 150 mA », « QUAND TU CONTINUE LIS LE IDEE.MD ») : refus de Nathanaël. Les lister en INFO seulement.
- Texte « BACNAT - 03.12.2026 » et « V1 » : gardés.

**003**
- Passer les 64 segments de 0,3 mm à ≥ 0,381 mm (0,508 mm là où la place le permet).
- Nouveaux Gerbers (« à modifier »).
- Renommer le projet, le texte cuivre et la sérigraphie (étape 4).
- F1 250 mA et F2 500 mA : gardés (décision aux tests).
- Points de test du jeu minimal.

**004**
- Ajouter le pont de soudure JP2 en série avec R5 120 Ω (même empreinte que les autres esclaves), ouvert par défaut.
- Vias 0,6/0,3 → 0,7/0,3 en gardant ≥ 1,0 mm entre centre du via et bord de pastille.
- Nettoyer les 33 avertissements de sérigraphie.
- Texte « V1.0 NATBAC 11.12.2026 » → format unifié avec `BACNAT`.
- Marqueur NC de U3.5 : à effacer (par le MCP si possible, sinon `A_FAIRE_A_LA_MAIN.md`).
- DRC avec les règles JLC relues, puis premier export Gerber.
- Points de test du jeu minimal.

**Ne pas faire (décidé par Nathanaël le 11.12)** : pas de capteur d'angle ni d'entrée analogique sur le 004 ; pas d'ENA ; pas de fin de course matérielle ; pas de changement de JP1 (défaut 2-3 bus sur 002 et 004) ; pas de chemin matériel d'arrêt d'urgence supplémentaire sur les cartes (le coup-de-poing est câblé en série hors carte) ; pas de 4e relais sur le 002.

## 6. Décisions à reconsidérer (à documenter dans les rapports, PAS à modifier)
Ce sont des choix de Nathanaël que Claude juge risqués le 11.12. L'agent de la carte concernée vérifie avec des chiffres et des sources (fiches, manuels) et classe en INFO « décision à reconsidérer » ou en MAJEUR si le chiffre le justifie. Aucune modification de conception.
1. **003 — arrêt d'urgence non sûr par défaut** : sans alimentation ou PIC en reset, la boucle K6/K7 reste fermée (moteur autorisé). Atténuation déclarée : coup-de-poing matériel en série + watchdog firmware. Vérifier l'état de repos réel de K6/K7 dans le schéma et chiffrer le scénario « 12 V du bus perdu ».
2. **002 — inversion avant/arrière en roulant pour freiner plus vite** : vérifier dans le manuel du contrôleur Miromax BAC-0501 ce qu'il fait si on inverse le sens en mouvement (courant, protection, freinage par inversion), et les contacts du G6S-2F.
3. **001 — F2 T1,6 A sur le 12 V du bus contre 5 esclaves à 500 mA max (2,5 A)** : chiffrer la consommation réelle prévue, comparer au courant admissible du contact RJ12 (Amphenol 54601, 2 contacts en parallèle) et du câble. Ne pas changer F2.
4. **Câbles RJ12 « droits 1↔1 faits à la main »** : un câble plat serti pareil des deux côtés est croisé (1↔6, 3↔4), donc A/B permutés. Ajouter au rapport du 001 un schéma de sertissage et un test de continuité. Vérifier que les 4 cartes ont le même brochage RJ12.
5. **004 — prise d'origine sans capteur « par la montée du courant en butée »** : le 004 ne mesure aucun courant ; seul ALM du CL86T remonte au PIC. Vérifier dans le manuel du CL86T (driver en boucle fermée) si une erreur de suivi en butée déclenche ALM, et chiffrer le couple appliqué à la direction en butée. Les butées logicielles du firmware dépendent de cette origine.
6. **003 — contacts des relais** : tension et courant des phares et de la boucle d'urgence non chiffrés (« oui » sans valeur) ; comparer aux valeurs de la fiche Omron G6S-2F.
7. **RB2/INT2 du 003** : lire dans la fiche PIC18F45K22 (DS40001412) si l'entrée est ST ou TTL ; conclure sur l'anti-rebond.

## 7. Fin
Ta dernière réponse (lue par Nathanaël) : verdict par carte en une ligne (commandable ou non), le nombre de corrections faites / proposées / à la main / non corrigées, les chemins de `SYNTHESE.md`, des 4 rapports, des Gerbers et du panneau, puis les questions groupées. Rien d'autre.
