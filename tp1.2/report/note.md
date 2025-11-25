## Root
Supression fonction fnR

## Scanf
Changement scnaf en fgets -> limitation taille buffer (20)
On vérfie la taille du buffer 

## Conversion entre user
rempalce atoi() par par strtol() dans le main 
atoi détecte pas échec conversion et overflow => comportement indéfini 

## logique métier
Comparer deux nombre et si identique logique trop faible 


## implémentation logs 
Ajout de logs pour garder une trace des actions (date heure input user résultat)