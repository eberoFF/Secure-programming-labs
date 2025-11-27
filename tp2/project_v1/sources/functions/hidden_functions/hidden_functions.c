#include <assert.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>

#include "hidden_functions/hidden_functions.h"

int write_file(unsigned char hash[SHA256_DIGEST_LENGTH], const char * out) {
    FILE * fdout = fopen(out, "w");
    if (fdout == NULL) {
        perror("fopen output file");
        return -1;
    }

    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        fprintf(fdout, "%02x", hash[i]);
    }
    fprintf(fdout, "\n");

    fclose(fdout);

    return EXIT_SUCCESS;
}

int compute_confirmation(const char * in, unsigned char hash[SHA256_DIGEST_LENGTH]) {
    FILE * fdin = fopen(in, "r");
    if (fdin == NULL) {
        perror("fopen input file"); // Permet de voir l'erreur si TOCTOU bloqué
        return -1;
    }

    const int error = fseek(fdin, 0L, SEEK_END);
    if (error) {
        perror("fseek");
        return -1;
    }

/* CORRECTION DOS MEMOIRE : Lecture par blocs (Chunking) */
    
    // 1. Initialiser le contexte SHA256
    SHA256_CTX sha256;
    SHA256_Init(&sha256);

    // 2. Préparer un tampon de taille fixe (4 Ko)
    const size_t buffer_size = 4096;
    unsigned char buffer[4096];
    size_t bytes_read = 0;

    // 3. Lire le fichier petit bout par petit bout
    while ((bytes_read = fread(buffer, 1, buffer_size, fdin)) > 0) {
        // Mettre à jour le hash avec ce qu'on vient de lire
        SHA256_Update(&sha256, buffer, bytes_read);
    }

    // 4. Finaliser le hash
    SHA256_Final(hash, &sha256);

    fclose(fdin);
    
    // Plus aucun malloc dangereux ici !
    return 0;
}
