#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdbool.h>

#include "g_command.h"

// une fonction qui creer un buffer pour identifier les parties (entre |, < et >)
// une fonction qui reconnait les tokens et creer une phrase 
// une fonction qui appelle fork-exec

// fonction count
int count(char* s, char c) {
    // count the occurences of c in s
    int k = 0;
    for(int i=0; s[i]!='\0'; i=i+1){
        if (s[i]==c) {
            k = k + 1;
        }
    }
    return k;
}

char** find_pipes(char* input, int n) {
    char** res_pipe = (char**)malloc(sizeof(char*)*2); // at more one |
    // ALWAYS init anything allocated with malloc
    res_pipe[0] = NULL;
    res_pipe[1] = NULL;
    // assert max one |
    int nb_pipes = count(input, '|');
    if (nb_pipes>1) {
        printf("error : to much pipes\n");
        return NULL;
    } else if (nb_pipes==1) {
        char* copy = (char*)malloc(sizeof(char)*n+1);
        //char* sauv_copy = copy; // avoid losing pointer
        strcpy(copy,input); //strtok modifies entry
        res_pipe[0] = strtok(copy,"|");
        res_pipe[1] = strtok(NULL,"|");
        //TODO fix le memory leak
        //free(sauv_copy);
    } else {
        res_pipe[0] = input;
    }
    return res_pipe;
}

bool findIfSmaller(char* string) {
    for (int i=0; string[i] != '\000'; i++) {
        if (string[i] == '<') return true;
    }
    return false;
}

char** find_redirect(char* found_pipes, bool* smaller) {
    char** res_redirect = (char**)malloc(sizeof(char*)*2*3); // one < and > per cut of |
    for (int j=0; j<6; j=j+1) {
        res_redirect[j] = NULL;
    }

    (*smaller) = findIfSmaller(found_pipes);

    // for each part of res_pipe, assert max one < and >
    int i=0; // global counter for res_redirect
        int nb_l = count(found_pipes, '<');
        int nb_r = count(found_pipes, '>');
        if (nb_l>1 || nb_r>1) {
            printf("error : to much redirections\n");
            return NULL;
        } else {
            char* copy2 = (char*)malloc(sizeof(char*)*strlen(found_pipes)+1);
            //char* sauv_copy2 = copy2; // avoid losing pointer
            strcpy(copy2,found_pipes); //strtok modifies entry
            char* sauv = strtok(copy2, "<>");
            res_redirect[i] = sauv;
            while(sauv != NULL) {
                res_redirect[i] = sauv;
                sauv = strtok(NULL, "<>");
                i = i + 1;
            }
            //free(sauv_copy2);
        }    
    return res_redirect;
}

char** remove_space(char** found_redirect, int n, int* size) {
    // n = length of original input
    char** res = (char**)malloc(sizeof(char*)*n+1);
    for (int j=0; j<n+1; j=j+1) {
        res[j] = NULL;
    }
    int j = 0;
    for (int k=0; found_redirect[k] != NULL && k<6; k=k+1){
        char* copy3 = (char*)malloc(sizeof(char*)*n+1);
        char* sauv_copy3 = copy3;
        strcpy(copy3, found_redirect[k]);
        char* sauv = strtok(copy3, " ");
            res[j] = sauv;
            j = j + 1;
            while(sauv != NULL) {
                sauv = strtok(NULL, " ");
                res[j] = sauv;
                j = j + 1;
            }
            //free(sauv_copy3);
    }
    // TODO: More accurate size 
    *size = j;
    return res;
}


// fonction de parse
char** new_commands(char* word, char** sentence, int n) {
    // word is the thing read, sentence is the command made to be push to execvp, n is the length of sentence
    // pas de switch car char*
    // revpir l'interet de word -> sentence[0]
    char** new = (char**)malloc(sizeof(char*)*n+2);
    int i = 0;
    if (strcmp(word, "myps")==0) {
        new[i] = "ps"; //ps -e -o pid,ppid,uid,vsz,rss,comm
        i = 0;
    } else if (strcmp(word, "mypstree")==0) {
        new[i] = "pstree";
        new[i+1] = "-p";
        i = 1;
    } else if (strcmp(word, "mynetstat")==0) {
        new[i] = "netstat";
        new[i+1] = "-tunap";
        i = 1;
    } else if (strcmp(word, "myarp")==0) {
        new[i] = "arp";
        new[i+1] = "-n";
        i = 1;
    } else if (strcmp(word, "myexe")==0) {
        new[i] = "grep";
        new[i+1] = ".elf"; // aucune idee
        i = 1;
    } else {
        new[i] = sentence[i];
    }
    for (int k=1;k<n; k=k+1) { // mettre un flag si "nos" commandes (pas poss fork-exec) (en new[n+i+1])
        new[k+i] = sentence[k];
    }
    new[n+i] = NULL;
    return new;
}

// fonction appel fork exec
pid_t call_fork_exec(char** command) {
    // assume commande contains no |, < or >, and in the form commande[0] = command name, command[n] is n-ieme parameter
    pid_t pid = fork();
    if (pid == 0) {
        int code = execvp(command[0], command); //commande[0] debut commande qui se fait recup (pour aller recup chemin) puis commande avec arg
        if (code != 0) {
            perror("execvp");
        }
    } else {
        return pid;
    }
}

/* Surcharge du call_fork_exec initial prenant comme argument le pipe sur lequel print
 input = true si le but est de récupérer le contenu de la commande ie si la commande est à gauche du pipe
*/ 
pid_t call_fork_exec_pipe(char** command, int fd[2], bool input) {
    pid_t pid = fork();
    if (pid == 0) {
        if (input) {
            close(fd[0]);
            dup2(fd[1], 1);
            close(fd[1]);
        } else {
            close(fd[1]);
            dup2(fd[0], 0);
            close(fd[0]);
        }
        int code = execvp(command[0], command); 
        if (code != 0) {
            perror("execvp");
        }
        exit(0);
    } else {
        return pid;
    }
}

// Surcharge du call_fork_exec initial pour les redirections
// smaller = true si la redirection traitée est <
pid_t call_fork_exec_redirect(char** command, int fd, bool smaller){
    pid_t pid = fork();
    if (pid == 0) {
        int i = smaller ? 0 : 1;
        if (dup2(fd, i)<0){
            perror("dup2");
            close(fd);
            exit(2);
            }
        close(fd);
        int code = execvp(command[0], command);
        if (code != 0){
            perror("execvp");
        }
        
        exit(0);
    } else {
        return pid;
    }
    
}

pid_t call_fork_exec_pipe_redirect(char** command, int pipe_fd[2], bool input, int redirect_fd, bool smaller) {
    pid_t pid = fork();
    if (pid == 0) {
        // Setup pipe
        if (input) {
            close(pipe_fd[0]);
            dup2(pipe_fd[1], 1);
            close(pipe_fd[1]);
        } else {
            close(pipe_fd[1]);
            dup2(pipe_fd[0], 0);
            close(pipe_fd[0]);
        }
        // Setup redirection
        int i = smaller ? 0 : 1;
        if (dup2(redirect_fd, i) < 0) {
            perror("dup2");
            close(redirect_fd);
            exit(2);
        }
        close(redirect_fd);
        
        int code = execvp(command[0], command);
        if (code != 0) {
            perror("execvp");
        }
        
        exit(0);
    } else {
        return pid;
    }
}