# Leonida A2 · Visite et achat local

Prototype Windows x64, mode histoire uniquement. Cette version vise VODKA 0.8.1 et le jeu 1.0.2.1 (build 1794606036). Aucun essai en jeu confirmé. Ne pas modifier les protections Windows. Le premier test Windows local de la [version A1](https://github.com/bramsjapan/Leonidia-project/tree/caaf059b8203d96540593c154c9a9affa0c5ee7b/native/standalone) a échoué avec Smart App Control. Sa [validation Windows hors jeu](https://github.com/bramsjapan/Leonidia-project/actions/runs/50986687417) a réussi sur GitHub Actions.

## Premier essai

1. Jeu fermé, conserver une sauvegarde de test et mettre à part les anciens fichiers Leonida, y compris les .lnd. Vérifier la somme SHA-256 de la DLL. Aucune signature d’éditeur. Si Windows refuse la DLL, arrêter l’essai.
2. Pour un test manuel, placer uniquement Leonida-A2.dll dans le dossier mods voisin de vodka.exe. Aucun Mod SDK ni VISE requis. Utiliser une seule version de Leonida. En mode libre solo, hors mission et à pied, essayer en fenêtré sans bordure. Le plein écran exclusif peut masquer le panneau. Le jeu reste actif et peut recevoir les mêmes touches. Fermer le panneau en cas de conflit.
3. Appuyer sur Accueil. La ligne Bien se règle avec gauche et droite. Vérifier que les coordonnées varient en marchant et se stabilisent à l’arrêt. Sans position reconnue, le plan reste disponible via Fin. Ne pas poursuivre les achats si les valeurs paraissent incohérentes.
4. Le studio propose la direction approximative de Bayside Apartment. Le guidage du panneau est relatif au personnage. Une valeur négative indique l’arrière, la gauche ou le bas. Il ne s’agit pas d’une porte vérifiée. Devant une pièce accessible, regarder vers le fond, choisir Définir l’entrée et appuyer deux fois sur Entrée sous 5 s. Deux portes doivent rester à 8 m minimum.
5. Choisir Acheter, appuyer sur Entrée, relire le prix puis confirmer par Entrée sous 12 s à 3 m maximum. Même procédure pour revendre à 80 %. Changer de ligne ou fermer le menu annule l’offre. Le budget partagé de 200 000 $ et les trois biens sont propres à Leonida. L’achat et la revente enregistrent aussi les plans en cours. Si l’écriture échoue, la transaction est annulée.
6. Fin bascule entre les biens et le plan. Choisir un objet ou ajouter une référence. Après achat, marcher dans la pièce et choisir Placer le repère du plan ici. Vérifier le point sur le plan. L’altitude est relative au seuil. Les objets physiques, la carte GTA, le téléphone et l’argent du jeu restent inchangés. Aucune porte n’est déverrouillée.
7. Enregistrer les biens et plans après édition, puis vérifier leur restauration au lancement suivant. Les deux fichiers Leonida-Plan-A.lnd et Leonida-Plan-B.lnd sont communs à A1 et A2, distincts des fichiers de la [0.6](../README.md). La dernière copie valide est chargée automatiquement. Une seule session locale pour tous les profils. Aucun identifiant de personnage n’est conservé sur disque. Un changement de personnage peut nécessiter un rechargement manuel de la session, qui remplace les modifications non enregistrées.
8. Pour retirer le prototype, fermer le jeu puis retirer Leonida-A2.dll et conserver les fichiers de plan à part.

## Commandes de l’atelier

- Haut et bas pour choisir une ligne, gauche et droite pour en changer la valeur.
- Page précédente et suivante pour avancer de dix modèles sur la ligne Référence. Le catalogue est découpé en pages de catégories.
- Entrée pour les actions. Confirmer sous cinq secondes avec une seconde pression pour remplacer, retirer, enregistrer ou recharger.
- Chaque plan de 10 × 8 m accepte 64 objets. Pas de 5 cm et rotation de 15°. Les points identiques sont refusés. Les dimensions et les collisions physiques restent à valider.

## Provenance et limites

Le panneau est dessiné dans le processus VODKA et rattaché à sa fenêtre active. La position et l’orientation proviennent du module de jeu déjà chargé. Le nom, le type x64, l’horodatage et la taille de l’image sont vérifiés. Lecture locale uniquement, quatre fois par seconde sur la page des biens et à chaque opération. Aucune lecture d’autre processus. Les contrôles de cohérence ne permettent pas de détecter toutes les transitions, les véhicules, les missions ou un changement de sauvegarde. Un pointeur temporaire distingue les personnages pendant la session, sans garantir leur identité.

Format de position adapté de [GTAVIMap Native, sizzlins](https://github.com/sizzlins/gtavimap-native/blob/649376450793b6d071e26701f9f4b766ef2c6835/src/live.rs), licence MIT jointe. Coordonnées indicatives de Bayside issues de [places.json](https://github.com/michaelpopi1/GTA-VI-Rich-Presence/blob/main/places.json). Le catalogue historique conserve les licences VISE et Kerosene.

## Vérification hors jeu

Depuis native sous Windows, utiliser Python 3.11+ et Zig 0.13.0 dans le PATH puis lancer `python build_standalone.py`. La variable ZIG accepte aussi le chemin du compilateur portable. Le banc travaille dans un dossier temporaire avec une position synthétique, vérifie les transactions, le stockage et le rendu hors écran puis charge la DLL dans un processus de test. Le ZIP dans out est produit après succès. La copie de diagnostic failed-build.dll ne doit pas être installée. Les tests ne valident pas la visibilité, les commandes ou le relevé dans GTA.
