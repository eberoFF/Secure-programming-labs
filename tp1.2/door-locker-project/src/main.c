/**
 * @file main.c
 * @author Alan Onyme
 * 
 * @version 5.3
 * @date 2002-02-16
 * 
 * @copyright Copyright (c) 2002 Alan Onyme
 * 
 */
#include <stdio.h>
#include <stdlib.h>

#include "action_functions.h"
#include "validation_functions.h"

int main(int argc, char * argv[]) {
    int check;
    int in0;
    int in1;

    if (argc == 3) {
        check = validate(argv);
        if (check == 1) {
            puts("\nChecking values");
            strtol(argv[2],NULL, in0);
            strtol(argv[1],NULL, in1);
            check = fnchck(in1, in0);
            if (check == 0xf) {
                fngrt();
            } else {
                fnr();
            }
        } else {
            fnr();
        }
        check = 0;
    } else {
        puts("Usage : client <chiffre0> <chiffre1>");
        check = 1;
    }
    return check;
}
