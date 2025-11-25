/**
 * @file validation_functions.c
 * @author Alan Onyme
 * 
 * @version 5.3
 * @date 2002-02-16
 * 
 * @copyright Copyright (c) 2002 Alan Onyme
 * 
 */
#include <stdio.h>
#include <string.h>

#include "validation_functions.h"

int fnchck(int a, int b) {
    int check;

    if (b == a) {
        puts("Valid access.");
        check = 0xf;
    } else {
        check = 0;
    }
    return check;
}

int validate(char * argv[]) {
    char buffer[20];
    printf("You entered %s and %s. \nDo you agree ? (Y,n):\n", argv[1], argv[2]);
    
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) { 
        return 1; }
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n')
        {
            buffer[--len] = '\0';
        }
    return strcmp(buffer, "Y") && strcmp(buffer, "y");
}
