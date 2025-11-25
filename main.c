#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

bool stop_cmd = true;
pid_t pid_comm_actuelle;


void handler(int sig) {
    stop_cmd = false;
    kill(pid_comm_actuelle, sig);
    
}


int main() {
    // (Sauf que personne ne se souvient du TP donc on laissera true)
    struct sigaction nvt,old;
    memset(&nvt, 0, sizeof(nvt));
    nvt.sa_handler = handler;
    sigaction(SIGINT, &nvt, &old);

    char* input;
    while (true) {
        input = malloc(1000 * sizeof(char)); // on alloue de la mémoire --> tas

        printf( "$>" );
        fflush( stdout );
        scanf( "%[^\n]", input );
        fgetc( stdin ); 

        // Traitement de la commande en question, stockée dans input
        // TODO : Retirer ça pck c'est n'imp'
        if (strcmp(input, "exit")==0) {exit(0);}
        else if (strcmp(input,"myps")==0) {
            pid_comm_actuelle = fork();
            if (pid_comm_actuelle == 0) {
                int code = execlp("dc", "dc", NULL);
                exit(code);
            }
            else{
                wait(NULL);
            }
        } 

        
        // Fin
        free(input); // libérer la mémoire
    }
}