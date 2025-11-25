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
    int a;
    char buffer[20];
    printf("You entered %s and %s. \nDo you agree ? (Y,n):\n", argv[1], argv[2]);
    if (fgets(buffer,sizeof(buffer), stdin)==NULL){
        printf("Erreur lecture");
    }
    a=strcmp(buffer, "Y") && strcmp(buffer, "y");
    printf("%d \n",a);
    return strcmp(buffer, "Y") && strcmp(buffer, "y");
}
