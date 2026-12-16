# PokoBuild

**Version 1.2.1 • Lunark • Pokémon Pokopia 3.0.0 • Recompia sous Windows x64 • Solo uniquement**

PokoBuild permet de construire sans dépenser de matériaux, de raccourcir les délais et de lancer certains chantiers avec un seul Pokémon. Chaque option se règle séparément.

## Installer le mod

1. Sauvegarde ta partie et ferme le jeu.
2. Ouvre **Releases** sur la page du dépôt. Dans **Assets**, télécharge `PokoBuild-1.2.1.pkmod` et garde le fichier tel quel.
3. Remplace l’ancien Pokopia Builder dans ton installation Modtopia. Les deux versions partagent l’identifiant `pokopia_builder`. Désactive Pokopia Pace pour éviter un conflit sur le temps de construction.
4. Active PokoBuild dans le gestionnaire de mods, puis lance le jeu en solo. Après un changement de réglage, ferme et rouvre le menu du chantier.

## Régler les chantiers

| Option | Par défaut | Réglage testé |
| --- | --- | --- |
| Construction gratuite | Désactivée | Activée |
| Temps de construction | 1,0 | 0,1 pour passer de 60 à 6 minutes |
| Chantiers avec un seul Pokémon | Désactivée | Activée |

L’option à un seul Pokémon conserve la première spécialité demandée. Elle a été testée en construction et en relocalisation sur plusieurs types de bâtiments, dont la maison feuille. Elle reste expérimentale et laisse les chantiers scénarisés inchangés.

## Signaler un problème

Indique la version du jeu, le type de bâtiment, l’action tentée et les réglages utilisés. Les lignes utiles du journal contiennent `PKBUILDER`. Retire les informations personnelles avant de les publier.

## Code et licence

Projet conçu et testé par Lunark avec l’aide de l’IA pour la programmation. Les commandes de compilation et de test figurent dans [README.txt](README.txt). Crée le dossier `bin/windows-x64` avant l’édition des liens.

- PokoBuild est distribué sous [licence MIT](LICENSE).
- La réduction des délais adapte le travail des contributeurs de [Pokopia Pace](https://github.com/imhlq/pokopia-pace). Voir [PACE-LICENSE](third-party/PACE-LICENSE).
- Le SDK Modtopia est fourni sous [licence MIT](third-party/SDK-LICENSE). Voir les [informations de provenance](vendor/modtopia/UPSTREAM.json).

PokoBuild est un mod indépendant et non officiel. Aucun fichier du jeu n’est fourni.
