#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void test_call_fork_exec() {
    //yes, it is a "see terminal" test
    char** ls = (char**)malloc(sizeof(char*)*3);
    ls[0] = "ls";
    ls[1] = "-a";
    ls[2] = NULL;
    call_fork_exec(ls);
    free(ls);
}

int main() {
    test_call_fork_exec();
    return 0;
}