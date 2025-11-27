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

(gdb) print fnR
$1 = {<text variable, no debug info>} 0x123b <fnR>
(gdb) info functions fnR
All functions matching regular expression "fnR":

Non-debugging symbols:
0x0000123b  fnR
(gdb) disas main
Dump of assembler code for function main:
   0x00001306 <+0>:	lea    0x4(%esp),%ecx
   0x0000130a <+4>:	and    $0xfffffff0,%esp
   0x0000130d <+7>:	push   -0x4(%ecx)
   0x00001310 <+10>:	push   %ebp
   0x00001311 <+11>:	mov    %esp,%ebp
   0x00001313 <+13>:	push   %edi
   0x00001314 <+14>:	push   %esi
   0x00001315 <+15>:	push   %ebx
   0x00001316 <+16>:	push   %ecx
   0x00001317 <+17>:	sub    $0x18,%esp
   0x0000131a <+20>:	call   0x10f0 <__x86.get_pc_thunk.bx>
   0x0000131f <+25>:	add    $0x2cd5,%ebx
   0x00001325 <+31>:	mov    0x4(%ecx),%edi
   0x00001328 <+34>:	cmpl   $0x3,(%ecx)
   0x0000132b <+37>:	je     0x1352 <main+76>
   0x0000132d <+39>:	sub    $0xc,%esp
   0x00001330 <+42>:	lea    -0x1eec(%ebx),%eax
   0x00001336 <+48>:	push   %eax
   0x00001337 <+49>:	call   0x1060 <puts@plt>
   0x0000133c <+54>:	add    $0x10,%esp
   0x0000133f <+57>:	mov    $0x1,%esi
   0x00001344 <+62>:	mov    %esi,%eax
--Type <RET> for more, q to quit, c to continue without paging--
   0x00001346 <+64>:	lea    -0x10(%ebp),%esp
   0x00001349 <+67>:	pop    %ecx
   0x0000134a <+68>:	pop    %ebx
   0x0000134b <+69>:	pop    %esi
   0x0000134c <+70>:	pop    %edi
   0x0000134d <+71>:	pop    %ebp
   0x0000134e <+72>:	lea    -0x4(%ecx),%esp
   0x00001351 <+75>:	ret
   0x00001352 <+76>:	sub    $0xc,%esp
   0x00001355 <+79>:	push   %edi
   0x00001356 <+80>:	call   0x12b6 <validate>
   0x0000135b <+85>:	mov    %eax,%esi
   0x0000135d <+87>:	add    $0x10,%esp
   0x00001360 <+90>:	test   %eax,%eax
   0x00001362 <+92>:	jne    0x13be <main+184>
   0x00001364 <+94>:	sub    $0xc,%esp
   0x00001367 <+97>:	lea    -0x1f98(%ebx),%eax
   0x0000136d <+103>:	push   %eax
   0x0000136e <+104>:	call   0x1060 <puts@plt>
   0x00001373 <+109>:	add    $0xc,%esp
   0x00001376 <+112>:	push   $0xa
   0x00001378 <+114>:	push   $0x0
   0x0000137a <+116>:	push   0x8(%edi)
--Type <RET> for more, q to quit, c to continue without paging--
   0x0000137d <+119>:	call   0x10a0 <strtol@plt>
   0x00001382 <+124>:	mov    %eax,-0x1c(%ebp)
   0x00001385 <+127>:	add    $0xc,%esp
   0x00001388 <+130>:	push   $0xa
   0x0000138a <+132>:	push   $0x0
   0x0000138c <+134>:	push   0x4(%edi)
   0x0000138f <+137>:	call   0x10a0 <strtol@plt>
   0x00001394 <+142>:	add    $0x10,%esp
   0x00001397 <+145>:	mov    -0x1c(%ebp),%edx
   0x0000139a <+148>:	cmp    %edx,%eax
   0x0000139c <+150>:	je     0x13a5 <main+159>
   0x0000139e <+152>:	call   0x11ed <fnr>
   0x000013a3 <+157>:	jmp    0x1344 <main+62>
   0x000013a5 <+159>:	sub    $0xc,%esp
   0x000013a8 <+162>:	lea    -0x1fab(%ebx),%eax
   0x000013ae <+168>:	push   %eax
   0x000013af <+169>:	call   0x1060 <puts@plt>
   0x000013b4 <+174>:	call   0x120d <fngrt>
   0x000013b9 <+179>:	add    $0x10,%esp
   0x000013bc <+182>:	jmp    0x1344 <main+62>
   0x000013be <+184>:	call   0x11ed <fnr>
   0x000013c3 <+189>:	mov    $0x0,%esi
   0x000013c8 <+194>:	jmp    0x1344 <main+62>
--Type <RET> for more, q to quit, c to continue without paging--c
End of assembler dump.
(gdb) disas validate
Dump of assembler code for function validate:
   0x000012b6 <+0>:	push   %esi
   0x000012b7 <+1>:	push   %ebx
   0x000012b8 <+2>:	sub    $0x28,%esp
   0x000012bb <+5>:	call   0x10f0 <__x86.get_pc_thunk.bx>
   0x000012c0 <+10>:	add    $0x2d34,%ebx
   0x000012c6 <+16>:	mov    0x34(%esp),%eax
   0x000012ca <+20>:	push   0x8(%eax)
   0x000012cd <+23>:	push   0x4(%eax)
   0x000012d0 <+26>:	lea    -0x1f1c(%ebx),%eax
   0x000012d6 <+32>:	push   %eax
   0x000012d7 <+33>:	call   0x1050 <printf@plt>
   0x000012dc <+38>:	add    $0x8,%esp
   0x000012df <+41>:	lea    0x14(%esp),%esi
   0x000012e3 <+45>:	push   %esi
   0x000012e4 <+46>:	lea    -0x1f9d(%ebx),%eax
   0x000012ea <+52>:	push   %eax
   0x000012eb <+53>:	call   0x1090 <__isoc99_scanf@plt>
   0x000012f0 <+58>:	add    $0x8,%esp
   0x000012f3 <+61>:	lea    -0x1f9a(%ebx),%eax
   0x000012f9 <+67>:	push   %eax
   0x000012fa <+68>:	push   %esi
   0x000012fb <+69>:	call   0x1030 <strcmp@plt>
--Type <RET> for more, q to quit, c to continue without paging--c
   0x00001300 <+74>:	add    $0x34,%esp
   0x00001303 <+77>:	pop    %ebx
   0x00001304 <+78>:	pop    %esi
   0x00001305 <+79>:	ret
End of assembler dump.

Preuve : Aucun call fnR dans main ou validate

Résumé de la preuve en 3 points GDB :

    print fnR → Adresse 0x5655623b

    disas fnR → Voir system("/usr/bin/env...")

    info functions → Aucun appel légitime à fnR

C'est une backdoor 100% prouvée : code caché + élévation de privilèges + aucun usage légitime.

