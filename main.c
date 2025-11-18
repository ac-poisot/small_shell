#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <signal.h>

bool stop_cmd = true;
struct sigaction {
    void (*sa_handler)(int); /* gestionnaire, interface simple */
    void (* sa_sigaction) (int, siginfo_t *, void *); /* gestionnaire, interface compl`ete */
    sigset_t sa_mask; /* signaux `a bloquer pendant le traitement */
    int sa_flags; /* options */
};

// Handler pour avoir l'arrêt de commande
void handler(int sig) {
    printf("Arrêt de la commande");
    stop_cmd = false;
}


int main() {
    // TODO: Ici on remplacera normalement par le fait qu'on est censé attraper l'interruption (Ctrl-D/Ctrl-C)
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
        
        // Fin
        free(input); // libérer la mémoire
    }
}