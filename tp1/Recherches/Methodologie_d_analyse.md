## Phase 1 : Méthodologie d'Analyse

# Voici la réponse de l'utilisateur 

Avant de plonger dans Ghidra, faisons d'abord des analyses simples. Les analyses nous donneront des indices utiles.

Première exploration avec les outils système

Commencez par exécuter quelques commandes pour identifier le fichier.

La commande file door‑locker indique si le fichier est un binaire 32 bits ou 64 bits, s’il est strippé (sans symboles de débogage) et quel est son format. Ensuite, la commande strings door‑locker montre les messages lisibles qui se trouvent dans le binaire.

Essayez plusieurs combinaisons d’arguments pour observer le comportement du programme. Testez ./door-locker 0 0, ./door-locker 1 0, ./door-locker 1 1, sans argument ou avec trop d’arguments. Notez ce que le programme affiche et le code de retour du programme (obtenez le avec echo $?).

# _Ceci est un brouillon_
