#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "myenv.h"

void myenv(const char *pid) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%s/environ", pid);

    FILE *f = fopen(path, "r");
    if (!f) {
        perror("myenv");
        return;
    }

    char buffer[4096];
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), f)) > 0) {
        for (size_t i = 0; i < n; i++) {
            if (buffer[i] == '\0')
                putchar('\n');
            else
                putchar(buffer[i]);
        }
    }

    fclose(f);
}
