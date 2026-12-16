PokoBuild 1.2.1 • Pokopia 3.0.0 sous Windows x64
Créateur du mod — Lunark

PokoBuild est distribué sous licence MIT. Voir LICENSE.
Le SDK Modtopia et le code issu de Pokopia Pace sont sous licence MIT.
Les mentions originales figurent dans SDK-LICENSE et PACE-LICENSE.
Crédits aux contributeurs de Modtopia et de Pokopia Pace.

Installation et réglages
Remplace l’ancienne version de Pokopia Builder. Désactive Pokopia Pace pour éviter les conflits. Utilise ce mod en solo uniquement.
L’identifiant pokopia_builder reste inchangé pour conserver les réglages existants.
Pour reproduire les essais, active la construction gratuite et l’option à un seul Pokémon. Règle le temps sur 0,1 pour réduire la durée de 90 %.
Ferme puis rouvre le menu après chaque changement.
L’option expérimentale conserve la première spécialité active. Les chantiers scénarisés restent inchangés.

Les messages du journal commencent par PKBUILDER.

Compilation et tests
clang -target x86_64-pc-windows-msvc -ffreestanding -fno-builtin -fno-stack-protector -O2 -Wall -Wextra -Werror -Icompat -Ivendor/modtopia/sdk/include -c mod.c -o mod.obj
lld-link /dll /noentry /nodefaultlib /out:bin/windows-x64/mod.dll mod.obj
clang -Wall -Wextra -Werror test_worker_plan.c -o test_worker_plan && ./test_worker_plan
