## Phase 1 : Méthodologie d'Analyse

Avant de plonger dans Ghidra, faisons d'abord des analyses simples. Les analyses nous donneront des indices utiles.

Premièrement, une analyse statique préliminaire a été effectuée à l'aide d'outils système pour comprendre la nature du binaire, ses dépendances et les chaînes de caractères qu'il contient. Cette phase permet d'obtenir rapidement des informations sur l'architecture cible, les bibliothèques utilisées et potentiellement des indices sur les fonctionnalités du programme.

Deuxièmement, le programme a été chargé dans Ghidra pour une analyse approfondie. Après la phase d'analyse automatique de Ghidra, qui désassemble le code et tente de le décompiler en pseudo-code C, plusieurs fenêtres deviennent disponibles : la fenêtre de listing qui montre l'assembleur, la fenêtre de décompilation qui présente une reconstruction du code source, l'arbre des symboles qui liste les fonctions et variables globales, et l'arbre des types de données. Cette analyse permet de comprendre la structure du programme, l'agencement de ses fonctions et leur logique interne.

Troisièmement, une analyse dynamique légère a été envisagée pour comprendre le comportement du programme lors de l'exécution. Bien que non réalisée de manière exhaustive dans ce rapport, cette approche consisterait à exécuter le programme avec différents arguments et observer ses réactions. Enfin, la synthèse de toutes ces informations permet de construire un modèle de menace et d'identifier les vulnérabilités critiques.

# _Ceci est un brouillon_
