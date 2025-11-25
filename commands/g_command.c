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
//int parse(char* word, char** sentence, int i) {
//    // word is the thing read, sentence is the command made to be push to execvp, i is the first free index in sentence
//    // pas de switch car char*
//    if (strcmp(word, "myps")==0) {
//        sentence[i][0] = 'p';
//        sentence[i][1] = 's';
//        i = i + 1;
//    }
//    return i;
//}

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
