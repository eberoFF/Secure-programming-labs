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

#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#include "action_functions.h"
#include "validation_functions.h"

FILE *log_file = NULL;

void log_action(const char *message) {
    if (log_file) {
        time_t timer;
        char buffer[26];
        time(&timer);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", localtime(&timer));
        fprintf(log_file, "[LOG %s] %s\n", buffer, message);
        fflush(log_file);
        }
}

int main(int argc, char * argv[]) {
    int check;
    int in0;
    int in1;

    if (argc == 3) {
        // ouverture du fichier log
        log_file = fopen("door-locker.log", "a");

        log_action("Program started with 2 arguments.");
        check = validate(argv);
        if (check == 0) {
            log_action("User validated the action (Y/y).");
            puts("\nChecking values");
            in0=strtol(argv[2],NULL, 10);
            in1=strtol(argv[1],NULL, 10);
            check = fnchck(in1, in0);
            if (check == 0xf) {
                log_action("ACCESS GRANTED (fnchck returned 0xf).");
                fngrt();
            } else {
                log_action("ACCESS DENIED (fnchck failed).");
                fnr();
            }
        } else {
            log_action("VALIDATION FAILED (User did not confirm or validation error).");
            fnr();
         }
         
         if (log_file) {
            fclose(log_file); // Fermeture du fichier de log
            }
            
            check = 0;
    } else {
        puts("Usage : client <chiffre0> <chiffre1>");
        log_action("Program started without enough arguments (Usage error).");
        check = 1;
    }
    return check;
}
