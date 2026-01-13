#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mymaps(char* pid) {
    char path[256];
    char line[1024];
    
    // On construit le chemin vers le fichier du processus
    snprintf(path, sizeof(path), "/proc/%s/maps", pid);
    
    FILE* f = fopen(path, "r");
    if (f == NULL) {
        perror("mymaps (check if PID exists and permissions)");
        return;
    }

    printf("Memory regions for PID %s:\n", pid);
    printf("START-END           PERM OFFSET   DEVICE INODE    PATH/ANON\n");
    printf("-----------------------------------------------------------\n");

    while (fgets(line, sizeof(line), f)) {
        // Analyse simple : on peut ajouter un marquage [*] si on voit 'rwx' (suspicious)
        if (strstr(line, "rwx")) {
            printf("[*] %s", line); // Marquage pour les zones éditables ET exécutables
        } else {
            printf("    %s", line);
        }
    }

    fclose(f);
}