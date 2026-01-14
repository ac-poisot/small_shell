#pragma once

#include <stdbool.h>
#include <sys/types.h>

#include "myinfo.h"
#include "myenv.h"
#include "mymaps.h"
#include "mydump.h"

// --- Fonctions de parsing ---
int count(char* s, char c);
char** find_pipes(char* input, int n);
char** find_redirect(char* found_pipes, bool* smaller, int* both);
char** remove_space(char** found_redirect, int n, int* size);
char** new_commands(char* word, char** sentence, int i);

// --- Fonctions d'exécution ---
pid_t call_fork_exec(char** command);
pid_t call_fork_exec_pipe(char** command, int fd[2], bool input);
pid_t call_fork_exec_redirect(char** command, int fd, bool smaller);
pid_t call_fork_exec_redirect_both(char** command, int fd1, int fd2, bool smaller, int both);

// gérer Pipe + Redirection simultanés
pid_t call_fork_exec_pipe_redirect(char** command, int pipe_fd[2], bool input, int redirect_fd, bool smaller);

// fonction d'organisation de l'exécution
void exec_com(char** found_pipes, int n, int pipes[2], bool isfirst);

#include "g_command.c"