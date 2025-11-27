## Compréhension du Contexte

D'après le scénario, nous devons analyser un vieux système de verrouillage de porte datant de 2002. Le système lit deux signaux binaires (1 bit chacun) provenant de capteurs A et B, effectue un test, puis demande à l'utilisateur via un terminal UART s'il souhaite ouvrir la porte.
Notre test montre que le programme prend deux arguments : ./door-locker 0 1 suggère que ces arguments représentent probablement les états des deux capteurs (0 ou 1).

L'analyse a été réalisée principalement avec Ghidra, un outil de rétro-ingénierie développé par la NSA, complété par des utilitaires système standard tels que strings, file, objdump et ldd. L'exécutable fourni est un binaire ELF 32 bits pour architecture x86, compilé avec GCC 12.2.0 sous Debian.

# _Ceci est un brouillon_
