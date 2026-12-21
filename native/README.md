# Leonida 0.4 • visite et repérage

Cette version relie les offres immobilières et les plans de meubles à un repère de porte. Budget de démonstration en mémoire, transactions fictives, aucune écriture dans le monde ou les sauvegardes GTA. Le jeu et le lanceur ne font pas partie de cette distribution.

## Choisir un essai

| Mode | Ce qu’il permet |
| --- | --- |
| Navigateur, hors jeu | Visiter trois biens fictifs, simuler l’achat et la revente, préparer un plan, exporter le JSON et le transfert TOML. |
| DLL directement chargée par VODKA | Exécuter uniquement les 17 contrôles immobiliers en mémoire au chargement. Aucune touche ni interface. |
| Même DLL via Mod SDK, facultatif | Demander la position du personnage, définir l’entrée d’essai, utiliser le menu et demander au jeu si le modèle du plan est reconnu et présent près du point calculé. Ce parcours attend une validation sur PC. |

La DLL ne nécessite ni VISE ni ViceHook. Le troisième mode nécessite le runtime tiers Mod SDK, qui n’est pas livré. Le chargement direct seul ne fournit pas son API. Utiliser un seul mode à la fois et une seule version de Leonida.

## Atelier hors jeu

Ouvrir le HTML dans un navigateur moderne avec JavaScript et WebAssembly activés. Les trois portes sont synthétiques. Le curseur modifie la distance à la porte. Se placer à 3 m maximum et confirmer dans les 12 secondes. Le studio coûte 45 000 $ sur un budget fictif de 200 000 $. La revente rapporte 36 000 $. Les achats sont remis à zéro à la fermeture ou au rechargement.

L’atelier libre permet de préparer une pièce avant de l’acheter. Le plan de 10 × 8 m utilise des symboles sans dimensions réelles. Un même point XYZ ne peut pas être occupé deux fois. Il n’y a pas encore de détection du volume des meubles, des sols ou des murs. Après acquisition, la sélection d’un objet affiche une cible fictive en mètres.

Exporter le JSON avant de fermer. Il conserve les trois plans et les favoris, sans le portefeuille. Pour transmettre les placements à l’adaptateur, ouvrir « Transfert vers la DLL expérimentale » et produire config.toml. Le transport vérifie les emplacements et les modèles dans une seconde instance du même code C. Le fichier doit contenir uniquement les placements. Les modifications faites en sens inverse dans le menu ne sont pas réécrites sur disque.

## Essai PC facultatif

DLL expérimentale non signée. Fermer le jeu et garder une copie des données de test. Ne pas désactiver les protections de Windows. Pour un premier essai sans installer de composant tiers, suivre uniquement le point 1.

1. Mode autonome. Placer uniquement la DLL dans le dossier mods à côté de vodka.exe, en conservant toute version précédente hors des dossiers de chargement. Activer le mod. Vérifier System → Logs, chercher Leonida.dll et le résultat du chargement. Jeu fermé, retirer la DLL après l’essai. Un chargement réussi ne valide pas les appels au jeu.
2. Mode Mod SDK. Seulement pour une installation de test déjà équipée du runtime compatible. Cible Windows x64, hôte vodka, version de jeu identifiée par le SDK comme 1794606036, interface 1.7. Le SDK v1.7.1-alpha.1 est la référence de compilation. Cette combinaison n’a pas été testée dans le jeu. Ne pas conserver une seconde copie directement dans mods. Utiliser le répertoire mods/modsdk/mods/leonida/ avec Leonida.dll et mod.toml côte à côte. Le config.toml facultatif va dans ce même répertoire. Sauvegarder l’ancienne configuration avant tout changement. Sans clé plan, le studio reçoit quatre repères de démonstration. Un plan mal formé fourni à l’adaptateur est rejeté.
3. En solo, hors mission et à pied, ouvrir le menu rapide du SDK puis Leonida. Relever la position. Face à l’intérieur, choisir « Définir l’entrée ». Cette action n’ouvre ni ne déverrouille de porte. Sur un bien non acquis, elle remplace le repère précédent. Espacer les biens d’au moins 8 m.
4. Demander un prix à moins de 3 m et confirmer sous 12 secondes du minuteur du jeu. Après l’achat simulé, sélectionner un objet et vérifier le modèle. Le mod interroge sa présence à 1 m de la position calculée. Un résultat négatif ne démontre ni l’absence du modèle dans le jeu ni l’impossibilité de le faire apparaître.
5. À proximité du bien, déplacer le repère du plan vers le personnage ou le tourner. L’opération concerne les coordonnées en mémoire uniquement. Pour l’essai de revente, revenir à la porte et demander une nouvelle offre. Un changement de personnage bloque l’utilisation du portefeuille de cette session. Recommencer au prochain lancement.
6. Fermer le jeu avant de retirer le dossier leonida. Conserver à part toute configuration utile. Si l’essai échoue, relever seulement la version du lanceur, le mode de chargement, l’action et les lignes pertinentes des journaux, sans données personnelles.

## Construire et tester

Depuis le dossier native sur Linux, avec Python 3.12 et Zig 0.13.0 dans le PATH, exécuter `sh build.sh`. Le dossier out reçoit la DLL autonome à deux modes et Leonida-Visite.html. Les sources 0.3 restent intactes.

Pour le parcours complet, prévoir GCC avec UBSan et un environnement Python isolé. Les tests navigateur acceptent aussi la variable CHROME vers un exécutable Chromium existant.

```sh
python3 -m pip install pefile==2024.8.26 unicorn==2.1.4 playwright
python3 -m playwright install chromium
sh test.sh
```

- tests/test_host.c simule la table C publique, fournit un identifiant sur deux cellules, teste le chargement, les refus, le passage par le thread de simulation, les opérations et les orientations. Aucun appel de jeu au repos.
- tests/test_visit.py contrôle la vue mobile et la vue large, puis produit dans out un JSON et une configuration issus du navigateur.
- tests/test_pe.py émule le binaire PE x64 et compare les 192 emplacements reçus au JSON. Il vérifie aussi le refus d’un fichier incomplet, les transactions de test et la projection. Le runtime réel n’est pas émulé.

## Contrat et limites

L’entrée locale du dessin 0.3 se trouve à (470, 800) cm. Le vecteur avant horizontal du personnage est normalisé. La droite vaut (avant.y, −avant.x). La cible est la porte plus (x−470)/100 fois la droite, plus (800−y)/100 fois l’avant et z/100 en hauteur. La hauteur de la porte provient du personnage et doit encore être calibrée au sol. Le cap local est horaire. Le test vérifie les 360 angles entiers.

La clé plan du TOML contient le préfixe L1; puis des enregistrements bien,slot,hash,x,y,z,angle terminés par un point-virgule. Les identifiants sont 16 chiffres hexadécimaux majuscules. Le décodeur valide les trois biens et les 64 emplacements par bien avant un remplacement en bloc. L’API exportée est mono-thread. Les actions du menu sont remises à la simulation par une file à une place. Une annulation a priorité.

Le budget est réutilisé depuis v03 pour l’essai. Le stockage par profil, la persistance des biens et le portefeuille durable relèvent de la branche propriété. Prochain jalon natif après essai sur PC : valider une position et une référence sur un bien connu avant de tenter l’apparition temporaire d’un seul meuble puis son retrait. Ne pas modifier le décor d’origine.

Références : [chargeur VODKA 0.8.1](https://github.com/skuza-oss/vodka/blob/v0.8.1/apps/larp/src/mods.rs), [interface Mod SDK](vendor/README.md), [notice Mod SDK](vendor/LICENSE), [notices VISE](../v03/VISE-LICENSE) et [Kerosene](../v03/Kerosene-LICENSE).
