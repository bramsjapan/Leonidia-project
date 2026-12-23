# Leonida Immobilier

Projet expérimental pour le mode solo de GTA VI. L’objectif est de pouvoir acheter une maison, y entrer, déplacer les meubles du jeu et retrouver l’aménagement après avoir quitté la partie.

## Reprendre le projet avec ou sans IA

**[Lire le dossier de reprise](https://github.com/bramsjapan/Leonidia-project/blob/main/REPRISE.md)** · [Instructions pour les agents](AGENTS.md) · [Contribuer](CONTRIBUTING.md)

Le développement immobilier se poursuit sur **[A2 autonome](https://github.com/bramsjapan/Leonidia-project/tree/native/autonome/native/standalone)**. Le menu, la position et un achat sur budget local ont été observés en solo. La prochaine étape est de valider un intérieur praticable et un aller-retour par le seuil. Le menu de repérage [Toolz](https://github.com/bramsjapan/Leonidia-project/tree/native/toolz/toolz) est facultatif. Les prototypes ont leurs propres branches.

### Message à copier dans une nouvelle conversation

> Reprends Leonida Immobilier en français depuis https://github.com/bramsjapan/Leonidia-project. Lis AGENTS.md et https://github.com/bramsjapan/Leonidia-project/blob/main/REPRISE.md, puis vérifie les branches et les PR ouvertes. Identifie la dernière base immobilière testée, les limites et la prochaine tâche. Continue depuis l’existant en préservant A2 et les sauvegardes. Préviens-moi avant toute installation ou tout lancement du jeu.

## Historique • version 0.6 avec Mod SDK

Les instructions ci-dessous concernent la 0.6. Pour compiler A2, suivre [le guide autonome](https://github.com/bramsjapan/Leonidia-project/blob/native/autonome/native/standalone/README.md).

Avec Mod SDK, le menu de Leonida propose un repère immobilier à Bayside Apartment, la calibration d’une porte sur place, l’achat avec un budget local et la manipulation expérimentale d’un meuble existant. Ouvrir le [guide du module](native/README.md) pour le parcours complet. Aucun navigateur nécessaire en jeu.

Le point de repère est approximatif. La DLL seule sous VODKA exécute uniquement ses autotests. Le chargeur Mod SDK est séparé. Les interactions avec la carte et les objets ont été vérifiées sur un hôte simulé et restent à tester en jeu. Le module ne déverrouille aucune porte, ne crée aucun meuble et ne débite pas le portefeuille GTA. Les plans sont enregistrables séparément. Le déplacement physique reste temporaire.

### Compilation et atelier hors jeu facultatif

Sur Linux avec Zig 0.13.0 et Python 3.12, utiliser la commande suivante depuis la racine.

```sh
sh native/build.sh
```

Ouvrir `native/out/Leonida-Visite.html` dans un navigateur. Utiliser « Session » pour garder les achats fictifs et le mobilier ou « Plan JSON » pour les plans et les favoris. Le même code C de placement et de visite est compilé pour le navigateur et Windows x64.

## Code et données

- `native/` regroupe le moteur partagé, les adaptateurs et les tests disponibles sur la branche consultée.
- `archives/v01` contient le prototype Luau avec VISE et un simulateur.
- `archives/v02` contient le test de chargement Windows sans dépendance de modding.
- `v03` contient la première version de l’atelier partagé et le catalogue.
- `CONTRIBUTING.md` décrit les tâches indépendantes et les critères de validation.

Les 4 774 références (dont 420 classées comme mobilier) proviennent du [catalogue communautaire VISE](https://github.com/letilav0/VISE/blob/8356152168e12b986cc3365651f4fd9e9b44b514/plugins/vise-menu/src/extra_catalog_data.hpp), dérivé de [Kerosene](https://github.com/ACDevkit/Kerosene/tree/61d9170). Conserver les notices [VISE](v03/VISE-LICENSE) et [Kerosene](v03/Kerosene-LICENSE). Ce sont des identifiants candidats, sans garantie de disponibilité sur une version donnée. Aucun modèle ni texture du jeu n’est distribué.

Projet indépendant, sans affiliation avec Rockstar Games.

