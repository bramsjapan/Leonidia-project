# Leonida 0.1 • prototype solo pour VISE

Ce script crée un registre immobilier de test. Chaque bien est un point choisi à pied par le joueur. Il ne détecte pas les maisons et ne change ni portes, ni intérieurs, ni argent GTA. Budget initial de 200 000 $ commun à toutes les parties de cette installation. Choix de test modifiables dans le script avant la première utilisation. La revente rend 80 % du prix. La villa coûte 185 000 $, le studio 45 000 $ et la maison 125 000 $.

## Premier essai
1. Jeu fermé, sauvegarder les données du jeu et le dossier scripts. Utiliser une installation solo de VISE déjà fonctionnelle avec vise-luau, overlay et enable_luau_watch = true. Le support des DLL seul ne suffit pas. Aucune DLL fournie.
2. Copier uniquement scripts/Leonida.luau dans le dossier scripts du lanceur. Garder le nom du fichier. Aucun autre fichier à remplacer. En cas de conflit clavier, modifier F9 et NUMPAD dans le script.
3. En exploration libre, à pied, activer Verr Num et ouvrir avec F9. Ne pas utiliser dans un menu ou pendant une mission. Les touches restent accessibles au jeu. Sans panneau visible, ne pas continuer. Chercher Leonida dans vise.log.
4. Devant une porte, appuyer deux fois sur 7 du pavé numérique. Les entrées doivent être espacées de 8 m. Pour changer le point d'un bien non acheté, répéter ailleurs.
5. À 3 m maximum, presser deux fois 5 pour acheter. Confirmer dans les 300 ticks du script. F9 annule et ferme. Le studio laisse 155 000 $. Les touches 4 et 6 changent de bien.
6. Quitter et relancer, vérifier le statut et le solde. Revenir au studio et presser deux fois 5 pour revendre. Solde attendu de 191 000 $. Le panneau indique la distance et les coordonnées.
7. Pour désactiver, jeu fermé, déplacer Leonida.luau hors de scripts. Pour recommencer, mettre également de côté scripts/.data/Leonida.json si présent. Ne pas effacer le dossier .data entier.

## Développement
Références consultées sur la branche main de https://github.com/letilav0/VISE (docs/luau-cookbook.md et plugins/luau/README.md). Cible envisagée VODKA 0.8.1, version locale à confirmer. Aucune validation sur ce lanceur ni dans GTA. API utilisées uniquement pour lire la position, afficher le panneau et stocker le registre.

Depuis la racine, lancer python tests/run.py /chemin/vers/luau avec le CLI Luau ou python tests/run.py sur Linux avec liblua5.4.so.0. Le banc simule VISE en mémoire. Aucun accès au jeu. Il ne vérifie ni la sérialisation disque réelle, ni les raccourcis physiques, ni le rendu. Le premier test réel doit vérifier les coordonnées, le panneau et la persistance avant de définir un catalogue fixe. Les portes et les transactions du jeu nécessitent une intégration séparée.
