# Leonida Toolz T1

Prototype de repérage en solo, à pied, en exploration libre. Cible Windows x64, VODKA et build 1.0.2.1 (1794606036). Les tests automatiques simulent le jeu. Les appels du moteur et les destinations restent à valider sur cette configuration.

## Premier essai

1. Jeu fermé, garde une sauvegarde de ta partie et de tes plans. A2 est facultatif. Laisse sa DLL et ses fichiers .lnd en place. Ne désactive aucune protection.
2. Vérifie les deux empreintes du paquet avec SHA256.txt. La DLL tierce [ViceHook 0.29.2](https://github.com/0x000NULL/vicehook/releases/tag/v0.29.2) est fournie séparément dans le dossier ViceHook avec sa licence. Si une version différente est déjà présente, arrête ici sans la remplacer. Une seule copie est permise.
3. Dans le dossier mods de VODKA, place directement **ViceHook.dll** et **LeonidaToolz.asi** côte à côte. Garde l’extension .asi de cette DLL. Aucun injecteur externe, Mod SDK ou ViceMenu requis. Si Windows bloque un fichier, arrête le test et relève son nom et le message exact.
4. En solo, à pied sur un trottoir dégagé, ferme le menu A2. Appuie sur **F6**, descends sur **Sauver ici**, puis valide avec Entrée. Éloigne-toi de quelques mètres. Utilise **Mes reperes** pour revenir. Vérifie la marche et **Position precedente**.
5. Essaie **F3** en extérieur, monte légèrement et presse **Retour arrière** pour revenir. Ensuite, teste **Destinations** puis **Residence Soleil**. Le point correspond au perron de la capture. Il ne déverrouille aucune porte. Un décor visible peut être sans plancher ni collision.

## Commandes

| Touche | Action |
| --- | --- |
| F6 | Ouvrir ou fermer Toolz |
| Haut et bas | Choisir une ligne |
| Gauche et droite | Choisir un lieu, un bien, un emplacement ou une vitesse |
| Entrée | Valider. Deux fois en quatre secondes pour écraser un favori |
| F3 | Activer le NoClip ou se poser près du sol |
| ZQSD ou WASD | Vol horizontal selon la direction de la caméra |
| Espace et Ctrl | Monter et descendre |
| Molette ou gauche et droite | Régler la vitesse de 1,5 à 60 m/s |
| Maj maintenue | Tripler la vitesse |
| Retour arrière | Annuler le trajet ou revenir au départ du vol |

Le GPS suit un point posé sur la carte. Pour les 15 lieux indicatifs et le GPS, Toolz cherche une surface après chargement et tente de revenir en cas de délai dépassé. La sonde verticale peut détecter un toit. Évite l’eau, les tunnels, les missions et les cinématiques. Pour les positions relevées (Soleil, A2, favoris et retour), la hauteur est conservée. Le contrôle de chargement ne garantit pas que le sol est praticable. Si le vol refuse de se poser, utilise Retour arrière. Évite de sauvegarder ta partie pendant un déplacement.

Les huit favoris sont locaux dans LeonidaToolz.fav. Les trois portes sont lues à l’ouverture du menu depuis Leonida-Plan-A.lnd et Leonida-Plan-B.lnd (format terrain LND5, contrôle CRC et structure). Toolz ne les modifie jamais. Pour retirer Toolz, jeu fermé, enlève seulement son fichier .asi. Conserve ViceHook si un autre plugin en dépend.

## Compilation et provenance

Avec CMake 3.21+ et MSVC x64, extraire la version indiquée de ViceHook. Depuis la racine du dépôt, adapter le chemin du SDK.

    cmake -S toolz -B toolz/out -A x64 -DVH=C:/dev/ViceHook
    cmake --build toolz/out --config Release
    ctest --test-dir toolz/out -C Release --output-on-failure

Sans VH, seuls les tests portables sont produits. Le workflow vérifie l’archive et l’empreinte de la DLL tierce, sans lancer celle-ci. Avec l’option TOOLZ_TEST_HOST activée, le test charge le vrai fichier .asi face à une API factice isolée dans le dossier test-only. Ne jamais installer les fichiers de test. L’archive distribuée inclut uniquement la DLL tierce vérifiée et le plugin de production avec leurs notices. Une empreinte confirme l’identité du fichier, sans garantir son innocuité. Toolz T1 est une nouvelle compilation non signée.

Si F6 ne répond pas, chercher « Leonida Toolz T1 » dans ViceHook.log à côté de la DLL. Le journal indique le démarrage du script ou le refus d’une version incompatible. En cas de problème, communiquer seulement ces lignes et masquer les chemins personnels.

Sources des repères indicatifs à vérifier en jeu — [places.json](https://github.com/michaelpopi1/GTA-VI-Rich-Presence/blob/main/places.json) et [landmarks.h](https://github.com/0x000NULL/vicehook/blob/v0.29.2/menu/landmarks.h). API [ViceHook](https://github.com/0x000NULL/vicehook) sous licence MIT. Wrappers C++ générés par ViceHook d’après [GTA VI NativeDB de ScriptHook VI](https://github.com/modpapi/scripthook-vi), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Voir aussi ViceHook/NOTICE.md dans le paquet.
