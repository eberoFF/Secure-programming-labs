## Connexions avec "Introduction to Secure Programming"

# Buffer Overflow: Du Cours à la Pratique

Enseignement du Cours (Slides 43-54):
Le cours présente le mécanisme classique du buffer overflow avec un exemple pédagogique utilisant gets():

int check(void) {
    char buffer[40];
    int ok = 0;
    gets(buffer);  // Vulnérable
    return ok;
}

Le cours démontre avec des diagrammes de pile comment une entrée de 48 caractères peut écraser l'adresse de retour pour détourner le flux d'exécution vers une adresse arbitraire (0xdead56a5 dans l'exemple).

# Application dans door-locker:

La fonction validate() (adresse 0x000112b6) présente exactement la même vulnérabilité:

int validate(char **argv) {
    char buffer[20];  // Buffer de 20 octets
    // ... affichage ...
    scanf("%s", buffer);  // VULNÉRABILITÉ IDENTIQUE
    return strcmp(buffer, "Y");
}

Citation Directe du Cours (Slide 43):

"The call to gets(b) read a line from stdin and stores it in b. It does not check bounds."

# Mitigations: Théorie vs. Absence Pratique

Enseignement du Cours (Slides 48-51):
Le cours présente quatre niveaux de protection contre les buffer overflows:

1. Stack Canaries (slide 48): Valeurs aléatoires détectant les corruptions
2. Non-Executable Stack (NX/DEP) (slide 49): Empêche l'exécution de code injecté
3. ASLR (slide 50): Randomise les adresses mémoire
4. PIE + ASLR (slide 51): Randomise également les adresses du code

Constatation dans door-locker:
Notre analyse (section 5.4) révèle l'absence totale de ces protections. Le cours affirme (slide 51):

"Saved? No! Return-oriented programming (R.O.P.) exploits still exists..."

# Solution Recommandée: Application Directe

Enseignement du Cours (Slide 54):

char buffer[40];
char * result = fgets(b, 40, stdin);  // SAFE
if (result == NULL) {
    // Error handling
}

Notre Correction Proposée (Section 7.1):

char buffer[20];
if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
    fprintf(stderr, "Erreur de lecture\n");
    return -1;
}