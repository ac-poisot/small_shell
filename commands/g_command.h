#pragma once

int count(char* s, char c);
char** find_pipes(char* input, int n);
char** find_redirect(char** found_pipes);
char** remove_space(char** found_redirect, int n);
char** buffering(char* input, int n);
char** parse(char* word, char** sentence, int i);
void call_fork_exec(char** command);