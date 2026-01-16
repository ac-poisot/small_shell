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
#include <readline/readline.h>
#include <readline/history.h>

#include "commands/g_command.h"

pid_t pid_comm_actuelle = -1;

// Gestionnaire de signal (Ctrl+C) optimisé pour readline
void handler(int sig) {
    (void)sig; 
    if (pid_comm_actuelle > 0) {
        kill(pid_comm_actuelle, SIGINT);
        pid_comm_actuelle = -1;
        write(1, "\n", 1);
    } else {
        write(1, "\n", 1);
        rl_on_new_line();
        rl_replace_line("", 0);
        rl_redisplay();
    }
}

char*** split_words(char** words, int n) {
    (void)n;
    char*** res = (char***)malloc(sizeof(char**)*2);
    res[0] = words; 
    res[1] = NULL;
    return res;
}

pid_t launch_command_part(char* part, int n, int pipes[2], bool isfirst) {
    if (part == NULL) return -1;

    int size = 0;
    bool smaller = false;
    int both = -1;
    pid_t pid = -1;
    
    char** found_redirect = find_redirect(part, &smaller, &both);
    if (found_redirect == NULL) return -1;

    char** no_space = remove_space(found_redirect, n, &size);

    if (found_redirect[1] != NULL && size >= 2) {
        int flags = (smaller && both == -1) || both == 2 ? O_RDONLY : (O_WRONLY | O_CREAT | O_TRUNC);
        int fd = open(no_space[size-1], flags, 0644);
        int fd2 = -1;
        if (both != -1) {
            int flags2 = both == 2 ? (O_WRONLY | O_CREAT | O_TRUNC) : O_RDONLY;
            fd2 = open(no_space[size-2], flags2, 0644);
        }
        
        if (fd < 0) {
            perror("open");
        } else {
            char** final = new_commands(no_space[0], no_space, size - 1 - (both != -1 ? 1 : 0));
            if (final != NULL) {
                if (both != -1) {
                    pid = call_fork_exec_redirect_both(final, fd, fd2, smaller, both);
                    if (fd2 >= 0) close(fd2);
                } else if (pipes != NULL) {
                    pid = call_fork_exec_pipe_redirect(final, pipes, isfirst, fd, smaller);
                } else {
                    pid = call_fork_exec_redirect(final, fd, smaller);
                }
                if (final != no_space) free(final);
            }
            close(fd);
        }
    }  
    else {
        char** final = new_commands(no_space[0], no_space, size);
        if (final != NULL) {
            if (pipes != NULL) {
                pid = call_fork_exec_pipe(final, pipes, isfirst);
            } else {
                pid = call_fork_exec(final);
            }
            if (final != no_space) {
                for (int i = 0; final[i] != NULL; i++) {
                    free(final[i]);
                }
                free(final);
            }
        }
    }

    for(int k=0; k<size; k++) free(no_space[k]);
    free(no_space);
    
    if (found_redirect) {
        for (int i = 0; found_redirect[i] != NULL; i++) free(found_redirect[i]);
        free(found_redirect);
    }
    return pid;
}

int main() {
    struct sigaction nvt;
    memset(&nvt, 0, sizeof(nvt));
    nvt.sa_handler = handler;
    nvt.sa_flags = SA_RESTART; // pour ne pas faire bugger readline
    sigaction(SIGINT, &nvt, NULL);

    char *input;

    while (true) {
        input = readline("$> ");

        // gestion du Ctrl+D
        if (input == NULL) {
            printf("exit\n");
            break;
        }

        // ignore les entrées vides
        if (strlen(input) == 0) {
            free(input);
            continue;
        }

        // ajout à l'historique (flèche haut)
        add_history(input);

        int n = strlen(input);
        char** found_pipes = find_pipes(input, n);
        
        if (found_pipes == NULL) {
             free(input);
             continue;
        }

        if (found_pipes[1] != NULL) {
            int fd[2];
            if (pipe(fd) == -1) {
                perror("pipe");
            } else {
                pid_t p1 = launch_command_part(found_pipes[0], n, fd, true);
                pid_t p2 = launch_command_part(found_pipes[1], n, fd, false);
                
                close(fd[0]);
                close(fd[1]);
                
                if (p1 > 0) waitpid(p1, NULL, 0);
                if (p2 > 0) waitpid(p2, NULL, 0);
            }
        } else {
            pid_t p = launch_command_part(found_pipes[0], n, NULL, true);
            if (p > 0) {
                pid_comm_actuelle = p;
                waitpid(p, NULL, 0);
                pid_comm_actuelle = -1;
            }
        }

        // Nettoyage
        if (found_pipes != NULL) {
            if (found_pipes[0] != NULL) {
                free(found_pipes[0]); // Libère le strdup fait dans find_pipes
            }
            free(found_pipes); // Libère le tableau
        }
        free(input);
    }
    return 0;
}