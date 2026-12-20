# Liste des tâches — session du 2026-12-16 (agent principal)

Légende : FAIT · EN COURS · À FAIRE · NON FAIT (cause)

| Étape | Tâche | 001 | 002 | 003 | 004 | Commun |
|---|---|---|---|---|---|---|
| 0 | Version Claude Code, MCP, kicad-cli, Python, pyflakes | | | | | FAIT (MCP KiCad ABSENT ; pyflakes 4.0.3 installé ; kicad-cli 10.0.8) |
| 0 | Absence de `*.lck` | FAIT (0) | FAIT (0) | FAIT (0) | FAIT (0) | |
| 0 | Comparaison tailles/dates avec constats du 11.12 | NON FAIT (fichier constats absent) | idem | idem | idem | |
| 0 | Sauvegarde générale vérifiée | | | | | FAIT `_sauvegardes\2026-12-16_1020_avant_agents` |
| 0 | Netlist schéma ↔ PCB de départ (`netcompare.py`, remplace `kicadnet.py` absent) | FAIT 0 diff | FAIT 0 diff | FAIT 0 diff | FAIT 0 diff | |
| 0 | ERC/DRC de référence (kicad-cli, copies COORD) | FAIT | FAIT | FAIT | FAIT | |
| 1 | Recherche JLC (pages relues + vérif. indépendante) | | | | | FAIT (302 valeurs confirmées) |
| 1 | REGLES_UNIFIEES.md | | | | | FAIT |
| 1 | ARCHITECTURE.md | | | | | FAIT |
| 1 | CHOIX_MODELES.md | | | | | FAIT (avis advisor à ajouter) |
| 1 | Avis advisor sur règles + choix | | | | | FAIT |
| 2 | Audit (lecture seule) | FAIT (Opus) | FAIT (Opus) | FAIT (Opus) | FAIT (Opus) | |
| 2 | PLAN_CORRECTIONS.md + avis advisor | | | | | FAIT (sans 2e avis advisor : limite d'usage) |
| 3 | Corrections sous jeton MCP | NON FAIT (MCP absent) | NON FAIT | NON FAIT | NON FAIT | |
| 4 | Renommage 003 | | | NON FAIT (dépend de 3) | | |
| 5 | Gerbers JLC, implantation, BOM | NON FAIT (consigne : MCP absent → audit + rapports seulement) | idem | idem | idem | |
| 5 bis | Panneau : admissibilité (lecture seule) | | | | | FAIT |
| 5 bis | Panneau : fichiers | | | | | NON FAIT (KiKit absent ; cartes non finales) |
| 6 | Revue croisée des audits | NON FAIT (limite d'usage) | idem | idem | idem | |
| 7 | Rapport PDF + MD par carte | FAIT | FAIT | FAIT | FAIT | |
| 7 | SYNTHESE.md + copie rapports | | | | | FAIT |
