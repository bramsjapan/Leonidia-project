# Leonida A1 · Prototype autonome pour Windows x64

**État expérimental.** Le [test Windows x64 sur GitHub Actions](https://github.com/bramsjapan/Leonidia-project/actions/runs/50986687417) a réussi sur le commit `7adcea8`. Le banc a vérifié le filtre de nom d’hôte, les 4 774 références, les modifications, l’annulation, la récupération des plans, le rendu hors écran et le chargement de la DLL. En local, Smart App Control a refusé la DLL non signée lors du premier essai (CodeIntegrity 3077 et 3118). Aucun essai sous VODKA ou en jeu. Garder les protections Windows actives.

## Périmètre

Cette branche conserve la [version 0.6 avec Mod SDK](../README.md). La cible A1 utilise directement le cœur C de Leonida, le catalogue et les sauvegardes à deux copies. Elle ne charge ni Mod SDK ni VISE. Aucun fichier du jeu ou du SDK tiers à installer pour compiler.

Le panneau est dessiné par Windows dans le processus hôte et rattaché à sa fenêtre active. Aucun exécutable d’interface séparé. Il reste à vérifier sa visibilité en mode fenêtré sans bordure. Le plein écran exclusif peut le masquer. A1 ne lit pas la mémoire du jeu. Les trois biens et leurs prix sont locaux. Les objets affichés sont des repères sur plan. L’argent du personnage, les intérieurs, le téléphone, les icônes de carte et les objets physiques ne sont pas reliés.

## Construire et vérifier

Dans le dossier native sous Windows avec Python 3.11+ et Zig 0.13.0 dans le PATH, exécuter `python build_standalone.py`. La variable ZIG accepte aussi le chemin du compilateur portable. Ce script lance uniquement le banc isolé, sans démarrer le jeu. Il dépose la DLL dans `out/Leonida-A1.dll` après succès. Un échec laisse la copie de diagnostic `out/failed-build.dll` hors distribution. Ne pas installer cette copie.

Le banc exerce le code C des commandes, du stockage et du rendu hors écran. Il charge également la DLL pour vérifier les autotests et les exports hors jeu. Ces contrôles ne valident pas la fenêtre réelle, le clavier ou le jeu.

## Parcours prévu après validation du chargement

Une seule DLL dans le dossier des mods natifs de VODKA, sans autre version de Leonida. La touche Accueil ouvre et ferme le panneau. Le changement de fenêtre le ferme. Les commandes restent visibles par le jeu, qui ne se met pas automatiquement en pause. Arrêter le test en cas de conflit.

- Haut et bas pour choisir une ligne, gauche et droite pour en changer la valeur.
- Page précédente et suivante pour avancer de dix modèles sur la ligne Référence. Le catalogue est découpé en pages de catégories.
- Entrée pour les actions. Confirmer sous cinq secondes avec une seconde pression pour remplacer, retirer, enregistrer ou recharger.
- Les plans de 10 × 8 m acceptent 64 objets chacun. Pas de 5 cm et rotation de 15°. Les points identiques sont refusés. Les dimensions et les collisions physiques restent à valider.
- Enregistrement manuel à côté de la DLL dans Leonida-Plan-A.lnd et Leonida-Plan-B.lnd. Rechargement explicite. Les fichiers de la version 0.6 restent séparés.

Ne publier ni sauvegarde, ni journal local, ni binaire dans le dépôt. Conserver les licences du catalogue dans toute future distribution.
