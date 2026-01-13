#pragma once

#include <stdbool.h>
#include <sys/types.h>

int count(char* s, char c);
char** find_pipes(char* input, int n);
char** find_redirect(char* found_pipes, bool* smaller);
char** remove_space(char** found_redirect, int n, int* size);
char** new_commands(char* word, char** sentence, int i);
pid_t call_fork_exec(char** command);
pid_t call_fork_exec_pipe(char** command, int fd[2], bool input);
pid_t call_fork_exec_redirect(char** command, int fd, bool smaller);
pid_t call_fork_exec_pipe_redirect(char** command, int pipe_fd[2], bool input, int redirect_fd, bool smaller);