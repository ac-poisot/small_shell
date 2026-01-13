#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdbool.h>

#include "g_command.h"
#include "myinfo.h"
#include "myenv.h"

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
        strcpy(copy,input); //strtok modifies entry
        res_pipe[0] = strtok(copy,"|");
        res_pipe[1] = strtok(NULL,"|");
    } else {
        res_pipe[0] = input;
    }
    return res_pipe;
}

bool findIfSmaller(char* string) {
    for (int i=0; string[i] != '\0'; i++) {
        if (string[i] == '<') return true;
    }
    return false;
}

char** find_redirect(char* found_pipes, bool* smaller) {
    char** res_redirect = (char**)malloc(sizeof(char*)*6); // one < and > per cut of |
    for (int j=0; j<6; j=j+1) {
        res_redirect[j] = NULL;
    }

    (*smaller) = findIfSmaller(found_pipes);

    int i=0; // global counter for res_redirect
    int nb_l = count(found_pipes, '<');
    int nb_r = count(found_pipes, '>');
    if (nb_l>1 || nb_r>1) {
        printf("error : to much redirections\n");
        return NULL;
    } else {
        char* copy2 = (char*)malloc(strlen(found_pipes)+1);
        strcpy(copy2,found_pipes); //strtok modifies entry
        char* sauv = strtok(copy2, "<>");
        while(sauv != NULL && i < 5) {
            res_redirect[i] = sauv;
            sauv = strtok(NULL, "<>");
            i = i + 1;
        }
    }    
    return res_redirect;
}

char** remove_space(char** found_redirect, int n, int* size) {
    // n = length of original input
    // MODIF : n + 2 pour éviter le heap-buffer-overflow détecté par ASAN
    char** res = (char**)malloc(sizeof(char*) * (n + 2));
    int j = 0;

    for (int k = 0; found_redirect[k] != NULL; k++) {
        // strdup est nécessaire pour que chaque mot ait sa propre mémoire
        char* work_copy = strdup(found_redirect[k]); 
        
        // MODIF : Utilisation de " \t\n\r" pour supprimer TOUS les types d'espaces
        // C'est ce qui règle le bug "execvp: No such file or directory"
        char* token = strtok(work_copy, " \t\n\r\xC2\xA0"); // supprime les espaces indésirables en plus
        
        while (token != NULL) {
            if (strlen(token) > 0) {
                res[j] = strdup(token); 
                j++;
            }
            token = strtok(NULL, " \t\n\r\xC2\xA0");;
        }
        free(work_copy); 
    }
    
    res[j] = NULL; // Un seul NULL à la toute fin
    *size = j;
    return res;
}

//fonction de parse
char** new_commands(char* word, char** sentence, int n) {
    // commandes internes
    if (strcmp(word, "myinfo") == 0) {
        myinfo();
        return NULL;
    } else if (strcmp(word, "myenv") == 0) {
        if (sentence[1] && strcmp(sentence[1], "-p") == 0 && sentence[2]) {
            myenv(sentence[2]);
        } else {
            printf("Usage: myenv -p <PID>\n");
        }
        return NULL; 
    }

    // On prend un peu plus large pour les alias)
    char** new = (char**)malloc(sizeof(char*)*(n+10));
    int i = 0;

    if (strcmp(word, "myps")==0) {
        new[0] = "ps";
        new[1] = "-e";
        new[2] = "-o";
        new[3] = "pid,ppid,uid,vsz,rss,comm";
        i = 4; // On a ajouté 4 arguments, le reste de sentence viendra après
    } else if (strcmp(word, "mypstree")==0) {
        new[0] = "pstree";
        new[1] = "-p";
        i = 2;
    } else if (strcmp(word, "mynetstat")==0) {
        new[0] = "netstat";
        new[1] = "-tunap";
        i = 2;
    } else if (strcmp(word, "myarp")==0) {
        new[0] = "arp";
        new[1] = "-n";
        i = 2;
    } else if (strcmp(word, "myexe")==0) {
        new[0] = "grep";
        new[1] = ".elf";
        i = 2;
    } else {
        // Commande classique
        for(int k=0; k<n; k++) {
            new[k] = sentence[k];
        }
        new[n] = NULL;
        return new;
    }

    // Ajout des arguments originaux après l'alias  
    for (int k = 1; k < n; k++) {
        new[i] = sentence[k];
        i++;
    }
    new[i] = NULL;
    return new;
}

// fonction appel fork exec
pid_t call_fork_exec(char** command) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    }
    if (pid == 0) {
        execvp(command[0], command);
        perror("execvp");
        exit(1); // Important pour ne pas dupliquer le shell en cas d'erreur
    } 
    return pid;
}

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
        execvp(command[0], command); 
        perror("execvp");
        exit(1);
    } 
    return pid;
}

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