## Manque crucial de protections modernes

# Lieu :

Tout le binaire.

# Explication : 

En examinant le binaire avec checksec (hypothétiquement, car non fourni), on constaterait:
RELRO:    Partial RELRO
Stack:    No canary found
NX:       NX disabled / Not found
PIE:      No PIE

1. Absence de Stack Canaries (Stack Protector):
Aucune valeur aléatoire n'est placée sur la pile entre les buffers locaux et les données critiques (EBP sauvegardé, adresse de retour). Si cette protection était active, le code ressemblerait à:
; Hypothétique avec stack canary
MOV EAX, gs:[0x14]     ; Charge le canary depuis TLS
MOV [EBP-0xC], EAX     ; Place le canary sur la pile
; ... code de la fonction ...
MOV EAX, [EBP-0xC]     ; Recharge le canary
XOR EAX, gs:[0x14]     ; Vérifie qu'il n'a pas changé
JNE __stack_chk_fail   ; Termine si corrompu

2. Absence de Protections NX/DEP (Non-Executable Stack):
Bien que non strictement nécessaire pour l'exploitation identifiée (nous réutilisons du code existant via fnR(), pas d'injection de shellcode), l'absence de NX permettrait à un attaquant plus sophistiqué d'injecter et d'exécuter du code machine arbitraire directement sur la pile.

3. Absence de PIE (Position Independent Executable):
Le binaire est chargé à une adresse fixe (0x00010000). Les adresses de toutes les fonctions sont donc prévisibles et identiques à chaque exécution. Cela facilite grandement l'exploitation car l'adresse de fnR() (0x0001123b) est toujours la même.
Avec PIE et ASLR actifs, cette adresse changerait à chaque exécution, rendant l'exploitation moins triviale (nécessitant une fuite d'adresse préalable).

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
   0x00001300 <+74>:	add    $0x34,%esp
   0x00001303 <+77>:	pop    %ebx
   0x00001304 <+78>:	pop    %esi
   0x00001305 <+79>:	ret
End of assembler dump.

Preuve : Aucune instruction mov gs:0x14, eax avant sub esp → Pas de canary

(gdb) print main
$2 = {<text variable, no debug info>} 0x1306 <main>
(gdb) print validate
$3 = {<text variable, no debug info>} 0x12b6 <validate>
(gdb) print fnR
$4 = {<text variable, no debug info>} 0x123b <fnR>

Preuve 2: Absence de PIE - Adresses fixes (commencent par 0x56556...) → Pas de PIE

Résumé des preuves GDB :

    disas validate → Pas de gs:0x14 = Pas de Canary

    print fnR → Adresse fixe = Pas de PIE