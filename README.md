# Leonida Immobilier

Projet expérimental pour le mode solo de GTA VI. L’objectif est de pouvoir acheter une maison, y entrer, déplacer les meubles du jeu et retrouver l’aménagement après avoir quitté la partie.

## Version 0.5 • plans, relevés et sauvegarde locale

Le [guide de la version 0.5](native/README.md) explique comment simuler un achat sur place, changer un meuble en conservant sa position, déplacer les objets et reprendre un plan. Le navigateur conserve deux copies locales si le stockage est autorisé. L’export de session permet de changer de navigateur.

Sur PC, le menu facultatif peut relever le mobilier dans le plan, utiliser les dimensions disponibles pour repérer les chevauchements et enregistrer une session de test. L’import par bien conserve la porte et le budget. **Avec VODKA seul, la DLL exécute uniquement un autotest sans menu.**

Les vérifications portent sur le navigateur, un hôte simulé et l’émulation du code x64. Le chargement sur VODKA et les lectures du jeu attendent un essai sur PC. Aucune porte déverrouillée, aucune écriture de sauvegarde GTA, aucun débit réel et aucune création de meuble dans le monde.

### Démarrage rapide

Sur Linux avec Zig 0.13.0 et Python 3.12, utiliser la commande suivante depuis la racine.

```sh
sh native/build.sh
```

Ouvrir `native/out/Leonida-Visite.html` dans un navigateur. Utiliser « Session » pour garder les achats fictifs et le mobilier ou « Plan JSON » pour les plans et les favoris. Le même code C de placement et de visite est compilé pour le navigateur et Windows x64.

## Code et données

- `native/` contient le code actuel, le menu facultatif et les tests.
- `archives/v01` contient le prototype Luau avec VISE et un simulateur.
- `archives/v02` contient le test de chargement Windows sans dépendance de modding.
- `v03` contient la première version de l’atelier partagé et le catalogue.
- `CONTRIBUTING.md` décrit les tâches indépendantes et les critères de validation.

Les 4 774 références (dont 420 classées comme mobilier) proviennent du [catalogue communautaire VISE](https://github.com/letilav0/VISE/blob/8356152168e12b986cc3365651f4fd9e9b44b514/plugins/vise-menu/src/extra_catalog_data.hpp), dérivé de [Kerosene](https://github.com/ACDevkit/Kerosene/tree/61d9170). Conserver les notices [VISE](v03/VISE-LICENSE) et [Kerosene](v03/Kerosene-LICENSE). Ce sont des identifiants candidats, sans garantie de disponibilité sur une version donnée. Aucun modèle ni texture du jeu n’est distribué.

Projet indépendant, sans affiliation avec Rockstar Games.
