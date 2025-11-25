## Présence d'une backdoor dans la fonction _fnR()_

# Lieu : 

        00011250 50              PUSH       EAX=>s_Opened._0001201c                          = "Opened."
        00011251 e8 0a fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        00011256 8d 83 39        LEA        EAX,[EBX + 0xffffe039]=>s_Be_careful,_you_are_   = "Be careful, you are ROOT !\n"
                 e0 ff ff
        0001125c 89 04 24        MOV        dword ptr [ESP]=>local_1c,EAX=>s_Be_careful,_y   = "Be careful, you are ROOT !\n"
        0001125f e8 fc fd        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        00011264 8d 83 7c        LEA        EAX,[EBX + 0xffffe07c]=>s_/usr/bin/env_PS1="SU   = "/usr/bin/env PS1=\"SUPPOSED R
                 e0 ff ff
        0001126a 89 04 24        MOV        dword ptr [ESP]=>local_1c,EAX=>s_/usr/bin/env_   = "/usr/bin/env PS1=\"SUPPOSED R
        0001126d e8 fe fd        CALL       <EXTERNAL>::system                               int system(char * __command)
                 ff ff
        00011272 89 04 24        MOV        dword ptr [ESP]=>local_1c,EAX
        00011275 e8 06 fe        CALL       <EXTERNAL>::exit                                 void exit(int __status)
                 ff ff
                             -- Flow Override: CALL_RETURN (CALL_TERMINATOR)

# Explication : 
 
La fonction fnR() n'est jamais appelée dans le flux d'exécution normal. Il n'existe aucune référence directe à cette fonction dans main(), validate(), ou toute autre fonction légitime. Cela prouve qu'il s'agit soit d'une backdoor intentionnelle, soit de code de débogage laissé par négligence — dans les deux cas, c'est inacceptable dans un système de sécurité en production.

# Sécurité :

Assez critique - Élévation privilèges complète

# Preuve :
0x1126d: CALL system("/usr/bin/env PS1=\"SUPPOSED ROOT SHELL > \" pash")
0x11275: CALL exit(system_retval)