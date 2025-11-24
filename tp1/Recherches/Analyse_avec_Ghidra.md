## Phase 2 : Analyse avec Ghidra

Configuration initiale
Ouvrez Ghidra et créez un nouveau projet. Importez le fichier door-locker et laissez l'analyse automatique se faire complètement. Une fois terminée, vous devriez voir apparaître plusieurs fenêtres importantes.

# Navigation dans le code

Allez directement à la fonction main via l'arbre des symboles (Symbol Tree). La fenêtre de décompilation vous montrera une version en pseudo-C du code assembleur. Comme pour l'exercice pw_checker, Ghidra va vous aider à comprendre la logique du programme.

Observez attentivement la structure du main. Vous devriez identifier plusieurs éléments clés : la vérification du nombre d'arguments (argc), la récupération des valeurs des capteurs depuis argv, et surtout le test logique effectué sur ces valeurs.
# Le test logique critique

Le cœur du programme se trouve dans la condition qui décide si la porte s’ouvre. D’après le schéma, les deux capteurs envoient des signaux binaires. Le programme doit tester les valeurs des capteurs. Vérifiez comment les arguments sont convertis (probablement avec atoi ou une fonction similaire) et quelle opération booléenne le programme applique.

Il y a de fortes chances que vous trouviez une condition du type : si (Capteur_A OP Capteur_B), où OP pourrait être AND, OR, XOR, ou autre chose. C'est la logique métier du système de sécurité.

# L'interaction utilisateur

Après le test des capteurs, le programme devrait demander confirmation à l'utilisateur. Cherchez dans le code décompilé les appels à printf (pour afficher "Are you sure? (y/N)") et à scanf ou getchar pour lire la réponse.

# _Ceci est un brouillon_