## Phase 3 : Modèle de Menace

Avant d'identifier les vulnérabilités, établissons ce que le système devrait protéger. Le door-locker doit garantir que la porte ne s'ouvre que si deux conditions sont satisfaites : le test des capteurs est positif ET l'utilisateur confirme explicitement. 

Les capteurs sont physiquement inaccessibles (derrière la porte), donc on suppose qu'un attaquant ne peut pas les manipuler directement. En revanche, l'attaquant pourrait potentiellement interagir avec le terminal UART ou tenter de manipuler les arguments du programme.

# _Ceci est un brouillon_