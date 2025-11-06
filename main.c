#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main() {
    // TODO: Ici on remplacera normalement par le fait qu'on est censé attraper l'interruption (Ctrl-D/Ctrl-C)
    // (Sauf que personne ne se souvient du TP donc on laissera true)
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