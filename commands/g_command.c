#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#include "g_command.h"

// une fonction qui creer un buffer pour identifier les parties (entre |, < et >)
// une fonction qui reconnait les tokens et creer une phrase 
// une fonction qui appelle fork-exec

// fonction buffer


// fonction de parse
char** parse(char* word, char** sentence, int n) {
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
void call_fork_exec(char** command) {
    // assume commande contains no |, < or >, and in the form commande[0] = command name, command[n] is n-ieme parameter
    if (fork() == 0) {
        int code = execvp(command[0], command); //commande[0] debut commande qui se fait recup (pour aller recup chemin) puis commande avec arg
        if (code != 0) {
            perror("execvp");
        }
    } else {
        wait(NULL);
    }
}
