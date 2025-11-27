## Buffer overflow détecté dans la fonction _validate()_

# Lieu :

        000112df 8d 74 24 14     LEA        ESI=>local_20,[ESP + 0x14]
        000112e3 56              PUSH       ESI
        000112e4 8d 83 63        LEA        EAX,[EBX + 0xffffe063]=>DAT_00012057             = 25h    %
                 e0 ff ff
        000112ea 50              PUSH       EAX=>DAT_00012057                                = 25h    %
        000112eb e8 a0 fd        CALL       <EXTERNAL>::__isoc99_scanf                       undefined __isoc99_scanf()
                 ff ff

# Explication : 

Un buffer d'environ 20 octets est allouée dans la pile (local_20). La fonction scanf est appelée avec la chaîne de format « %s », qui lit une ligne entière à partir de stdin jusqu'à un espace blanc sans limitation de taille. Cette vulnérabilité classique du langage C permet à un attaquant d'écrire des données arbitraires au-delà des limites de la mémoire tampon.

# Sécurité : 

Critique - Cela permet l'execution du code de façon arbitraire 

# Analyse des causes profondes : 

Le programmeur a utilisé scanf avec le format « %s », en supposant que les entrées utilisateur seraient raisonnables. En 2002, la sensibilisation à la sécurité était moindre, et le programme est antérieur à la généralisation des exploits par débordement de tampon. De plus, aucune vérification des limites ni aucune alternative plus sûre (comme fgets avec des limites de taille) n'ont été utilisées. La décision de stocker la confirmation de l'utilisateur dans un tampon de pile plutôt que d'utiliser des méthodes d'E/S plus sûres représente un défaut de conception fondamental.

# Test de l'exploit : 

Injecter un motif connu et regarder ce qui arrive dans EIP (adresse de retour) au moment du crash.

Voir les screenshots du test sous gdb.

l’adresse de retour contient x42424242 (qui correspond à "DDDD"), la séquence DDDD s’est retrouvée à la place de l’adresse de retour.