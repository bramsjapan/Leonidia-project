# Leonida Immobilier

Projet expérimental pour le mode solo de GTA VI. L’objectif est de pouvoir acheter une maison, y entrer, déplacer les meubles du jeu et retrouver l’aménagement après avoir quitté la partie.

**État initial** • L’atelier fonctionne hors jeu. Le chargement sur VODKA, l’accès au personnage, les achats avec l’argent du jeu et l’apparition des objets restent à valider. Ce dépôt fournit les sources et les tests. Il ne contient aucun fichier du jeu.

## Essayer l’atelier

Depuis la racine, avec Zig 0.13.0 et Python 3.12 sur Linux, exécuter les commandes suivantes.

```sh
cd v03
sh build.sh
```

Ouvrir ensuite `Leonida-Atelier.html` dans un navigateur. Choisir un bien et une référence, déplacer ou tourner le symbole et exporter le plan en JSON avant de fermer. Le plan est fictif et les silhouettes sont schématiques. Le même module de placement C est compilé pour le navigateur et pour Windows x64.

Pour vérifier la DLL hors jeu, installer pefile 2024.8.26 et Unicorn 2.1.4 dans un environnement Python isolé, puis lancer `python3 verify.py exemple.json` depuis v03. Une émulation réussie ne valide pas le jeu.

## Code et données

- `archives/v01` contient le prototype Luau avec VISE et un simulateur.
- `archives/v02` contient le test de chargement Windows sans dépendance de modding.
- `v03` contient la première version de l’atelier partagé et le catalogue.
- `CONTRIBUTING.md` décrit les tâches indépendantes et les critères de validation.

Les 4 774 références (dont 420 classées comme mobilier) proviennent du [catalogue communautaire VISE](https://github.com/letilav0/VISE/blob/8356152168e12b986cc3365651f4fd9e9b44b514/plugins/vise-menu/src/extra_catalog_data.hpp), dérivé de [Kerosene](https://github.com/ACDevkit/Kerosene/tree/61d9170). Conserver les notices [VISE](v03/VISE-LICENSE) et [Kerosene](v03/Kerosene-LICENSE). Ce sont des identifiants candidats, sans garantie de disponibilité sur une version donnée. Aucun modèle ni texture du jeu n’est distribué.

Projet indépendant, sans affiliation avec Rockstar Games.
