#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "myenv.h"

void mylof(const char *pid){
    char path[256];
    snprintf(path, sizeof(path), "/proc/%s/fd", pid);

    struct dirent *de;
    DIR *dr = opendir(path);

    if (dr == NULL){
        perror("mylof");
        return;
    }

    while ((de = readdir(dr)) != NULL){
        printf("%s\n", de->d_name);
    }

    closedir(dr);
    return;

}
