#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <assert.h>

# include "../commands/g_command.h"

void test_parse() {
    char** s1 = (char**)malloc(sizeof(char*)*10);
    char* word1 = "myps";
    s1[0] = "myps";
    s1[1] = "-a";
    s1[2] = NULL;

    char** s2 = (char**)malloc(sizeof(char*)*10);
    char* word2 = "mypstree";
    s2[0] = "mypstree";
    s2[1] = "-c";
    s2[2] = "-h";
    s2[3] = NULL;

    char** new1 = parse(word1,s1,1);
    char** new2 = parse(word1,s1,2);
    char** new3 = parse(word2,s2,1);
    char** new4 = parse(word2,s2,3);

    assert(strcmp(new1[0],"ps")==0);
    assert(strcmp(new2[0],"ps")==0);
    assert(new1[1]==NULL);
    assert(strcmp(new2[1],"-a")==0);
    assert(new2[2]==NULL);
    assert(strcmp(new3[0], "pstree")==0);
    assert(strcmp(new3[1], "-p")==0);
    assert(new3[2]==NULL);
    assert(strcmp(new4[0], "pstree")==0);
    assert(strcmp(new4[1], "-p")==0);
    assert(strcmp(new4[2], "-c")==0);
    assert(strcmp(new4[3], "-h")==0);
    assert(new4[4]==NULL);

    free(s1);
    free(s2);
    free(new1);
    free(new2);
    free(new3);
    free(new4);
}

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
    test_parse();
    //test_call_fork_exec();
    return 0;
}