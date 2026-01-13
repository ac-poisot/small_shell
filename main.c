#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>

#include "commands/g_command.h"

pid_t pid_comm_actuelle = -1;

void handler(int sig) {
    (void)sig; 
    if (pid_comm_actuelle > 0) {
        kill(pid_comm_actuelle, SIGINT);
        waitpid(pid_comm_actuelle, NULL, WNOHANG);
        pid_comm_actuelle = -1;
        write(1, "\n", 1);
    } else {
        exit(0);
    }
}

char*** split_words(char** words, int n) {
    (void)n;
    char*** res = (char***)malloc(sizeof(char**)*2);
    res[0] = words;
    res[1] = NULL;
    return res;
}

void exec_com(char** found_pipes, int n, int pipes[2], bool isfirst) {
    int size = 0;
    int i = isfirst ? 0 : 1;
    bool smaller = false;
    
    char** found_redirect = find_redirect(found_pipes[i], &smaller);
    if (found_redirect == NULL) {
        printf("This command is not valid\n");
        return;
    }

    // on sauvegarde le pointeur original ici
    // C'est l'adresse exacte du malloc fait dans find_redirect
    char* ptr_to_free = found_redirect[0]; 

    char** no_space = remove_space(found_redirect, n, &size);
    
    // On passe directement no_space (split_words est souvent inutile ici)
    char** final = new_commands(no_space[0], no_space, size);

    if (final == NULL) {
        // nettoyage si commande interne (myenv, etc)
        for(int k=0; k<size; k++) free(no_space[k]);
        free(no_space);
        if (ptr_to_free) free(ptr_to_free); // Libère copy2
        free(found_redirect);
        return;
    }

    if (pipes != NULL) {
        pid_comm_actuelle = call_fork_exec_pipe(final, pipes, isfirst);
    } else {
        pid_comm_actuelle = call_fork_exec(final);
    }

    if (pid_comm_actuelle > 0) {
        waitpid(pid_comm_actuelle, NULL, 0);
        pid_comm_actuelle = -1;
    }

    // nettoyage
    for(int k=0; k<size; k++) {
        free(no_space[k]); 
    }
    free(no_space);

    if (ptr_to_free) {
        free(ptr_to_free); // Libère la mémoire de find_redirect
    }
    free(found_redirect);

    // On libère final uniquement si c'est un nouveau tableau (alias)
    if (final != no_space) {
        free(final);
    }
}

int main() {
    struct sigaction nvt;
    memset(&nvt, 0, sizeof(nvt));
    nvt.sa_handler = handler;
    sigaction(SIGINT, &nvt, NULL);

    char input[1000];
    while (true) {
        printf("$> ");
        fflush(stdout);

        if (!fgets(input, 1000, stdin)) break;

        input[strcspn(input, "\n")] = 0;
        int n = strlen(input);
        if (n == 0) continue;
        
        char** found_pipes = find_pipes(input, n);
        if (found_pipes == NULL) {
            printf("This command is not valide\n");
            continue;
        } else if (found_pipes[1] != NULL) {
            int fd[2];
            if (pipe(fd) == -1) {
                perror("pipe");
                //continue;
            } else if (found_pipes[1] != NULL) {
            int fd[2];
            pipe(fd);
            // On lance les deux sans attendre à l'intérieur de exec_com
            // OU on s'assure que les closes sont faits.
            exec_com(found_pipes, n, fd, true);
            exec_com(found_pipes, n, fd, false);
            close(fd[0]); // Fermer ICI
            close(fd[1]); // Fermer ICI
            }
        } else {
            exec_com(found_pipes, n, NULL, true);
        }

        // ZONE DE NETTOYAGE (Correction des Leaks)
        // Si on a trouvé un pipe, find_pipes a fait un malloc pour "copy"
        // Si nb_pipes == 0, found_pipes[0] pointe vers l'input statique (pas de malloc)
        // Mais si nb_pipes == 1, found_pipes[0] pointe vers le malloc de "copy"
        if (count(input, '|') == 1) {
            free(found_pipes[0]); 
        }
        
        // libérer le tableau de pointeurs lui-même
        free(found_pipes);
    }
    return 0;
}