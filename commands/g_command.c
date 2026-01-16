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
#include "mymaps.h"
#include "mylof.h"
#include "mydelexe.h"

// fonction count
int count(char* s, char c) {
    int k = 0;
    for(int i=0; s[i]!='\0'; i++){
        if (s[i]==c) k++;
    }
    return k;
}

char** find_pipes(char* input, int n) {
    (void)n;
    char** res_pipe = (char**)malloc(sizeof(char*)*2);
    res_pipe[0] = NULL;
    res_pipe[1] = NULL;
    
    int nb_pipes = count(input, '|');
    if (nb_pipes > 1) {
        printf("error : to much pipes\n");
        free(res_pipe); // Toujours libérer le contenant
        return NULL;
    } else if (nb_pipes == 1) {
        char* copy = strdup(input);
        res_pipe[0] = strtok(copy, "|");
        res_pipe[1] = strtok(NULL, "|");
        // res_pipe[0] pointe au début de 'copy', donc free(res_pipe[0]) libérera bien 'copy'.
    } else {
        // MODIF : Même s'il n'y a pas de pipe, on strdup pour que le free() du main ne crash pas sur une string statique
        res_pipe[0] = strdup(input);
    }
    return res_pipe;
}

bool findIfSmaller(char* string) {
    if (string == NULL) return false; // SÉCURITÉ CRASH ASAN
    for (int i=0; string[i] != '\0'; i++) {
        if (string[i] == '<') return true;
    }
    return false;
}

char** find_redirect(char* found_pipes, bool* smaller, int* both) {
    if (found_pipes == NULL) return NULL;

    char** res_redirect = (char**)malloc(sizeof(char*)*6);
    for (int j=0; j<6; j++) res_redirect[j] = NULL;

    (*smaller) = findIfSmaller(found_pipes);

    int i=0;
    int nb_l = count(found_pipes, '<');
    int nb_r = count(found_pipes, '>');
    if (nb_l > 1 || nb_r > 1) {
        printf("error : to much redirections\n");
        free(res_redirect); // Ne pas oublier de libérer le tableau si on sort en erreur
        return NULL;
    } else  {
        if (nb_l == 1 && nb_r == 1) {
            // boucler sur la chaîne
            for (int k=0; found_pipes[k] != '\0'; k++) {
                if (found_pipes[k] == '<') {
                    (*both) = 1;
                    break;
                } else if (found_pipes[k] == '>'){
                    (*both) = 2;
                    break;
                }
            }   
        }
        char* copy2 = strdup(found_pipes);
        char* sauv = strtok(copy2, "<>");
        while(sauv != NULL && i < 5) {
            // MODIF : On duplique le fragment pour qu'il soit libérable individuellement
            res_redirect[i] = strdup(sauv); 
            sauv = strtok(NULL, "<>");
            i++;
        }
        free(copy2); // Maintenant qu'on a strdup les morceaux, on peut libérer la copie de travail
    }    
    return res_redirect;
}

char** remove_space(char** found_redirect, int n, int* size) {
    // Allocation large pour le tableau de pointeurs
    char** res = (char**)malloc(sizeof(char*) * (n + 2));
    int j = 0;

    for (int k = 0; found_redirect[k] != NULL; k++) {
        char* work_copy = strdup(found_redirect[k]); 
        char* token = strtok(work_copy, " \t\n\r\xC2\xA0"); 
        
        while (token != NULL) {
            if (strlen(token) > 0) {
                res[j] = strdup(token); // CHAQUE mot est alloué individuellement
                j++;
            }
            token = strtok(NULL, " \t\n\r\xC2\xA0");
        }
        free(work_copy); 
    }
    
    res[j] = NULL;
    *size = j;
    return res;
}

// fonction de parse
char** new_commands(char* word, char** sentence, int n) {
    if (word == NULL || strlen(word) == 0) return NULL;

    // Commandes internes    
    if (strcmp(word, "exit") == 0) {
        exit(0);
    }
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
    } else if (strcmp(word, "mydelexe") == 0) {
        mydelexe();
        return NULL; 
    } else if (strcmp(word, "mymaps") == 0) {
        if (sentence[1] && strcmp(sentence[1], "-p") == 0 && sentence[2]) {
            // On appelle une fonction mymaps que l'on va créer
            mymaps(sentence[2]); 
            return NULL; // C'est une commande interne
        } else {
            printf("Usage: mymaps -p <PID>\n");
            return NULL;
        }
    } else if (strcmp(word, "mydump") == 0) {
        // mydump -p <PID> --start 0x... --end 0x... -o fichier
        const char *pid_arg = NULL;
        const char *start_arg = NULL;
        const char *end_arg = NULL;
        const char *output_arg = NULL;
        
        for (int k = 1; sentence[k] != NULL; k++) {
            if (strcmp(sentence[k], "-p") == 0 && sentence[k+1]) {
                pid_arg = sentence[++k];
            } else if (strcmp(sentence[k], "--start") == 0 && sentence[k+1]) {
                start_arg = sentence[++k];
            } else if (strcmp(sentence[k], "--end") == 0 && sentence[k+1]) {
                end_arg = sentence[++k];
            } else if (strcmp(sentence[k], "-o") == 0 && sentence[k+1]) {
                output_arg = sentence[++k];
            }
        }
        
        if (pid_arg && start_arg && end_arg && output_arg) {
            mydump(pid_arg, start_arg, end_arg, output_arg);
        } else {
            printf("Usage: mydump -p <PID> --start 0x... --end 0x... -o <fichier>\n");
        }
        return NULL;    
    } else if (strcmp(word, "mylof") == 0) {
        if (sentence[1] && strcmp(sentence[1], "-p") == 0 && sentence[2]) {
            mylof(sentence[2]);
        } else {
            printf("Usage: mylof -p <PID>\n");
        }
        return NULL;
    }

    char** new = (char**)malloc(sizeof(char*)*(n+23));
    int i = 0;

    if (strcmp(word, "myps")==0) {
        new[0] = "ps"; new[1] = "-e"; // strdup ici aussi !
        new[2] = "-o"; new[3] = "pid,ppid,uid,vsz,rss,comm";
        i = 4;
    } else if (strcmp(word, "mypstree")==0) {
        new[0] = "pstree"; new[1] = "-p";
        i = 2;
    } else if (strcmp(word, "mynetstat")==0) {
        new[0] = "netstat"; new[1] = "-tunap";
        i = 2;
    } else if (strcmp(word, "myarp")==0) {
        new[0] = "arp"; new[1] = "-n";
        i = 2;
    } else if (strcmp(word, "myexe")==0) {
        // find / -name "*.bin" -or -name "*.axf" -or -name "*.elf" -or -name "*.o" -or -name "*.prx" -or -name "*.so" -or -type f ! -name "*.*"
        printf("patate\n");
        new[0] = "find"; new[1] = "/";
        new[2] = "-name"; new[3] = "*.bin";
        new[4] = "-or"; new[5] = "-name"; new[6] = "*.o";
        new[7] = "-or"; new[8] = "-name"; new[9] = "*.elf";
        new[10] = "-or"; new[11] = "-name"; new[12] = "*.o";
        new[13] = "-or"; new[14] = "-name"; new[15] = "*.prx";
        new[16] = "-or"; new[17] = "-name"; new[18] = "*.so";
        new[19] = "-or"; new[20] = "-name"; new[21] = "*.sh";
        i = 22;
    } else {
        // Commande classique
        for(int k=0; k<n; k++) {
            new[k] = sentence[k];
        }
        new[n] = NULL;
        return new;
    }

    // Arguments originaux après alias
    for (int k = 1; k < n; k++) {
        new[i] = sentence[k];
        i++;
    }
    new[i] = NULL;
    return new;
}

// Fonctions d'exécution avec Fork/Exec

pid_t call_fork_exec(char** command) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    }
    if (pid == 0) {
        execvp(command[0], command);
        fprintf(stderr, "%s : commande introuvable\n", command[0]);
        exit(EXIT_FAILURE); 
    } 
    return pid;
}

pid_t call_fork_exec_pipe(char** command, int fd[2], bool input) {
    pid_t pid = fork();
    if (pid == 0) {
        if (input) {
            close(fd[0]);
            dup2(fd[1], STDOUT_FILENO);
            close(fd[1]);
        } else {
            close(fd[1]);
            dup2(fd[0], STDIN_FILENO);
            close(fd[0]);
        }
        execvp(command[0], command); 
        perror("execvp pipe");
        exit(1);
    } 
    return pid;
}

pid_t call_fork_exec_redirect(char** command, int fd, bool smaller){
    pid_t pid = fork();
    if (pid == 0) {
        int stream = smaller ? STDIN_FILENO : STDOUT_FILENO;
        if (dup2(fd, stream) < 0){
            perror("dup2");
            exit(2);
        }
        close(fd);
        execvp(command[0], command);
        perror("execvp redirect");
        exit(1);
    }
    return pid;
} 

pid_t call_fork_exec_pipe_redirect(char** command, int pipe_fd[2], bool input, int redirect_fd, bool smaller) {
    pid_t pid = fork();
    if (pid == 0) {
        // 1. Pipe
        if (input) {
            close(pipe_fd[0]);
            dup2(pipe_fd[1], STDOUT_FILENO);
            close(pipe_fd[1]);
        } else {
            close(pipe_fd[1]);
            dup2(pipe_fd[0], STDIN_FILENO);
            close(pipe_fd[0]);
        }
        // 2. Redirection (écrase le pipe sur le même flux si nécessaire)
        int stream = smaller ? STDIN_FILENO : STDOUT_FILENO;
        dup2(redirect_fd, stream);
        close(redirect_fd);
        
        execvp(command[0], command);
        perror("execvp pipe_redirect");
        exit(1);
    }
    return pid;
}

pid_t call_fork_exec_redirect_both(char** command, int fd1, int fd2, bool smaller, int both) {
    pid_t pid = fork();
    if (pid == 0){
        int stream1;
        int stream2;
        if (both == 1) {
            stream1 = STDOUT_FILENO;
            stream2 = STDIN_FILENO;
        }
        else if (both == 2){
            stream1 = STDIN_FILENO;
            stream2 = STDOUT_FILENO;
        }
        if (dup2(fd1, stream1) < 0){
            perror("dup2 stream1");
            exit(2);
        }
        if (dup2(fd2, stream2) < 0){
            perror("dup2 stream2");
            exit(3);
        }
        close(fd1);
        close(fd2);
        execvp(command[0], command);
        perror("execvp redirect");
        exit(1);
    }
    return pid;
}