#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

# include "commands/g_command.h"

int main() {
    // TODO: Ici on remplacera normalement par le fait qu'on est censé attraper l'interruption (Ctrl-D/Ctrl-C)
    // (Sauf que personne ne se souvient du TP donc on laissera true)
    char* input;
    while (true) {
        input = malloc(1000 * sizeof(char)); // on alloue de la mémoire --> tas

        printf( "$>" );
        fflush( stdout );
        scanf( "%[^\n]", input );
        fgetc( stdin ); 
        int n = strlen(input);

        // Traitement de la commande en question, stockée dans input
        char** found_pipes = find_pipes(input, n);
        if (found_pipes == NULL) {
            printf("This command is not valide\n");
        } else if (found_pipes[1] != NULL) {
            // TODO : faire le pipe, puis continuer avec find_redirect et remove_space avant d'appeler new_commands puis call_fork_exec
        } else {
            // pas de pipe -> recherche de < ou >
            char** found_redirect = find_redirect(found_pipes);
            if (found_redirect == NULL) {
            printf("This command is not valide\n");
            } else if (found_redirect[1] != NULL) {
                // TODO : faire la redirection puis continuer avec find_redirect et remove_space avant d'appeler new_commands puis call_fork_exec
            } else {
                // pas de redirect -> retirer les espaces
                char** no_space = remove_space(found_redirect, n);
                char** final = new_commands(no_space[0], no_space, n);
                call_fork_exec(final);
                free(final);
                free(no_space);
            }
            free(found_redirect);
        }
        free(found_pipes);
        
        // Fin
        free(input); // libérer la mémoire
    }
}