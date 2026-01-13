#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/utsname.h>

#include "myinfo.h"

void myinfo(void) {
    char hostname[256] = {0};
    char kernel_version[256] = {0};
    char processor_arch[256] = {0};

    // récupérer hostname
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        perror("gethostname");
        strcpy(hostname, "unknown");
    }

    // récupérer version kernel
    FILE *f = fopen("/proc/version", "r");
    if (f) {
        char line[256];
        if (fgets(line, sizeof(line), f)) {
            char *p = strstr(line, "version ");
            if (p) {
                p += strlen("version ");
                // Copier jusqu’au premier espace ou tiret
                size_t i = 0;
                while (p[i] != ' ' && p[i] != '-' && p[i] != '\0' && i < sizeof(kernel_version)-1) {
                    kernel_version[i] = p[i];
                    i++;
                }
                kernel_version[i] = '\0';
            } else {
                strcpy(kernel_version, "unknown");
            }
        } else {
            strcpy(kernel_version, "unknown");
        }
        fclose(f);
    } else {
        strcpy(kernel_version, "unknown");
    }

    // récupérer architecture processeur
    struct utsname uts;
    if (uname(&uts) == 0) {
        strncpy(processor_arch, uts.machine, sizeof(processor_arch)-1);
        processor_arch[sizeof(processor_arch)-1] = '\0';
    } else {
        strcpy(processor_arch, "unknown");
    }

    printf("%s %s %s\n", hostname, kernel_version, processor_arch);

    // affichage uptime
    FILE *uptime_file = fopen("/proc/uptime", "r");
    double uptime_seconds = 0;
    if (uptime_file) {
        if (fscanf(uptime_file, "%lf", &uptime_seconds) != 1) {
            uptime_seconds = 0;
        }
        fclose(uptime_file);
    }

    int days = (int)(uptime_seconds / 86400);
    int hours = ((int)uptime_seconds % 86400) / 3600;
    int minutes = ((int)uptime_seconds % 3600) / 60;

    // afficher heure actuelle locale
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    printf("%02d:%02d:%02d up %d days, %02d:%02d\n",
        tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec,
        days, hours, minutes);

    // afficher la charge système moyenne
    FILE *loadavg_file = fopen("/proc/loadavg", "r");
    double load1, load5, load15;
    if (loadavg_file) {
        if (fscanf(loadavg_file, "%lf %lf %lf", &load1, &load5, &load15) != 3) {
            load1 = load5 = load15 = 0.0;
        }
        fclose(loadavg_file);
    }

    printf("Load : %.2f - %.2f - %.2f\n", load1, load5, load15);
}
