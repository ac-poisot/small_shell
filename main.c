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
    char*** res = (char***)malloc(sizeof(char**)*n+1);
    res[0] = words; // Simplification pour ton cas actuel
    return res;
}

void exec_com(char** found_pipes, int n, int pipes[2], bool isfirst) {
    int size = 0;
    int i = isfirst ? 0 : 1;
    bool smaller = false;
    char** found_redirect = find_redirect(found_pipes[i], &smaller);

    if (found_redirect == NULL) {
        printf("This command is not valide\n");
        return;
    }

    char** no_space = remove_space(found_redirect, n, &size);
    char*** separated = split_words(no_space, size);
    
    char** final = new_commands(separated[0][0], separated[0], size);

    // Si final est NULL, c'était une commande interne (myenv/myinfo) déjà traitée
    if (final == NULL) {
        // Libération de la mémoire de remove_space
        for(int k=0; k<size; k++) free(no_space[k]);
        free(no_space);
        free(found_redirect);
        free(separated);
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

    // Nettoyage
    for(int k=0; k<size; k++) free(no_space[k]);
    free(no_space);
    free(final); 
    free(found_redirect);
    free(separated);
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
        } else if (found_pipes[1] != NULL) {
            int fd[2];
            if (pipe(fd) == -1) {
                perror("pipe");
                continue;
            }
            exec_com(found_pipes, n, fd, true);
            exec_com(found_pipes, n, fd, false);
            close(fd[0]);
            close(fd[1]);
        } else {
            exec_com(found_pipes, n, NULL, true);
        }
        free(found_pipes);
    }
    return 0;
}