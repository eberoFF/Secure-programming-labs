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