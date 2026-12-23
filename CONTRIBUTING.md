# Développer Leonida en parallèle

But du premier parcours en solo : rejoindre une porte, afficher une offre, acheter une seule fois après confirmation, entrer, déplacer un meuble et retrouver son emplacement après redémarrage. L’achat sur place est le premier scénario de test. L’application du téléphone reste une option et devra utiliser la même transaction.

## Où contribuer

Lire [le dossier de reprise](https://github.com/bramsjapan/Leonidia-project/blob/main/REPRISE.md) et [AGENTS.md](AGENTS.md) avant de choisir une base. Vérifier les PR ouvertes et les derniers commits. Les branches de travail peuvent contenir des changements absents de main.

- `main` conserve les jalons communs et la documentation de reprise. Garder les archives et `v03` comme points de comparaison.
- `native/autonome` porte A2, la base des prochains travaux immobiliers en solo. Cibler cette branche pour les contributions à A2 tant que sa PR reste ouverte.
- `native/toolz` ajoute un plugin de repérage facultatif sur A2. Ses tests et sa dépendance restent séparés de l’immobilier.
- `native/atelier` correspond au chantier historique de la 0.6. `business/propriete-01` est une ancienne piste de travail. Comparer les règles ci-dessous au code A2 avant de reprendre une tâche. Ne pas dupliquer une transaction existante.

Créer une branche de travail depuis la base concernée et ouvrir une demande de fusion par tâche. Documenter les fichiers touchés, les tests, les limites et la prochaine action. Aucun secret, fichier du jeu, journal personnel, binaire ou donnée de profil réel dans ce dépôt public.

## Propriété et profils • critères à confronter à A2

1. Extraire les règles utiles de v03/leonida.c dans un module testable séparé. Modéliser une offre identifiée et expirante. Vérifier distance, prix, fonds, propriétaire, personnage et disponibilité lors de la confirmation. Empêcher tout double débit. L’argent du prototype reste fictif.
2. Prévoir des identifiants stables de profil et de propriété. Persister le prix payé et la disposition avec écriture temporaire, validation, remplacement atomique et récupération de la dernière bonne version. Définir la politique en cas d’échec avant et après débit.
3. Distinguer prévisualisation libre et application à un bien détenu. Conserver les plans à la revente tant qu’une politique définitive n’est pas choisie. Ne pas modifier le portefeuille du jeu.
4. Livrer un parcours achat, placement, déplacement, sauvegarde, reprise et revente. Couvrir les bornes de distance, annulation, expiration, changement de personnage, double confirmation, solde insuffisant, erreur disque, corruption et isolation de deux biens et deux profils.

## Contrat commun

Voir v03/exemple.json. Au format Leonida-1 chaque objet est un tableau [slot, hash, X, Y, Z, angle]. Le hash est une chaîne hexadécimale de 16 caractères. Ne pas l’arrondir dans un nombre JavaScript. Les indices du catalogue servent uniquement en mémoire. Le couple propriété et emplacement identifie un exemplaire. Un plan local mesure ici 1 000 × 800 cm avec Y vers le bas et Z vertical. Angle horaire en degrés. Le positionnement réel exige un repère calibré par intérieur. Ne pas inventer d’emplacement, remplacer un modèle absent ni enlever un élément du monde d’origine.

Séparer les résultats obtenus par simulation, émulation du code x64, chargement Windows et test en jeu. Le succès d’une de ces étapes ne valide pas les suivantes.

