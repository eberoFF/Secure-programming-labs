## Phase 4 : Identification des Vulnérabilités

# Vulnérabilité Majeure : Buffer Overflow

Comme dans l'exercice TD1, il existe un problème de gestion des entrées utilisateur. Lors de la lecture de la confirmation de l'utilisateur (y/N), vérifiez dans Ghidra la façon dont la lecture se fait. La présence d'un appel à gets(), scanf("%s", ...) sans limite, ou strcpy() sans vérification de taille indique une vulnérabilité de type buffer overflow.

Vérifiez la taille du tampon qui stocke la réponse de l'utilisateur. 

La taille du tampon est suffisante ? Que se passe‑t‑il si l'utilisateur saisit une chaîne beaucoup plus longue ? Un débordement de tampon peut écraser les variables voisines en mémoire, notamment la variable qui stocke le résultat du test des capteurs.

# Vulnérabilité Conceptuelle : Ordre des Opérations

Analysez l'ordre dans lequel les opérations sont effectuées. Le test des capteurs est-il vraiment obligatoire pour que la porte s'ouvre ? Ou bien y a-t-il un chemin dans le code qui permet de contourner ce test ? Parfois, une simple manipulation de la logique du programme (via le buffer overflow) peut sauter complètement la vérification de sécurité.

# Autres Problèmes Potentiels

Vérifiez également si le programme valide correctement le nombre et le format des arguments. Que se passe-t-il si on passe des valeurs non binaires comme arguments ? Y a-t-il une validation stricte ?

# _Ceci est un brouillon_