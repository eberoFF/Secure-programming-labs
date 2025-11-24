## Phase 6 : Mitigations

Au niveau système : limitez l'accès au terminal UART, utilisez des mécanismes d'authentification supplémentaires, ou isolez le programme dans un environnement restreint.

À la compilation : activez les protections modernes comme le stack canary (-fstack-protector-all), ASLR (Address Space Layout Randomization), et NX bit (non-executable stack). Compilez avec -Wall -Wextra pour détecter les avertissements.

Dans le code, remplacez les fonctions dangereuses (gets, strcpy) par les équivalents sécurisés (fgets, strncpy). Validez rigoureusement les entrées. Séparez clairement la logique de sécurité (test des capteurs) de l’interface utilisateur.

# _Ceci est un brouillon_