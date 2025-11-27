#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#include <assert.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>
#include "hidden_functions.h"

int write_file(unsigned char hash[SHA256_DIGEST_LENGTH], const char * out) {
    FILE * fdout = fopen(out, "w");
    if (fdout == NULL) {
        perror("fopen output");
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
        perror("fopen input");
        return -1;
    }

    /* FIX: DoS Memory - Chunk reading */
    SHA256_CTX sha256;
    SHA256_Init(&sha256);

    const size_t buffer_size = 4096;
    unsigned char buffer[4096];
    size_t bytes_read = 0;

    while ((bytes_read = fread(buffer, 1, buffer_size, fdin)) > 0) {
        SHA256_Update(&sha256, buffer, bytes_read);
    }

    SHA256_Final(hash, &sha256);
    fclose(fdin);
    return 0;
}