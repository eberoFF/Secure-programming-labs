## Manque crucial de protections modernes

# Lieu :

Tout le binaire.

# Explication : 

En examinant le binaire avec checksec (hypothétiquement, car non fourni), on constaterait:
RELRO:    Partial RELRO
Stack:    No canary found
NX:       NX disabled / Not found
PIE:      No PIE

; PROLOGUE avec canary (ce qu'on devrait voir si protégé)
push   ebp
mov    ebp, esp
sub    esp, <taille>
mov    eax, gs:[0x14]      ; OU fs:[0x28] sur certains systèmes
mov    [ebp-0xC], eax      ; Stockage du canary

; ÉPILOGUE avec canary (ce qu'on devrait voir si protégé)
mov    eax, [ebp-0xC]
xor    eax, gs:[0x14]
jne    __stack_chk_fail    ; Appel si canary corrompu
leave
ret

1. Absence de Stack Canary - Preuve par le Code Assembleur
Méthode d'analyse
Un stack canary se manifeste dans le code assembleur par un schéma caractéristique au début et à la fin de chaque fonction vulnérable :
Analyse de validate (fonction vulnérable)

validate:
   0x000012b6 <+0>:    push   %esi
   0x000012b7 <+1>:    push   %ebx
   0x000012b8 <+2>:    sub    $0x28,%esp        ; Allocation du buffer
   0x000012bb <+5>:    call   __x86.get_pc_thunk.bx
   ; ... code ...
   0x00001300 <+74>:   add    $0x34,%esp
   0x00001303 <+77>:   pop    %ebx
   0x00001304 <+78>:   pop    %esi
   0x00001305 <+79>:   ret                      ; Retour SANS vérification

Constats :

* Aucun accès au segment gs: ou fs: dans tout le prologue
* Aucune comparaison avant le ret avec appel potentiel à __stack_chk_fail
* La fonction __stack_chk_fail n'apparaît pas dans les imports du binaire (.dynsym ne la contient pas)

Vérification via les symboles importés (Ghidra)
Dans la section .dynstr, on trouve :
strcmp, puts, printf, __cxa_finalize, exit, strtol, __isoc99_scanf, system

__stack_chk_fail est absent → Confirmation qu'aucune protection canary n'est liée.

2. Absence de PIE - Analyse Nuancée

Preuve par les adresses d'exécution (GDB)

(gdb) print main
\$2 = {<text variable, no debug info>} 0x1306 
(gdb) print fnR
\$4 = {<text variable, no debug info>} 0x123b

Ces adresses (0x1306, 0x123b) sont les offsets relatifs dans le binaire. Pour vérifier si PIE + ASLR sont efficaces, il faut examiner les adresses à l'exécution :

(gdb) break main
Breakpoint 1 at 0x1317
(gdb) run 1 1 
Starting program: /ubs/fukuisaurus/home.1/1/e2100011/Mes documents/Master/M1/Secure Programming/Project Lab/tp1/door-locker 1 1
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib64/libthread_db.so.1".

Breakpoint 1, 0x56556317 in main ()
Missing rpms, try: dnf --enablerepo='*debug*' install glibc-debuginfo-2.34-231.el9_7.2.i686
(gdb) print &main
$1 = (<text variable, no debug info> *) 0x56556306 <main>
(gdb) run 1 1 
The program being debugged has been started already.
Start it from the beginning? (y or n) y
Starting program: /ubs/fukuisaurus/home.1/1/e2100011/Mes documents/Master/M1/Secure Programming/Project Lab/tp1/door-locker 1 1
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib64/libthread_db.so.1".

Breakpoint 1, 0x56556317 in main ()
(gdb) print &main
$2 = (<text variable, no debug info> *) 0x56556306 <main>

# Lien avec le cours : 

Application à door-locker : L'attaque identifiée (ret2func vers fnR) est une forme simplifiée de ROP. Même avec toutes les protections actives, si l'attaquant peut :

1. Fuiter une adresse (leak)
2. Calculer l'offset vers fnR
3. Écraser l'adresse de retour

→ L'exploitation reste possible.