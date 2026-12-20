# Pourquoi le serveur MCP KiCad n'était pas chargé le 16.12.2026

## FAITS
- Aucun outil `mcp__kicad__*` dans la session (recherche d'outils « kicad » : 0 résultat) ; le serveur n'est même pas listé en échec de connexion.
- Le serveur est déclaré dans `C:\Users\Student\.claude\settings.json`, clé `mcpServers` (`node C:\Users\Student\Documents\KiCAD-MCP-Server-stable\dist\index.js`, variables `PYTHONPATH`, `KICAD_PYTHON`, `NODE_ENV`, `LOG_LEVEL`). Le fichier `dist\index.js` existe (3 374 octets, 09.12.2026).
- `C:\Users\Student\.claude.json` ne contient aucune entrée « kicad » ; aucun `.mcp.json` trouvé sous `N:\A_EPTM` (4 niveaux).
- Documentation Claude Code (https://code.claude.com/docs/en/mcp.md, tableau des portées) : les serveurs MCP se déclarent en portée *user* ou *local* dans `~/.claude.json`, ou en portée *project* dans `.mcp.json` à la racine du projet. `~/.claude/settings.json` n'y est pas donné comme emplacement de serveurs.

## HYPOTHÈSE
La déclaration dans `settings.json` est ignorée. Que ce fichier lise la clé `mcpServers` : NON VÉRIFIÉ (la doc ne le dit pas).

## RECOMMANDATION (à faire par Nathanaël avant la session de corrections)
1. Dans le panneau Claude Code de VS Code : taper `/mcp`, bouton « Add server » (nom `kicad`, transport stdio, commande `node`, argument le chemin de `dist\index.js`, les 4 variables d'environnement, portée *user*). Source : https://code.claude.com/docs/en/vs-code-guide.md, section « Connect to external tools with MCP ».
2. Ou en ligne de commande (syntaxe documentée, non exécutée ici ; garder une option entre `--env …` et le nom du serveur) :
   `claude mcp add --scope user --transport stdio --env PYTHONPATH=<…> --env KICAD_PYTHON=<…> --env NODE_ENV=production --env LOG_LEVEL=info kicad -- node "C:\Users\Student\Documents\KiCAD-MCP-Server-stable\dist\index.js"`
3. Ouvrir une **nouvelle conversation**, taper `/mcp` et vérifier que `kicad` est « Connected » avant de relancer la consigne (phase CORRECTION).

Les sous-agents héritent des outils MCP de la conversation principale (https://code.claude.com/docs/en/sub-agents.md). Pour les agents d'un Workflow : NON VÉRIFIÉ dans la doc.

Rien n'a été modifié dans la configuration de Claude Code le 16.12.

## Mise à jour du 16.12.2026 à 11:15 — serveur ajouté (à la demande de Nathanaël)
- Source : `C:\Users\Student\AppData\Local\Claude-Data\claude_pzs8sxrjxfjjc\claude_desktop_config.json`, entrée `mcpServers.kicad` (lecture seule).
- Sauvegarde : `C:\Users\Student\.claude.json.bak-2026-12-16_1114` (197 712 octets, taille identique).
- Commande : `claude mcp add-json --scope user kicad <JSON identique à la source>` → « Added stdio MCP server kicad to user config » (2e tentative ; la 1re, par l'entrée standard, est refusée depuis une session Claude Code).
- Vérification : `claude mcp get kicad` → portée User, « Connected » ; commande, arguments et variables identiques à la source.
- Les outils `kicad` n'apparaissent pas dans la session en cours : il faut fermer puis rouvrir Claude Code (nouvelle conversation), taper `/mcp`, puis faire un seul appel en lecture seule à `get_backend_state`.
