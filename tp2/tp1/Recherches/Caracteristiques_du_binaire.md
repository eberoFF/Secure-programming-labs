## Localisation dans Ghidra et Adresses Critiques:

L'exécutable commence à l'adresse 0x00010000 (en-tête ELF). Les fonctions critiques identifiées sont localisées aux adresses suivantes:

* main() à 0x00011306 : point d'entrée de la logique principale
* validate() à 0x000112b6 : gestionnaire de confirmation utilisateur — EMPLACEMENT DE LA VULNÉRABILITÉ CRITIQUE
* fnR() à 0x0001123b : fonction d'escalade de privilèges — BACKDOOR
* fngrt() à 0x0001120d : ouverture normale de la porte
* fnr() à 0x000111ed : état de porte verrouillée
* fnchck() à 0x0001127a : fonction de vérification non utilisée (code mort)

# _Ceci est un brouillon_