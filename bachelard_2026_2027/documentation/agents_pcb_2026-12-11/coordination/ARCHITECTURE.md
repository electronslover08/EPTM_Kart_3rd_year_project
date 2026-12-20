# Architecture commune des dossiers de cartes — 2026-12-16

## Arborescence cible (imposée, reprise de 001–003)

```
NNN_<Nom>\
  Projet KICAD 10.0\NNN_<Nom>\        (001 : …\001_Controlleur_PWM\, inchangé)
  idées\idees.md
  Documents\
    Gerber_JLC\AAAA-MM-JJ\            (Gerber + perçage + zip + LISEZMOI.txt)
    Implantation\                     (plans d'implantation PDF + liste par face)
    BOM\NNN_Liste_Composants.xlsx
    Images\                           (rendus utilisés par les rapports)
  Rapport_NNN_<Nom>_AAAA-MM-JJ.pdf    (+ copie dans RACINE\rapports\)
```

Écarts acceptés : orthographe `001_Controlleur_PWM` (chemin repris par le dépôt GitHub et les rapports) ; anciens dossiers `Documents\Gerber_Eurocircuits\` (historique) laissés en place ; dossiers `_sauvegarde_*`, `_avant_*`, `.history` laissés en place.

## État relevé le 16.12.2026 (FAITS, `Get-ChildItem` sans `*-backups`)

| Élément cible | 001 | 002 | 003 | 004 |
|---|---|---|---|---|
| `Projet KICAD 10.0\NNN_<Nom>\` | oui | oui | oui (PCB en minuscules : `003_contrôleur_phares_aileron.kicad_pcb`) | oui |
| `idées\idees.md` | **non** : `idées\idees.docx` | oui | oui | oui (199 octets) |
| `Documents\` | oui | oui | oui | **absent** |
| `Documents\Gerber_JLC\` | absent | absent | absent | absent |
| `Documents\Implantation\` | absent | absent | absent | absent |
| `Documents\BOM\NNN_Liste_Composants.xlsx` | **non** : `Documents\Liste_Composants.xlsx` | absent (aucun xlsx dans la carte) | absent | absent |
| `Documents\Images\` | absent | absent | **non** : `_rapport_2026-12-10_images\` à la racine de la carte | absent |
| Rapport à la racine de la carte | **non** : `Documents\Rapport_001_Controlleur_PWM.pdf` | oui (3 PDF anciens) | oui (3 PDF anciens) | aucun |
| Copie du rapport dans `RACINE\rapports\` | oui (ancien) | oui (anciens) | oui (anciens) | aucun |

## Table « ancien chemin → nouveau chemin » (pour le skill GitHub de Nathanaël)

Chemins relatifs à `RACINE\Conceptions électroniques\`. Statut au 16.12.2026 : **rien n'a été déplacé** (MCP KiCad absent → étapes 3 à 5 non exécutées ; voir SYNTHESE.md). Les lignes « créé » désignent des fichiers nouveaux, rien n'est retiré.

| N° | Ancien chemin | Nouveau chemin | Nature | Statut 16.12 |
|---|---|---|---|---|
| 1 | `003_Contrôleur_Phares_Aileron\` | `003_Contrôleur_Phares_Aileron_Urgence\` (ancien dossier déplacé tel quel dans `_archives\2026-12-16\003_Contrôleur_Phares_Aileron\`, 2 527 fichiers / 131 143 748 o) | renommage de projet (étape 4, 003-A10) | **FAIT 16.12.2026 21:23–21:28** : copie robocopy sans `*-backups` (2 461 fichiers / 59 484 957 o, 2 461/2 461 SHA-256 identiques), puis ancien dossier archivé (voir `003\correction.md` § Renommage) |
| 2 | `…\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` | `…\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron_Urgence\` | renommage du dossier projet | **FAIT** 16.12.2026 |
| 3 | `…\003_contrôleur_phares_aileron.kicad_pcb` (casse déjà `003_Contrôleur_…` depuis S3) | `…\003_Contrôleur_Phares_Aileron_Urgence.kicad_pcb` | renommage (casse unifiée avec `.kicad_pro`) | **FAIT** 16.12.2026 (PCB SHA `B8BC585E…66EA`, contenu identique, ordre de 210 blocs `zone` seulement) |
| 3 bis | `…\003_Contrôleur_Phares_Aileron.kicad_pro` / `.kicad_sch` / `.kicad_prl` / `.kicad_dru` | `…\003_Contrôleur_Phares_Aileron_Urgence.*` (`Relais.kicad_sch`, tables et `lib_*` inchangés ; `.dsn` et `_drc_violations.json` gardent l'ancien nom, obsolètes) | renommage | **FAIT** 16.12.2026 ; reste à la main : un enregistrement Eeschema (129 instances `(project …)` encore sur l'ancien nom) puis F8 dans Pcbnew (39 `sheetfile`) |
| 4 | `001_Controlleur_PWM\Documents\Liste_Composants.xlsx` (conservé) | `001_Controlleur_PWM\Documents\BOM\001_Liste_Composants.xlsx` (nouvelle version, D3 = 2763057) | créé | NON FAIT (étape 5) |
| 5 | — | `NNN_<Nom>\Documents\BOM\NNN_Liste_Composants.xlsx` pour 002, 003, 004 | créé | NON FAIT (étape 5) |
| 6 | — | `NNN_<Nom>\Documents\Gerber_JLC\AAAA-MM-JJ\` | créé | NON FAIT (étape 5) |
| 7 | — | `NNN_<Nom>\Documents\Implantation\` | créé | NON FAIT (étape 5) |
| 8 | `003_Contrôleur_Phares_Aileron\_rapport_2026-12-10_images\` (conservé) | `…\Documents\Images\` (copie) | proposé | PROPOSÉ |
| 9 | `001_Controlleur_PWM\idées\idees.docx` (conservé) | `001_Controlleur_PWM\idées\idees.md` (conversion texte) | proposé | PROPOSÉ |
| 10 | — | `NNN_<Nom>\Rapport_NNN_<Nom>_2026-12-16.pdf` + `RACINE\rapports\` | créé | voir SYNTHESE.md (rapports d'audit de cette session) |
| 11 | — | `RACINE\_agents_pcb_2026-12-11\` (PACK) | créé le 16.12 (le dossier n'existait pas) | FAIT |
| 12 | — | `Conceptions électroniques\_sauvegardes\2026-12-16_1020_avant_agents\` | sauvegarde générale | FAIT (807 fichiers, 74 473 429 octets, vérifiée) |
