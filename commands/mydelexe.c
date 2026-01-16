#define _DEFAULT_SOURCE
#include "mydelexe.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>

void mydelexe() {

    DIR *proc_dir = opendir("/proc");
    if (proc_dir == NULL) {
        printf("Failed to open /proc\n");
        exit(1);
    }

    struct dirent *entry;
    int suspect_pid[1024];
    int suspect_count = 0;

    while ((entry = readdir(proc_dir)) != NULL) {
        if (entry->d_type != NULL) continue; // TODO: vérifier si d_type est supporté
        
        int pid = atoi(entry->d_name);
        if (pid == 0) continue;

        char exe_path[256];
        snprintf(exe_path, sizeof(exe_path), "/proc/%d/exe", pid);

        char link_target[256];
        ssize_t len = readlink(exe_path, link_target, sizeof(link_target) - 1);
        
        if (len != -1) {
            link_target[len] = '\0';
            if (strstr(link_target, "deleted") != NULL) {
                suspect_pid[suspect_count++] = pid;
            }
        }
    }

    closedir(proc_dir);

    if (suspect_count == 0) {
        printf("No deleted executable processes found.\n");
        return;
    }
    printf("Deleted executable processes found (PIDs):\n");
    for (int i = 0; i < suspect_count; i++) {
        printf("%d\n", suspect_pid[i]);
    }
}
