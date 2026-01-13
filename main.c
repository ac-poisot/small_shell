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
    // MODIF : (void)n pour supprimer le warning unused parameter
    (void)n;
    char*** res = (char***)malloc(sizeof(char**)*2);
    res[0] = words; 
    res[1] = NULL;
    return res;
}

// MODIF : Nouvelle fonction pour lancer une partie de commande sans bloquer (nécessaire pour les pipes)
pid_t launch_command_part(char* part, int n, int pipes[2], bool isfirst) {
    int size = 0;
    bool smaller = false;
    
    char** found_redirect = find_redirect(part, &smaller);
    if (found_redirect == NULL) return -1;

    char* ptr_to_free = found_redirect[0]; 
    char** no_space = remove_space(found_redirect, n, &size);
    char** final = new_commands(no_space[0], no_space, size);

    pid_t pid = -1;
    if (final != NULL) {
        if (pipes != NULL) {
            pid = call_fork_exec_pipe(final, pipes, isfirst);
        } else {
            pid = call_fork_exec(final);
        }
        if (final != no_space) free(final);
    }

    // Nettoyage mémoire
    for(int k=0; k<size; k++) free(no_space[k]);
    free(no_space);
    if (ptr_to_free) free(ptr_to_free);
    free(found_redirect);
    
    return pid;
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
        if (found_pipes == NULL) continue;

        if (found_pipes[1] != NULL) {
            int fd[2];
            if (pipe(fd) == -1) {
                perror("pipe");
            } else {
                // MODIF : Lancer les deux processus et fermer les pipes dans le parent pour éviter le blocage
                pid_t p1 = launch_command_part(found_pipes[0], n, fd, true);
                pid_t p2 = launch_command_part(found_pipes[1], n, fd, false);
                
                close(fd[0]);
                close(fd[1]);
                
                waitpid(p1, NULL, 0);
                waitpid(p2, NULL, 0);
            }
        } else {
            pid_t p = launch_command_part(found_pipes[0], n, NULL, true);
            if (p > 0) waitpid(p, NULL, 0);
        }

        // ZONE DE NETTOYAGE
        if (count(input, '|') == 1) {
            free(found_pipes[0]); 
        }
        free(found_pipes);
    }
    return 0;
}