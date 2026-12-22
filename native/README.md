# Leonida 0.6 • immobilier en solo

Version expérimentale pour GTA VI 1.0.2.1, build 1794606036, sous VODKA avec Mod SDK v1.7.1-alpha.1. Le navigateur est facultatif. La carte et la manipulation sur place passent par le menu du SDK. La DLL seule dans mods effectue uniquement des autotests.

**État de validation** • DLL x64 compilée. Vérifications avec un hôte simulé et émulation des fonctions autonomes. Aucun essai sous VODKA ou en jeu. Le runtime tiers et le jeu ne sont pas fournis. Le module est non signé. Conserver les protections Windows et travailler en solo, hors mission, sur une sauvegarde de test. Laisser de l’espace libre autour des meubles. Les mouvements réels peuvent avoir des effets physiques.

## Premier parcours sur PC

1. Jeu fermé, conserver une copie des éventuelles données Leonida précédentes. Écarter toute ancienne copie de Leonida.dll des dossiers de chargement. Si le runtime compatible est déjà installé, placer le dossier leonida du ZIP dans `mods/modsdk/mods/` à côté de vodka.exe. Le dossier final `mods/modsdk/mods/leonida/` contient Leonida.dll et mod.toml.
2. En solo, à pied, ouvrir le menu du SDK avec la touche Accueil (Home) par défaut. Choisir Leonida puis **Carte | Afficher ce bien**. Pour le studio sans entrée, le premier point proposé est Bayside Apartment. Les coordonnées communautaires indiquent un lieu approximatif. Son accessibilité reste à vérifier. Le module ne déverrouille aucune porte et ne fournit aucun intérieur supplémentaire.
3. Depuis le seuil d’une pièce accessible, regarder vers l’intérieur puis choisir **Définir l’entrée**. On peut aussi choisir un autre bâtiment. Le repère demandé suit cette entrée. Le style utilise le pictogramme maison existant du jeu, agrandi à 135 % pour la vente, avec le style de résidence à taille normale après acquisition. Aucun dessin personnalisé n’est importé. Le SDK signale des incertitudes sur la création des repères. Si l’affichage échoue, l’achat reste utilisable au seuil.
4. À 3 m maximum de la porte, demander le prix puis confirmer sous 12 secondes. Le studio coûte 45 000 sur les 200 000 du budget local. Le portefeuille GTA reste intact. Utiliser **Enregistrer la session locale** pour garder les biens, les plans et les portes. Au prochain lancement, demander le rechargement, confirmer puis réafficher le repère.
5. Pour agir sur un objet du monde, ouvrir **Meuble réel (expérimental)** près d’un meuble indépendant et immobile, à moins de 3 m, dans la zone du bien acquis. Sélectionner le meuble et lire le nom affiché avant de déplacer. Les éléments statiques, attachés, de mission détectés ou absents du catalogue admissible sont refusés. La détection ne garantit pas que l’objet est sans importance pour le scénario.
6. Essayer un pas de 25 cm ou une rotation horaire de 15°. Le module attend la relecture de la position sur les ticks suivants. Limites de 1 m autour du point initial et de 60 secondes d’inactivité. Rester près du meuble. **Remettre à sa place** demande la position et le cap de départ tant que le suivi est valide. Une expiration ou une perte du suivi ne remet pas automatiquement le décor en place. **Laisser ici** termine la sélection. **Garder et copier dans le plan** ajoute un repère au plan à enregistrer. L’objet physique ne sera pas automatiquement replacé au lancement suivant.
7. Le menu **Plan et mobilier** concerne uniquement le plan. La création physique depuis le catalogue, les collisions avec les murs et la restauration automatique du décor restent à réaliser. Pour désinstaller, remettre le meuble en place si possible, masquer les repères, fermer le jeu puis retirer le dossier leonida. Conserver les .lnd à part.

Pour un diagnostic, relever la version du lanceur, l’action, puis les lignes pertinentes de mod.log en masquant les chemins personnels. Aucun fichier du jeu nécessaire.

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

## Données locales

Le dossier du module conserve deux copies Leonida-A.lnd et Leonida-B.lnd. Une copie valide permet de récupérer un état précédent. Si les deux copies sont illisibles ou si Leonida-write.tmp subsiste, conserver ces fichiers à part, jeu fermé, avant d’enregistrer à nouveau. Les copies contiennent des coordonnées de jeu. Aucun identifiant de meuble en mémoire ni repère de carte ne survit à la fermeture.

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
- tests/test_windows.c fournit un hôte séparé pour le binaire réel. Lancer test-windows.exe depuis out sous Windows ou définir WINE lors de la compilation pour un essai sous Wine. Le test utilise un dossier temporaire créé à cet effet. Pour la version 0.6, cet hôte a été compilé mais son exécution reste à valider sous Windows. Il ne valide ni le lanceur ni le runtime du jeu.

## Contrat et limites

L’entrée locale se trouve à (470, 800) cm. Le vecteur avant horizontal du personnage est normalisé. La droite vaut (avant.y, −avant.x). La cible est la porte plus (x−470)/100 fois la droite, plus (800−y)/100 fois l’avant et z/100 en hauteur. La hauteur du personnage doit encore être calibrée au sol. Le cap local est horaire. Les tests couvrent les 360 angles entiers. Le contrôle de volume utilise des boîtes orientées et l’intervalle vertical, sans modéliser les murs ou les formes complexes. Un point XYZ identique est bloqué. Les chevauchements de volumes connus sont signalés. Les mesures manquantes limitent le diagnostic.

Le TOML contient une clé plan avec le préfixe `L1;` et des enregistrements `bien,slot,hash,x,y,z,angle;`. Un identifiant comporte 16 chiffres hexadécimaux majuscules. Le décodeur valide les trois biens et les 64 emplacements par bien avant remplacement. Les fichiers LND5 distinguent la démo du relevé PC et comportent un CRC32 contre les erreurs accidentelles. Ne charger que ses propres fichiers. Le module ne conserve aucun identifiant temporaire du moteur sur disque. Le budget de répétition est partagé par une session de test locale. Les profils et le portefeuille durable relèvent du chantier propriété.

Les lectures dépendent des fonctions effectivement disponibles dans l’hôte. La version ciblée du SDK ne documente pas de prise en charge de CREATE_OBJECT_NO_OFFSET par la voie asynchrone utilisée pour les créations. Le prochain essai en jeu doit confirmer le chargement, les coordonnées puis un modèle et ses mesures, avant tout travail de placement dans le monde.

[Source du projet](https://github.com/bramsjapan/Leonidia-project) · [VODKA 0.8.1](https://github.com/skuza-oss/vodka/blob/v0.8.1/apps/larp/src/mods.rs) · [interface et références du SDK](https://github.com/bramsjapan/Leonidia-project/blob/main/native/vendor/README.md). Conserver les licences Mod SDK, VISE et Kerosene jointes à la distribution.
