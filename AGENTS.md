# Leonida Immobilier • instructions de reprise

Ce dépôt public est le point de passage entre personnes, comptes et assistants. Répondre en français. Aucune conversation antérieure ni mémoire privée n’est nécessaire. Le dépôt ne donne pas accès à une machine Windows, à ses sauvegardes ou à des autorisations d’installation.

## Avant de coder

1. Lire [REPRISE.md sur main](https://github.com/bramsjapan/Leonidia-project/blob/main/REPRISE.md), même si la branche courante est différente. Dans un clone à jour, utiliser `git show origin/main:REPRISE.md`. Consulter aussi [CONTRIBUTING.md sur main](https://github.com/bramsjapan/Leonidia-project/blob/main/CONTRIBUTING.md).
2. Vérifier la branche, les modifications locales, les dernières révisions distantes et les [demandes de fusion ouvertes](https://github.com/bramsjapan/Leonidia-project/pulls). Si le code a avancé, comparer avec les jalons du guide. Préserver le travail local et les anciennes versions. Ne pas forcer une réinitialisation ou une fusion.
3. Pour l’immobilier, partir de la suite de **A2** sur `native/autonome` tant que la [PR #3](https://github.com/bramsjapan/Leonidia-project/pull/3) reste ouverte. Lire [le guide A2](https://github.com/bramsjapan/Leonidia-project/blob/native/autonome/native/standalone/README.md) et les tests associés. Le guide `native/README.md` décrit la 0.6 historique. Pour Toolz uniquement, voir [PR #4](https://github.com/bramsjapan/Leonidia-project/pull/4).
4. Indiquer en quelques lignes la base choisie, ce qui a été réellement testé et le prochain critère de réussite. Continuer le travail demandé sans faire répéter les informations documentées. En cas de manque d’accès, dire précisément ce qui manque et avancer sur les tâches indépendantes.

## Décisions à conserver

- Solo uniquement. Priorité à une première propriété accessible, achetable au seuil, aménageable et persistante. Réutiliser le code existant. Garder l’interface dans le jeu, sans ajouter d’application externe.
- A2 fonctionne sans Mod SDK ni ViceHook. Conserver cette possibilité. Isoler toute nouvelle dépendance et expliquer son intérêt avant adoption. Le blocage de Toolz ne bloque pas l’immobilier.
- Ne pas remplacer l’ancien bien enregistré par le candidat Soleil. Travailler avec des données synthétiques ou une session de test séparée. Ne jamais présenter le budget local comme l’argent du jeu.
- Prévenir le propriétaire avant toute installation ou tout lancement du jeu. Sans autorisation, rester en lecture seule sur l’installation locale. Ne pas modifier les originaux, contourner les protections Windows, ajouter d’exclusion antivirus ou envoyer un fichier à un tiers.
- Dépôt public. Exclure fichiers du jeu, DLL, ASI, sauvegardes, journaux bruts, chemins personnels, identifiants et secrets. Vérifier le diff, y compris les fichiers non suivis. Garder les attributions et licences.

## À chaque passage de relais

Une branche et une PR par tâche. Tester uniquement ce que la modification justifie. Séparer simulation, émulation, chargement Windows et preuve en jeu. Consigner le commit du code, les tests, les limites et la prochaine action dans la PR. Reporter les changements de cap et les résultats confirmés dans la version de `REPRISE.md` sur `main` via une modification documentaire. Si la publication est impossible, remettre le diff et préciser ce qui reste local. Ne jamais annoncer une publication avant vérification.
