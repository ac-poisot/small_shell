#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

# include "commands/g_command.h"

pid_t pid_comm_actuelle = -1;

void handler(int sig) {
    if (pid_comm_actuelle > 0) {
        kill(pid_comm_actuelle, SIGINT);

        waitpid(pid_comm_actuelle, NULL, WNOHANG);

        pid_comm_actuelle = -1;
        write(1, "\n", 1);
    }
    else {
        exit(0);
    }
}

// Fonction qui recevra une liste "mot", "autre", 0x0, "encore", ... et qui renverra une liste de listes [["mot", "autre"], ["encore", ...]]
char*** split_words(char** words, int n) {
    char*** res = (char***)malloc(sizeof(char**)*n+1);
    // Tant que words[i] != NULL on reste sur la même liste sinon on append la liste et on en crée une nouvelle
    int j = 0;
    int k = 0;
    char** current_list = (char**)malloc(sizeof(char*)*n+1);
    for (int i = 0; i < n+1; i++) {
        if (words[i] != NULL) {
            current_list[j] = words[i];
            j++;
        } else {
            current_list[j] = NULL;
            res[k] = current_list;
            k++;
            j = 0;
            current_list = (char**)malloc(sizeof(char*)*n+1);
        }
    }
    return res;
}

void exec_com(char** found_pipes, int n, int pipes[2], bool isfirst) {
    // pas de pipe -> recherche de < ou >
    /*char** found_redirect = find_redirect(found_pipes);
    if (found_redirect == NULL) {
    printf("This command is not valide\n");
    //} else if (found_redirect[1] != NULL) {
        // TODO : faire la redirection puis continuer avec find_redirect et remove_space avant d'appeler new_commands puis call_fork_exec
    } else {*/
        // pas de redirect -> retirer les espaces
        int size=0;
        int i = isfirst ? 0 : 1;
        bool smaller = false;
        char** found_redirect = find_redirect(found_pipes[i], &smaller);

        // Recherche des < >  
        if (found_redirect == NULL) {
        printf("This command is not valide\n");
        } else if (found_redirect[1] != NULL) {
            char** no_space = remove_space(found_redirect, n, &size);
            char*** separated = split_words(no_space, size);
            // TODO: Revérifier les flags en fonction de la direction 
            int fd = open(separated[1], O_RDWR);
            char** final = new_commands(separated[1][0], separated[1], n);
            
        } 
        char** no_space = remove_space(found_pipes, n, &size);
        char*** separated = split_words(no_space, size);
        
        if (strcmp(separated[i][0], "myinfo") == 0) {
            myinfo();   // Appel direct de la fonction myinfo
            return;     // on ne fait pas fork/exec ici
        }

        char** final = new_commands(separated[i][0], separated[i], n);

        if (pipes != NULL)
            pid_comm_actuelle = call_fork_exec_pipe(final, pipes, isfirst);
        else
            pid_comm_actuelle = call_fork_exec(final);

        waitpid(pid_comm_actuelle, NULL, 0);
        pid_comm_actuelle = -1;

        free(final);
        free(separated);
        

    /*}*/
    free(found_redirect);
}


int main() {
    struct sigaction nvt;
    memset(&nvt, 0, sizeof(nvt));
    nvt.sa_handler = handler;
    sigaction(SIGINT, &nvt, NULL);

    char* input;
    while (true) {
        input = malloc(1000 * sizeof(char)); // on alloue de la mémoire --> tas
        printf("$> ");
        fflush(stdout);

        if (!fgets(input, 1000, stdin)) continue;

        input[strcspn(input, "\n")] = 0;
        int n = strlen(input);

        
        // Traitement de la commande en question, stockée dans input
        char** found_pipes = find_pipes(input, n);
        if (found_pipes == NULL) {
            printf("This command is not valide\n");
        } else if (found_pipes[1] != NULL) {
            int pipes[2];
            if (pipe(pipes) == -1) {
                perror("Pipe error !");
                exit(1);
            }
            exec_com(found_pipes, n, pipes, true);
            exec_com(found_pipes, n, pipes, false);

        } else {
            exec_com(found_pipes, n, NULL, true);
        }
        free(found_pipes);
        

        // Fin
        free(input); // libérer la mémoire
    }
}