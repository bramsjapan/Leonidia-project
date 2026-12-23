# Reprendre Leonida Immobilier

**Point de situation du 23 décembre 2026** · [Dépôt](https://github.com/bramsjapan/Leonidia-project) · [Instructions](AGENTS.md) · [Contributions](CONTRIBUTING.md) · [PR ouvertes](https://github.com/bramsjapan/Leonidia-project/pulls)

## En une minute

Le projet vise un mod immobilier en français, jouable directement dans GTA VI en solo. La priorité est de réussir un parcours complet sur **une seule maison**. Le joueur découvre une offre au seuil, confirme l’achat une fois, entre, déplace un meuble, ressort, redémarre et retrouve son bien et son aménagement.

**Base de travail actuelle** — [A2 sur native/autonome](https://github.com/bramsjapan/Leonidia-project/tree/native/autonome). Le menu A2 a fonctionné en jeu. Le solde est fictif et le plan est une représentation locale. L’achat ne déverrouille aucune porte. **Prochaine décision** — vérifier si la maison au soleil dispose d’un intérieur praticable. Ne pas attendre le déblocage de Toolz pour avancer.

Pour passer la main, envoyer ce texte avec le lien du dépôt.

> Reprends Leonida Immobilier en français depuis https://github.com/bramsjapan/Leonidia-project. Lis AGENTS.md et REPRISE.md sur main. Compare les branches, les PR et les tests aux jalons documentés. Pour l’immobilier, reprends la suite de A2, sans repartir de la 0.6. Dis-moi ce qui fonctionne déjà, ce qui reste à prouver et quelle étape tu vas traiter. Continue sur la première maison fonctionnelle. Garde les versions et sauvegardes, sans interface externe ni modification des originaux. Préviens-moi avant toute installation ou tout lancement du jeu. Documente la suite sur GitHub.

## 1. Choisir la bonne branche

Les liens de commit figent les versions du **code**. Les branches peuvent contenir ensuite des corrections ou des commits de documentation. Vérifier les PR avant de choisir la base. Au relevé, les deux PR sont en brouillon.

| Jalon | Branche et révision du code | Usage |
| --- | --- | --- |
| 0.6 | [main au jalon 85cfccdb](https://github.com/bramsjapan/Leonidia-project/tree/85cfccdb2bd9d076bc88e2a496ce867e2488e127) | Référence historique. Adaptateur Mod SDK v1.7.1-alpha.1, essais de carte et d’objet sur hôte simulé. La DLL seule de cette version effectue les autotests. |
| A1 | [caaf059b](https://github.com/bramsjapan/Leonidia-project/tree/caaf059b8203d96540593c154c9a9affa0c5ee7b/native/standalone) | Premier prototype autonome. Conserver pour comparaison. |
| **A2** | [3c37ae3e](https://github.com/bramsjapan/Leonidia-project/tree/3c37ae3e3d849018e13934cd7d4efa8ace96d598) · [PR #3](https://github.com/bramsjapan/Leonidia-project/pull/3) | `native/autonome` vers `main`. DLL C x64 autonome pour VODKA. Aucun Mod SDK, VISE ou ViceHook requis à l’exécution. |
| Toolz T1 | [75581b90](https://github.com/bramsjapan/Leonidia-project/tree/75581b906ae09a9e3cf232d3997534157d00d8ca) · [PR #4](https://github.com/bramsjapan/Leonidia-project/pull/4) | `native/toolz` vers `native/autonome`. Outil de repérage C++ indépendant qui partage la base A2. Ne pas en faire une dépendance du mod. |

`native/atelier` correspondait à la 0.6 au relevé. `business/propriete-01` était en retard sur ce jalon. Les dossiers `archives/v01`, `archives/v02` et `v03` conservent les essais précédents. Une partie du code de `v03` est toujours utilisée.

### Reprise avec Git

Pour un nouveau poste, cloner le dépôt public puis entrer dans le dossier. Avec un clone existant, commencer par inspecter le travail local.

```sh
git clone https://github.com/bramsjapan/Leonidia-project.git
cd Leonidia-project
```

```sh
git status --short --branch
git remote -v
git fetch origin
git branch -avv
git log -5 --oneline origin/native/autonome
git diff --stat origin/main...origin/native/autonome
git diff --stat origin/native/autonome...origin/native/toolz
git show origin/main:REPRISE.md
```

Si le dépôt est propre, que la PR #3 reste ouverte et qu’aucun chantier plus récent ne couvre déjà la tâche, créer une branche dédiée. Exemple de nom proposé pour le prochain essai.

```sh
git switch -c essai/premiere-maison origin/native/autonome
```

Si la branche de travail existe, la retrouver au lieu de la recréer. Si la PR a été fusionnée, vérifier où se trouve son code et partir de la branche qui le contient. Avec une IA sans terminal, ouvrir directement les liens des branches et lire les fichiers sur la référence voulue. Un ZIP de main seul ne contient pas les deux prototypes au moment de ce relevé.

**Particularité de la session précédente.** La copie Windows de Toolz et GitHub ont reçu des commits distincts après un échec réseau de Git. Les arbres publiés avaient été comparés. Si le clone d’origine indique une divergence, comparer les fichiers via `git diff native/toolz origin/native/toolz -- toolz .github/workflows/toolz.yml` avant tout rapprochement. Préserver les changements non publiés. Le nouveau compte doit disposer de ses propres droits pour pousser, sinon travailler sur un fork ou fournir un patch.

## 2. Bilan des essais

| Niveau de preuve | Résultat et limites |
| --- | --- |
| Retour du joueur et captures A2 | Sous VODKA, le panneau s’affiche et les coordonnées changent en marchant. Une première maison est marquée « Acquis » avec 75 000 $ restants. Le joueur a signalé un enregistrement. La restauration après fermeture complète du jeu reste à confirmer. |
| [A2 sous Windows, exécution 50988626454](https://github.com/bramsjapan/Leonidia-project/actions/runs/50988626454) | Compilation x64 et chargement de la DLL dans un hôte de test. Position synthétique, catalogue, achat, portée, changement de personnage, expiration, échec disque, rechargement, revente, placement sur plan et rendu hors écran. |
| [Toolz sous Windows, exécution 51207993135](https://github.com/bramsjapan/Leonidia-project/actions/runs/51207993135) | Contrôleur simulé et chargement du vrai fichier ASI avec une API factice. La DLL ViceHook réelle et le jeu n’ont pas été exécutés dans ce test. |
| Blocage signalé | Windows a bloqué Toolz lors de l’essai local. La cause exacte de ce blocage reste à établir. Un ancien événement Code Integrity concernait A1. Les deux incidents sont distincts. A2 a ensuite fonctionné chez le joueur. |
| Exploration du joueur | Dans certaines maisons, le décor visible par la fenêtre disparaît au passage en NoClip. Le module employé et le cas précis du perron Soleil ne sont pas établis. Une illusion de profondeur, un masquage ou un intérieur chargé à la demande restent des hypothèses. |
| À démontrer | Accès intérieur après achat, sortie fiable, mobilier physique persistant, argent réel du personnage, icônes de carte, achat par téléphone et séparation durable des profils. |

La mention « Aucun essai en jeu confirmé » du [guide A2 initial](https://github.com/bramsjapan/Leonidia-project/blob/native/autonome/native/standalone/README.md) et le texte initial de la PR #3 précèdent le retour du joueur. Conserver la distinction entre ses observations et une validation complète.

## 3. Premier chantier à reprendre

**Résidence Soleil** est un nom de travail. Le repère vient de la position du personnage sur le perron, devant la porte avec une décoration murale en forme de soleil. Coordonnées monde en mètres, déjà disponibles dans `toolz/travel.h`.

| Candidat | X | Y | Z | Décision |
| --- | ---: | ---: | ---: | --- |
| Résidence Soleil | -2370.24 | -5610.80 | 4.25 | Premier repérage. La position exacte du battant, l’orientation vers l’intérieur, le sol et la sortie restent à relever. |

**Attention à la capture.** La mention « Acquis » concernait la première maison enregistrée, à 26,97 m de cette position. Le joueur souhaite l’écarter du test et la conserver. Soleil n’est donc pas déjà achetée. Le repère indicatif de Bayside Apartment correspond à un autre lieu.

### Protocole terrain

1. Préserver les deux fichiers de plan, jeu fermé. Utiliser une session de test distincte et un bien libre. Le repérage ne nécessite ni achat ni revente. Si l’environnement disponible est distant, faire avancer les tests synthétiques en attendant le relevé.
2. En solo, hors mission et à pied, vérifier que les coordonnées A2 se stabilisent devant le seuil. Regarder vers le fond de la maison. Relever un point extérieur sûr, l’axe d’entrée et, si possible, un point intérieur. Deux points alignés donnent une direction si le cap manque. Ne demander au joueur que les observations manquantes.
3. Distinguer une façade d’une pièce praticable. Vérifier sol, murs vus de l’intérieur, accès, sortie et persistance après éloignement puis retour. Une traversée en NoClip ne prouve pas l’existence de collisions. Ne pas couper le vol au-dessus du vide. Prévoir un moyen de revenir au point extérieur.
4. Si l’intérieur est praticable, déterminer si la porte est une entité manipulable ou un élément fixe. Valider une entrée et une sortie réversibles avant de les associer à l’achat. Si l’intérieur disparaît, vérifier les conditions de chargement connues. Si l’accès reste incertain, classer le candidat « à vérifier » et choisir une autre maison accessible pour valider la boucle.
5. Pour le premier prototype, afficher une offre de proximité dans le panneau A2, avec le nom du bien, le prix et une confirmation explicite. Proposer ensuite un panneau « À vendre » en jeu. Réutiliser la transaction existante et refuser l’achat d’un candidat expérimental dont l’accès n’a pas été validé.

**Travail possible sans nouvelle capture** — préparer un test de proximité avec une propriété fictive, un état « accès inconnu » et une sortie de secours simulée. Vérifier l’absence de débit sur annulation, double appui, changement de personnage, échec d’écriture ou accès indisponible. Garder la définition du candidat séparée des biens déjà enregistrés. Cette extension reste à écrire.

**Critère de réussite du premier lot** — offre visible au bon seuil, un seul débit local confirmé, entrée et sortie possibles sans NoClip, retour sur place et restauration de l’achat après redémarrage. Ensuite, placer un seul meuble, le déplacer et le retrouver après redémarrage sans doublon. Documenter séparément les résultats de chaque étape.

## 4. Se repérer dans le code

Chemins relatifs à la racine de [native/autonome](https://github.com/bramsjapan/Leonidia-project/tree/native/autonome). Le projet C inclut plusieurs fichiers `.c` directement. Utiliser le script de compilation existant pour éviter de les lier deux fois.

| Besoin | Premier fichier à lire | Points à préserver |
| --- | --- | --- |
| Chargement et commandes | `native/standalone/Leonida.c` | Sous `vodka.exe`, gestion de la fenêtre active, clavier et panneau Win32 dans le processus hôte. |
| Position et direction | `native/standalone/player.c` | Lecture locale en lecture seule. Contrôle du build, cohérence des données, suivi environ quatre fois par seconde sur la page des biens. En cas d’incompatibilité, suspendre les actions dépendant de la position. |
| Interface | `native/standalone/panel.c`, `visit_panel.c`, `plan_menu.c` | Affichage des biens, du plan et du catalogue. Préserver la navigation existante. |
| Offre et persistance de la transaction | `native/standalone/tour.c` | `tour_command` vérifie la confirmation et la position. En cas d’échec de sauvegarde après transaction, le portefeuille précédent est rétabli. |
| Métier et coordonnées | `native/visit.c`, `v03/leonida.c` | `Visit`, `CancelVisit`, `HouseState`, `Quote`, `trade`, `MoveHere`, `WorldField`. Réutiliser ces règles pour les futures interactions. |
| Plan et géométrie | `native/portable.c`, `native/plan.c`, `native/geometry.c`, `v03/layout.c` | Distinguer une position sur le plan d’un objet créé ou déplacé dans le monde. |
| Sauvegardes | `native/session.c`, `native/storage.c` | Encodage et validation, choix de la copie valide, écriture temporaire et remplacement. |
| Catalogue | `v03/catalog.json`, `native/prepare.py` | 4 774 références candidates. Les tables dans `native/out/` sont générées. Un identifiant ne prouve ni disponibilité ni collision. |
| Essais historiques | `native/plugin.c`, `native/markers.c`, `native/live.c` | Pistes de la 0.6 avec Mod SDK. Vérifier la compatibilité avant tout portage vers A2. |

### Règles à ne pas casser

- Budget partagé de 200 000 $ dans une session de test. Studio 45 000 $, maison 125 000 $, villa 185 000 $. Revente à 80 %. Aucune synchronisation avec les fonds du jeu.
- `HouseState` renvoie 0 si l’entrée est à définir, 1 si elle est en vente et 2 après achat. Une entrée acquise reste fixe. Séparation minimale de 8 m entre entrées. Offre et confirmation à 3 m maximum, délai de 12 s. Vérifier de nouveau la position et le personnage à la confirmation. Une tentative consomme l’offre.
- Chaque bien possède un plan de 10 × 8 m et 64 emplacements. Pas de 5 cm, rotation de 15° dans le menu. Entrée locale en (470, 800) cm. X positif vers la droite, Y positif vers l’extérieur, Z relatif au seuil. Le personnage regarde vers le fond lors du relevé. Les coordonnées relevées dans le monde sont en mètres.
- `Leonida-Plan-A.lnd` et `Leonida-Plan-B.lnd` sont voisins de la DLL. A1 et A2 partagent ce format LND5 de terrain (type 2, séquence, budget, trois biens et leurs plans, CRC32). Au démarrage, la dernière copie valide est chargée. Les achats et reventes sauvegardent également les plans. Après édition seule, enregistrer explicitement. `Recharger` écrase les changements non enregistrés.
- Les fichiers `Leonida-A.lnd` et `Leonida-B.lnd` de la 0.6 sont distincts. Ne pas les renommer pour les importer. Ne sérialiser aucun pointeur ou identifiant temporaire du moteur. Les profils persistants séparés restent à faire. Pour changer le format, prévoir migration, récupération, tests de lecture des anciennes copies et adaptation du lecteur Toolz.
- Conserver les notices GTAVIMap, VISE, Kerosene et celles des éventuelles dépendances redistribuées. Ne publier aucun fichier propriétaire du jeu ou profil réel.

## 5. Compiler, contrôler et diagnostiquer

### A2 sur Windows

Cible de référence Windows 11 x64, VODKA 0.8.1, jeu 1.0.2.1 (build 1794606036). Vérifier la version réellement utilisée sur le nouveau poste. Pour compiler, Python 3.11+ et Zig 0.13.0 dans le PATH, ou variable `ZIG` pointant sur ce compilateur. Les joueurs qui disposent déjà du paquet n’ont pas besoin du compilateur.

Depuis la racine de la branche A2, dans un environnement de développement autorisé, le script construit puis **exécute un hôte de test Windows**. Il ne lance pas le jeu.

```powershell
python native/build_standalone.py
Get-FileHash -Algorithm SHA256 native/out/Leonida-A2.dll
```

Le script exécute `native/prepare.py`, compile la DLL et le banc `native/tests/test_standalone.c` qui inclut `test_tour.h`, puis produit `native/out/Leonida-A2-Win64.zip` après succès. Si le test échoue, ne pas distribuer un ancien ZIP encore présent ni `failed-build.dll`. Garder chaque nouvelle version dans un dossier de sortie distinct ou archiver le paquet précédent avant compilation.

**Référence pour l’exécution A2 citée plus haut** — SHA-256 de la DLL seule, sans le ZIP.

```text
b1e843f4b994016c3677cc62032f0573765195bbfbcbc3efb3c99c59ecd0d1b5
```

Vérifier chaque nouveau binaire avec son propre manifeste. Le hachage identifie un fichier. Il ne fournit ni signature d’éditeur ni garantie d’acceptation par Windows. Les archives Actions sont temporaires. Conserver les sources, la révision, le lien du test et le manifeste de chaque livraison.

Le [workflow A2](https://github.com/bramsjapan/Leonidia-project/blob/native/autonome/.github/workflows/standalone-win64.yml) s’exécute sur les envois à `native/autonome` touchant `native/**`, `v03/**` ou son fichier de workflow. Une branche dérivée ne lance pas automatiquement ce test. Employer le banc Windows disponible ou prévoir une CI ciblée sur la branche de travail. `sh native/build.sh` produit le module historique et l’atelier web, pas A2.

### Essai manuel A2

Après accord pour l’essai, jeu fermé, conserver une sauvegarde séparée. Le fichier du prototype est `Leonida-A2.dll` dans le dossier `mods` voisin de `vodka.exe`. Ne pas charger deux versions immobilières à la fois. Ne pas remplacer un fichier existant sans copie. Ne pas toucher aux fichiers d’origine.

| Commande ou symptôme | Action |
| --- | --- |
| Accueil / Home | Ouvrir ou fermer le panneau, en mode libre, à pied et hors mission. |
| Flèches, Entrée | Changer de ligne ou de valeur et valider. Confirmer sous 5 s pour définir une entrée, enregistrer ou recharger. Pour acheter ou revendre, relire l’offre puis confirmer sous 12 s. |
| Fin / End | Basculer entre les biens et le plan, une fois le panneau ouvert. Page précédente et suivante avancent par dix sur la référence du modèle. |
| Aucun panneau | Contrôler le nom de la DLL, le dossier actif, le chargement VODKA, le focus et le mode fenêtré sans bordure. Le jeu peut aussi recevoir les touches. Fermer les autres menus pendant l’essai. |
| Position absente ou incohérente | Relever le message affiché et le build exact. Ne pas définir de seuil sur un relevé douteux. |
| Écriture impossible | Préserver les deux copies et les changements en mémoire. Contrôler le dossier et la présence éventuelle d’un fichier temporaire, sans effacer les sauvegardes. |
| Windows bloque un fichier | Arrêter l’essai, relever nom, empreinte et message exact. Distinguer le journal CodeIntegrity/Operational et l’historique de protection de Sécurité Windows. Laisser les protections actives. |

### Toolz et outils tiers

[Guide Toolz](https://github.com/bramsjapan/Leonidia-project/blob/native/toolz/toolz/README.md) · [Workflow T1](https://github.com/bramsjapan/Leonidia-project/blob/native/toolz/.github/workflows/toolz.yml)

- T1 est une DLL x64 nommée `LeonidaToolz.asi`. Le projet cible ViceHook 0.29.2. `toolz/toolz.cpp` gère le menu et l’adaptateur, `travel.h` les déplacements et retours, `records.h` les favoris et la lecture seule des entrées A2. F6 ouvre Toolz et F3 commande le NoClip. Le GPS, 16 lieux, huit favoris et le retour sont implémentés. Le fonctionnement dans le jeu reste à tester.
- Pour les tests du contrôleur sans jeu ni SDK, utiliser un compilateur C++17 et CMake 3.21+ sur la branche Toolz. Le test de chargement Windows demande en plus le SDK ciblé et `TOOLZ_TEST_HOST=ON`. Ne jamais installer les fichiers du répertoire `test-only`.
- ViceMenu est un menu tiers distinct (F4). Il peut suffire pour les repérages. Une combinaison locale de ViceHook 0.29.2 et ViceMenu 0.30.0 a été observée. La mise au même niveau n’a pas été confirmée. Vérifier les versions des deux fichiers si ce chemin est choisi. Ne pas déduire que T1 a été validé avec la 0.30.0. Ne pas réinstaller Toolz ou Mod SDK pour tenter de faire fonctionner A2.

```sh
cmake -S toolz -B toolz/out-controller
cmake --build toolz/out-controller --config Release
ctest --test-dir toolz/out-controller -C Release --output-on-failure
```

## 6. Suite envisagée et transmission

Après la première maison, progresser par essais vérifiables.

1. Un meuble réel identifié, placé, pivoté, remplacé et supprimé sans toucher au décor d’origine. Conserver le modèle et la pose locale. Tester les collisions et la restauration sans duplication.
2. Plusieurs biens, icônes immobilières, panneau de vente, sauvegarde par profil et récupération après interruption. Le catalogue et les positions restent à vérifier en jeu.
3. Achat par téléphone via la même transaction que sur place. L’intégration du portefeuille du personnage nécessite une interface fiable et des vérifications contre le double débit et la perte d’état. Garder les essais sur budget fictif jusque-là.
4. À plus long terme, explorer des intérieurs originaux et un immeuble de luxe. L’import de modèles Blender, les collisions et le chargement de bâtiments restent des sujets de faisabilité. Aucun outil de construction complet n’est livré.

### Fiche à compléter à chaque étape

Copier cette fiche dans la PR. Quand le jalon de référence change, actualiser ce document sur main ainsi que les liens de l’accueil. Conserver les anciennes révisions et donner le lien du nouvel état à la personne suivante.

```text
Date et objectif
Branche de départ, branche de travail, commit du code et PR
Changements et fichiers concernés
Commandes exécutées, résultat, lien Actions et empreinte du paquet si disponible
Vérifications en simulation, en émulation et sous Windows
Observations en solo, version testée et étapes de reproduction
Ce qui reste inconnu ou bloqué
Compatibilité des sauvegardes et procédure de retour
Prochaine action, critère de réussite et seule information manquante éventuelle
```

Ne pas copier les conversations privées sur GitHub. Les mesures de jeu utiles, les décisions techniques et les résultats anonymisés suffisent.
