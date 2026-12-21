# Développer Leonida en parallèle

But du premier parcours en solo : rejoindre une porte, afficher une offre, acheter une seule fois après confirmation, entrer, déplacer un meuble et retrouver son emplacement après redémarrage. L’achat sur place est le premier scénario de test. L’application du téléphone reste une option et devra utiliser la même transaction.

## Répartition

- `main` conserve les jalons communs. Les dossiers archives et v03 constituent la base de comparaison.
- `business/propriete-01` travaille dans `business/propriete-01/`. Commencer par examiner les modifications déjà présentes sur la branche. Y développer la propriété, l’offre et le portefeuille par profil. Conserver les anciennes versions intactes.
- `native/atelier` travaille dans `native/` sur le placement et les échanges avec un hôte. Garder les données de l’atelier séparées de la sauvegarde du jeu.

Avant d’intervenir, lire le dernier commit et les demandes de fusion ouvertes. Partir de la tête de sa propre branche. Ne pas réinitialiser une branche pour la réaligner sur main. Utiliser une demande de fusion par tâche avec les tests réalisés, les fichiers touchés et les limites. Aucun secret, fichier du jeu, journal personnel, binaire ou donnée de profil réel dans ce dépôt public.

## Tâche propriété 01

1. Extraire les règles utiles de v03/leonida.c dans un module testable séparé. Modéliser une offre identifiée et expirante. Vérifier distance, prix, fonds, propriétaire, personnage et disponibilité lors de la confirmation. Empêcher tout double débit. L’argent du prototype reste fictif.
2. Prévoir des identifiants stables de profil et de propriété. Persister le prix payé et la disposition avec écriture temporaire, validation, remplacement atomique et récupération de la dernière bonne version. Définir la politique en cas d’échec avant et après débit.
3. Distinguer prévisualisation libre et application à un bien détenu. Conserver les plans à la revente tant qu’une politique définitive n’est pas choisie. Ne pas modifier le portefeuille du jeu.
4. Livrer un parcours achat, placement, déplacement, sauvegarde, reprise et revente. Couvrir les bornes de distance, annulation, expiration, changement de personnage, double confirmation, solde insuffisant, erreur disque, corruption et isolation de deux biens et deux profils.

## Contrat commun

Voir v03/exemple.json. Au format Leonida-1 chaque objet est un tableau [slot, hash, X, Y, Z, angle]. Le hash est une chaîne hexadécimale de 16 caractères. Ne pas l’arrondir dans un nombre JavaScript. Les indices du catalogue servent uniquement en mémoire. Le couple propriété et emplacement identifie un exemplaire. Un plan local mesure ici 1 000 × 800 cm avec Y vers le bas et Z vertical. Angle horaire en degrés. Le positionnement réel exige un repère calibré par intérieur. Ne pas inventer d’emplacement, remplacer un modèle absent ni enlever un élément du monde d’origine.

Séparer les résultats obtenus par simulation, émulation du code x64, chargement Windows et test en jeu. Le succès d’une de ces étapes ne valide pas les suivantes.
