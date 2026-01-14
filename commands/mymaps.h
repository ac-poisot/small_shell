#ifndef MYMAPS_H
#define MYMAPS_H

/**
 * Affiche les régions mémoire d'un processus à partir de /proc/<PID>/maps
 * @param pid Le PID du processus sous forme de chaîne de caractères
 */
void mymaps(char* pid);

#include "mymaps.c"
#endif