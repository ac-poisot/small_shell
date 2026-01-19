#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>

#include "mylof.h"

void mylof(const char *pid){
    char path[256];
    snprintf(path, sizeof(path), "/proc/%s/fd", pid);

    struct dirent *de;
    DIR *dr = opendir(path);

    if (dr == NULL){
        perror("mylof");
        return;
    }

    char temp_path[256];
    char buf[100];

    while ((de = readdir(dr)) != NULL){
        snprintf(temp_path, sizeof(temp_path), "/proc/self/fd/%s", de->d_name);
        int r = readlink(temp_path, buf, 100);
        if (de->d_type == DT_LNK) {
            int r = readlink(temp_path, buf, 100);
            if (r == -1){
                perror("readlink during mylof");
                return;
            }
            buf[r] = '\0';
            printf("%s\n", buf);
        }
    }

    closedir(dr);
    return;

}
