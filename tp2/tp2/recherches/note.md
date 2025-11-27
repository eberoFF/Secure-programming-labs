## root 
Programme pas besoin accès root 

## time of check time of use (tocTOU)
function.c 
programme verif droit avec acess() 
entre access et fopen user en root possibile ecraser fichiers 

### race condition
situation carctérisé selon ordre agissement acteur système 


## buffer overflow dans heap (off-by-one)
parse_option 
strlen renvoi chaine sans \0 (cartère fin) -> malloc alloue n octets strcpy copie octets + \0 donc ajout du \0 en overflow car oublie dans malloc
corruption metadata bloc suiant -> alloc consécitive -> crash
manip précice -> exec code arbitraire en root 

## malloc sans free
function.c malloc mais pas free après 

## Denis de service
ALlocation mémoire non contrôlé. si fichier de 50go alocation de 50fo dans ram (pas possible crash)
possibilité de ecrire fichier csysteme avec accès sudo 


## faille logique
dans v1 secure race condiation car file crérer sans savoir si lien symblique l'est. 

## assertion en prod
V0 assertion lorsque fichier vide = plante or prog doit gerer erreur pas planter

## malloc non vérifier
retour malloc non vérif donc si malloc rnevoi NULL (cas si mem pleine) => crash instant 

## strcpy
remplacer par memcpy si on connait la longueure car oublie le caractère de fin \0 (of by one) 

## fuite info
programme trop verbeux donc possibilité de sonder systeme fichier en fonction erreurs 

## interger overflow
compute_info() l