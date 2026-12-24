# PokoBuild

**Version 1.2.2 — Lunark — Pokémon Pokopia 3.0.0 — Recompia — Solo uniquement**

PokoBuild simplifie les chantiers ordinaires : construction gratuite, délai réduit jusqu'à 90 % et un seul Pokémon pour la construction, la relocalisation et la démolition. Les trois options peuvent être configurées indépendamment.

## Compatibilité

Le paquet universel prévu contient cinq bibliothèques natives et un seul manifeste. Recompia choisit celle qui correspond à l'appareil. Les plateformes incluses sont toujours précisées dans `mod.toml`.

| Plateforme | Recompia de référence | État du portage |
| --- | --- | --- |
| Windows x64 | 0.25.5 / 0.25.11 | Logique 1.2.1 testée en jeu sur 0.25.5 ; binaire conservé |
| Linux x64 (dont Steam Deck) | 0.25.11 | Compilé, tests simulés réussis ; jeu à valider |
| Linux ARM64 | 0.25.11 | Compilation prévue par GitHub Actions ; jeu à valider |
| Android ARM64 | 0.25.11 | Compilation prévue par GitHub Actions ; jeu à valider |
| macOS Apple Silicon | 0.25.10 / 0.25.11 | Compilation prévue par GitHub Actions ; jeu à valider |

Aucune compatibilité avec d'autres versions du jeu, les Mac Intel, Windows ARM64 natif ou iOS n'est annoncée.

## Installation

1. Sauvegardez votre partie et fermez Recompia.
2. Téléchargez le fichier `.pkmod` correspondant à la version publiée dans **Releases**. Ne le décompressez pas.
3. Dans Recompia, ouvrez le dossier des mods depuis l'onglet **Mods**. Placez le fichier dans ce dossier, en retirant toute ancienne version de PokoBuild. Sur Android, le dossier est `Recompia/mods`.
4. Activez PokoBuild et autorisez son code si Recompia le demande. Si Recompia demande de relancer la configuration du jeu, faites-le.
5. Configurez les fonctionnalités selon vos préférences et lancez le jeu en solo.

Désactivez tout autre mod proposant une ou plusieurs fonctionnalités identiques à celles de PokoBuild afin d'éviter les conflits.

## Réglages

| Option | Par défaut | Exemple |
| --- | --- | --- |
| Construction gratuite | Désactivée | Activée : pas de matériaux |
| Temps de construction | 1,0 | 0,1 : 60 min deviennent 6 min |
| Chantiers avec un seul Pokémon | Désactivée | Activée : conserve la première spécialité active |

Fermez et rouvrez le menu du chantier après un changement. Les chantiers scénarisés restent inchangés par l'option à un seul Pokémon. Cette option a été testée sur plusieurs bâtiments sous Windows. La démolition a également été validée par Lunark.

## Signaler un bug

Choisissez le [formulaire français](https://github.com/Tamax71/PokoBuild/issues/new?template=bug_report_fr.yml) ou le [formulaire anglais](https://github.com/Tamax71/PokoBuild/issues/new?template=bug_report_en.yml). Joignez le journal de la session et une capture des paramètres. Les lignes utiles commencent par `PKBUILDER`.

Ne publiez pas vos sauvegardes ni vos informations personnelles dans les issues. Une sauvegarde ne sera demandée qu'en cas de besoin, par un canal approprié.

## Compilation du paquet universel

Le code C d'origine est conservé. La construction native est définie dans [scripts/build.py](scripts/build.py) et la création d'un paquet dans [scripts/pack.py](scripts/pack.py). La CI [build.yml](.github/workflows/build.yml) est manuelle et ne publie rien automatiquement. Elle refuse de produire un paquet universel s'il manque une plateforme. Voir [COMPILATION.md](COMPILATION.md).

## Code et licence

Projet conçu et testé par Lunark avec l'aide de l'IA pour la programmation.

- PokoBuild : [MIT](LICENSE).
- Réduction des délais adaptée de [Pokopia Pace](https://github.com/imhlq/pokopia-pace) : [licence originale](third-party/PACE-LICENSE).
- SDK Modtopia : [licence originale](third-party/SDK-LICENSE) et [provenance](vendor/modtopia/UPSTREAM.json).

PokoBuild est un mod indépendant et non officiel. Aucun fichier du jeu n'est fourni.
