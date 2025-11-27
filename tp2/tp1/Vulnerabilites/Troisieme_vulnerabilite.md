## Authentification trop simpliste

# Lieu :

        0001137d e8 1e fd        CALL       <EXTERNAL>::strtol                               long strtol(char * __nptr, char 
                 ff ff
        00011382 89 45 e4        MOV        dword ptr [EBP + local_24],EAX
        00011385 83 c4 0c        ADD        ESP,0xc
        00011388 6a 0a           PUSH       0xa
        0001138a 6a 00           PUSH       0x0
        0001138c ff 77 04        PUSH       dword ptr [EDI + 0x4]
        0001138f e8 0c fd        CALL       <EXTERNAL>::strtol                               long strtol(char * __nptr, char 
                 ff ff
        00011394 83 c4 10        ADD        ESP,0x10
        00011397 8b 55 e4        MOV        EDX,dword ptr [EBP + local_24]
        0001139a 39 d0           CMP        EAX,EDX

# Explication

Cette logique présente cinq faiblesses majeures:

1. 
Absence de Secret: Aucune valeur secrète n'est vérifiée. Le test vérifie uniquement que deux valeurs fournies par l'utilisateur sont égales entre elles, pas qu'elles correspondent à une valeur attendue stockée de manière sécurisée.

2. 
Trivialité du Contournement: Un attaquant connaissant cette logique (ce qui est trivial après analyse du binaire) peut satisfaire le test en fournissant deux valeurs identiques arbitraires: ./door-locker 1234 1234 ou ./door-locker 9999 9999 fonctionneront tous deux.

3. 
Absence de Cryptographie: Aucun hachage, aucune signature, aucun challenge-response. Les valeurs transitent en clair sans vérification d'intégrité ou d'authenticité.

4. 
Pas de Vérification de Provenance: Le programme accepte directement les arguments de la ligne de commande sans vérifier qu'ils proviennent effectivement des capteurs matériels.

5. 
Confusion Conceptuelle: La logique confond la consistance des capteurs (vérification que deux capteurs donnent la même lecture) avec l'authentification (vérification que les lectures prouvent une condition légitime).

# Sécurité : 

Action pour fix fortement recommandé - Cette vulnérabilité révèle une incompréhension fondamentale des principes de sécurité