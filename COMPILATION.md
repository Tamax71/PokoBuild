# Générer le paquet universel PokoBuild 1.2.2

Le paquet Windows/Linux x64 a été créé localement. Les compilateurs ARM et macOS n'étaient pas disponibles : les trois autres bibliothèques ne sont pas encore fournies. La chaîne de compilation ci-dessous doit réussir avant de publier un paquet universel.

## Sur GitHub (sans programmation)

1. Extraire **PokoBuild-1.2.2-source.zip**.
2. Dans le dépôt Tamax71/PokoBuild, importer le contenu de l'archive **en préservant les dossiers**, y compris le dossier caché `.github`. Pour conserver tous les dossiers, GitHub Desktop est recommandé.
3. Valider les modifications sur `main` (commit et push). Ne pas déposer seulement le ZIP.
4. Ouvrir l'onglet **Actions**, choisir **PokoBuild - Compiler toutes les plateformes**, cliquer sur **Run workflow**, puis confirmer sur `main`.
5. Attendre que tous les jobs soient verts. Ouvrir le résultat du workflow, puis télécharger l'artefact **PokoBuild-universel** en bas de page.
6. Extraire le ZIP de l'artefact. Il doit contenir **PokoBuild-1.2.2.pkmod** et **SHA256SUMS.txt**.
7. Dans **Releases**, créer une version `v1.2.2`, joindre le fichier `.pkmod` (pas les binaires individuels) et le présenter comme portage multiplateforme à valider en jeu. Si un job échoue, ne pas publier un paquet incomplet comme universel.

Ce workflow ne modifie pas vos Releases et n'utilise pas de jeton d'écriture. Les formulaires de bug français et anglais se trouvent dans `.github/ISSUE_TEMPLATE/`.

## Développement local

Prérequis : Python 3.11+, C compiler, outils de plate-forme. Le binaire Windows est celui déjà testé en jeu sous 1.2.1 ; son hash SHA-256 est vérifié pour éviter de le remplacer par inadvertance. Il ne contient que le code du mod, pas de fichier du jeu.

```sh
python scripts/build.py windows-x64
python scripts/build.py linux-x64 --cc gcc
python scripts/build.py linux-arm64
python scripts/build.py android-arm64 --ndk /chemin/vers/android-ndk
python scripts/build.py macos-arm64
python scripts/pack.py
```

Les commandes sont à exécuter sur leurs environnements adaptés (macOS avec Apple Clang ; Android NDK r27+ sur Linux x64 ; Linux ARM64 avec GCC ou Clang/LLD en cross-compilation sur Linux x64). Le packer ne produit pas le fichier universel si une seule des cinq bibliothèques manque, si son format ou son architecture ne correspond pas, ou si les exports attendus sont absents.

Pour le paquet limité à Windows/Linux x64, utiliser :
```sh
python scripts/pack.py --partial-x64
```

## Vérifications

- Identifiant `pokopia_builder`, 9 hooks, 3 paramètres et mots d'instructions conservés.
- Windows : DLL originale du paquet 1.2.1 conservée byte pour byte, exports vérifiés.
- Linux x64 : bibliothèque ELF x86-64, sans dépendance dynamique externe ; tests de la logique de sélection et tests sur faux hôte Modtopia réussis.
- SDK : vérification des offsets des champs utilisés entre le SDK d'origine et les headers de Recompia 0.25.11 : identiques.
- Le faux hôte vérifie les 9 callbacks, le filtrage de build, la gratuité, la durée, le travailleur unique, le retour à l'état initial lors d'échecs d'écriture, la restriction solo et les changements de paramètres.
- Linux ARM64 et macOS : la CI lance les tests sur leurs architectures réelles. Android : la CI compile et vérifie l'ELF ARM64 et les exports, sans exécuter le jeu.
- Le workflow n'a pas été exécuté depuis cet environnement. Le fonctionnement en jeu sur Linux, Android et macOS reste à confirmer ; aucun test en jeu n'a été simulé comme un vrai test.

La source de logique conserve la chaîne journal `PKBUILDER 1.2.1` pour respecter le binaire Windows déjà validé : le manifeste déclare 1.2.2. Le nouveau paquet n'est pas une mise à jour de la logique métier, mais un portage.
