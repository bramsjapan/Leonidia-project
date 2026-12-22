# Leonida 0.5 • guide de l’atelier

Objectif en solo pour GTA VI • acheter un logement sur place et le personnaliser avec les modèles déjà présents dans le jeu. Cette version ne déverrouille aucune porte et n’ajoute ni ne déplace de meuble dans le monde. Le budget, les biens et les plans sont propres à Leonida. Le jeu et le lanceur ne sont pas distribués.

## Trois modes distincts

| Mode | Fonctions disponibles | État |
| --- | --- | --- |
| Navigateur hors jeu | Achat et revente fictifs, catalogue, plans, sauvegarde et transfert | Essayé dans Chromium aux largeurs 390 et 1 280 px |
| DLL directement chargée par VODKA | 17 contrôles immobiliers en mémoire au chargement, sans menu ni accès au jeu | Code x64 testé en émulation, VODKA à valider |
| Même DLL via Mod SDK | Menu, porte de test, relevés, mesures et sauvegarde locale manuelle | Testé avec un hôte simulé, à valider en jeu |

Aucun des trois modes n’exige VISE. Le troisième demande un runtime Mod SDK compatible, distinct du lanceur et absent du ZIP. Utiliser une seule copie du module dans un seul mode à la fois.

## Essayer la visite sur téléphone ou ordinateur

Ouvrir le fichier HTML autonome dans un navigateur avec JavaScript et WebAssembly activés. Trois biens fictifs disposent chacun d’un plan de 10 × 8 m. Approcher le curseur à 3 m ou moins, demander un prix et confirmer sous 12 secondes. Le studio coûte 45 000 $ sur les 200 000 $ de départ. Le revendre rapporte 36 000 $. La revente conserve le plan.

L’atelier libre permet de préparer une pièce même avant achat. Ajouter un objet depuis le catalogue, le faire glisser ou toucher sa destination. Pour changer de modèle, sélectionner le meuble puis « Remplacer » et toucher une référence. Les coordonnées, la hauteur et l’orientation restent en place. La liste sous le plan permet de sélectionner un objet masqué par un autre. Le dessin utilise des symboles indicatifs. Les pointillés indiquent des dimensions importées, lorsqu’elles existent. L’historique garde jusqu’à 48 opérations en mémoire.

| Commande | Données conservées |
| --- | --- |
| Reprise automatique | Deux états du navigateur alternés, dont le dernier bien consulté et les favoris. La disponibilité du stockage local dépend du navigateur et du chemin du fichier. |
| Session | Fichier .lnd avec budget fictif, acquisitions, trois plans et mesures disponibles. Les favoris restent dans le JSON. |
| Plan JSON | Trois plans et favoris, sans budget, mesures ou portes. |
| Importer | JSON, session du navigateur ou copie PC .lnd. Une copie PC fournit les trois plans et les mesures. Les portes et le budget de la démo restent en place. |
| Transfert vers la DLL expérimentale | config.toml avec les placements seuls. La DLL vérifie le plan au chargement. |

Avant de changer de téléphone, de navigateur ou de fichier HTML, exporter la session. « Recommencer la visite » réinitialise la démo après confirmation. Les offres et l’historique ne survivent pas à la restauration.

## Essai PC facultatif

DLL expérimentale non signée. Fermer le jeu et garder une copie des données de test. Laisser les protections Windows actives. Un premier essai du chargement seul s’arrête à l’étape 1.

1. **VODKA seul.** Pour la disposition 0.8.1 étudiée, placer uniquement Leonida.dll dans le dossier mods à côté de vodka.exe, hors de toute autre copie. Activer le mod. Vérifier System → Logs, chercher Leonida.dll et le résultat du chargement. Fermer le jeu avant de retirer la DLL. Aucun menu n’est attendu.
2. **Mod SDK facultatif.** Seulement sur une installation de test déjà équipée du runtime compatible. Cible Windows x64, hôte vodka, version de jeu identifiée par le SDK comme 1794606036, interface 1.7. Référence de compilation v1.7.1-alpha.1. Utiliser mods/modsdk/mods/leonida/ avec Leonida.dll et mod.toml côte à côte. Retirer toute copie directe de Leonida.dll dans mods. Sans clé plan, le studio reçoit quatre repères de démonstration.
3. En solo, hors mission et à pied, ouvrir Leonida dans le menu rapide du SDK. Relever la position, se tourner vers l’intérieur puis définir l’entrée. Le repère peut être remplacé tant que le bien est libre. Laisser 8 m entre les entrées. Demander un prix à 3 m maximum puis confirmer dans les 12 secondes du minuteur du jeu. Changer de personnage verrouille la session courante.
4. Dans « Plan et mobilier », à moins de 13 m de la porte du bien acquis, vérifier un modèle et sa cible. Une recherche de présence à 1 m de la cible peut échouer si le modèle est absent ou déchargé. L’atelier propose le placement sur le personnage, les ajustements de 5 cm, la rotation de 15°, le remplacement depuis le catalogue, la duplication, le retrait, l’annulation et le rétablissement.
5. Pour copier un meuble proche dans le plan, utiliser « Relever le meuble proche » puis « Copier le releve dans le plan ». Le module examine au plus 16 objets dans un rayon de 3 m. Il recherche le plus proche admissible dans les catégories mobilier, maison et déco, éclairage, jardin, électronique et bureau. Il écarte notamment les objets attachés, les objets de mission et les références absentes. Le second relevé doit retrouver le modèle, le cap et la position à 10 cm près. Le module ne touche pas à l’original.
6. Choisir « Enregistrer la session locale ». Pour reprendre, demander le rechargement et confirmer sous 12 secondes. Le module vérifie deux fichiers Leonida-A.lnd et Leonida-B.lnd dans son dossier. Une copie valide permet de récupérer un état précédent. Si les deux copies sont illisibles, les conserver à part, jeu fermé, avant d’enregistrer à nouveau. Un fichier Leonida-write.tmp laissé par une interruption bloque une nouvelle écriture. Sauvegarder ces fichiers à part avant toute intervention.
7. Fermer le jeu pour retirer le dossier ou modifier sa configuration. Garder les .lnd en privé car ils contiennent les positions relevées. En cas d’échec, relever la version du lanceur, le mode de chargement, l’action et les seules lignes pertinentes du journal en masquant les chemins personnels.

## Aller-retour entre le PC et le téléphone

1. Jeu fermé, copier les deux .lnd ailleurs. Importer la dernière copie valide sur le téléphone. Si le navigateur la refuse, essayer l’autre copie.
2. Modifier le plan puis exporter config.toml depuis l’atelier. Sur le PC, conserver l’ancienne configuration et placer le nouveau fichier près de mod.toml, jeu fermé.
3. Au lancement avec le SDK, recharger la session locale pour retrouver les repères et le budget. Choisir le bien acquis, s’en approcher puis demander « Importer ce bien depuis config.toml ». Vérifier le nombre d’objets avant de confirmer sous 12 secondes. Un plan vide efface le mobilier du plan choisi.
4. Seul le plan de ce bien change. « Retrouver le plan avant import » suivi d’une confirmation rend le plan précédent tant que la session est ouverte et qu’aucun autre import ou rechargement ne l’a remplacé. L’historique des opérations individuelles repart à zéro. Enregistrer explicitement pour conserver le résultat sur le PC.

## Compilation et vérification

Depuis native sur Linux avec Python 3.12 et Zig 0.13.0, lancer `sh build.sh`. Le dossier out reçoit Leonida.dll et Leonida-Visite.html. Pour les tests complets, utiliser GCC avec UBSan et un environnement Python isolé. CHROME peut désigner un exécutable Chromium existant.

```sh
python3 -m pip install pefile==2024.8.26 unicorn==2.1.4 playwright
python3 -m playwright install chromium
sh test.sh
sh test-windows.sh
python3 package.py
```

- tests/test_host.c simule la table du SDK, les objets, les lectures et les erreurs disque.
- tests/test_visit.py pilote l’atelier tactile, le navigateur, les échanges et la récupération de session.
- tests/test_pe.py émule le code de la DLL x64 et compare les données exportées par le navigateur. Les appels du système de fichiers Windows ne sont pas émulés par ce test.
- tests/test_windows.c fournit un hôte séparé pour le binaire réel. Lancer test-windows.exe depuis out sous Windows ou définir WINE lors de la compilation pour un essai sous Wine. Le test utilise un dossier temporaire créé à cet effet. Pour la version 0.5, cet hôte a été compilé mais son exécution reste à valider sous Windows. Il ne valide ni le lanceur ni le runtime du jeu.

## Contrat et limites

L’entrée locale se trouve à (470, 800) cm. Le vecteur avant horizontal du personnage est normalisé. La droite vaut (avant.y, −avant.x). La cible est la porte plus (x−470)/100 fois la droite, plus (800−y)/100 fois l’avant et z/100 en hauteur. La hauteur du personnage doit encore être calibrée au sol. Le cap local est horaire. Les tests couvrent les 360 angles entiers. Le contrôle de volume utilise des boîtes orientées et l’intervalle vertical, sans modéliser les murs ou les formes complexes. Un point XYZ identique est bloqué. Les chevauchements de volumes connus sont signalés. Les mesures manquantes limitent le diagnostic.

Le TOML contient une clé plan avec le préfixe `L1;` et des enregistrements `bien,slot,hash,x,y,z,angle;`. Un identifiant comporte 16 chiffres hexadécimaux majuscules. Le décodeur valide les trois biens et les 64 emplacements par bien avant remplacement. Les fichiers LND5 distinguent la démo du relevé PC et comportent un CRC32 contre les erreurs accidentelles. Ne charger que ses propres fichiers. Le module ne conserve aucun identifiant temporaire du moteur sur disque. Le budget de répétition est partagé par une session de test locale. Les profils et le portefeuille durable relèvent du chantier propriété.

Les lectures dépendent des fonctions effectivement disponibles dans l’hôte. La version ciblée du SDK ne documente pas de prise en charge de CREATE_OBJECT_NO_OFFSET par la voie asynchrone utilisée pour les créations. Le prochain essai en jeu doit confirmer le chargement, les coordonnées puis un modèle et ses mesures, avant tout travail de placement dans le monde.

[Source du projet](https://github.com/bramsjapan/Leonidia-project) · [VODKA 0.8.1](https://github.com/skuza-oss/vodka/blob/v0.8.1/apps/larp/src/mods.rs) · [interface et références du SDK](https://github.com/bramsjapan/Leonidia-project/blob/main/native/vendor/README.md). Conserver les licences Mod SDK, VISE et Kerosene jointes à la distribution.
