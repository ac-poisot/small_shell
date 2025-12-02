#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <assert.h>

# include "../commands/g_command.h"

void test_new_commands() {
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

    char** new1 = new_commands(word1,s1,1);
    char** new2 = new_commands(word1,s1,2);
    char** new3 = new_commands(word2,s2,1);
    char** new4 = new_commands(word2,s2,3);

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

void test_count() {
    char* s = "ps bele bele patate";
    assert(count(s,'e') == 5);
    assert(count(s,'s') == 1);
    assert(count(s,'k') == 0);
}

void test_find_pipes() {
    char* s1 = "grep 'patate' | wc -l";
    char* s2 = "clear";
    char* s3 = "cd Documents/TN | ls -al | grep 'systeme'";

    char** r1 = find_pipes(s1, strlen(s1));
    assert(strcmp(r1[0], "grep 'patate' ") == 0);
    assert(strcmp(r1[1], " wc -l") == 0);
    
    char** r2 = find_pipes(s2, strlen(s2));
    assert(strcmp(r2[0], "clear") == 0);
    assert(r2[1] == NULL);

    char** r3 = find_pipes(s3, strlen(s3));
    assert(r3 == NULL);

    free(r1);
    free(r2);
    free(r3);
}

void test_find_redirect() {
    char** r1 = (char**)malloc(sizeof(char*)*2);
    r1[0] = "grep 'patate' "; r1[1] = " wc -l > bele.txt";
    char** r2 = (char**)malloc(sizeof(char*)*2);
    r2[0] = "clear"; r2[1] = NULL;
    char** r3 = (char**)malloc(sizeof(char*)*2);
    r3[0] = "Documents/TN/reponses.txt < grep"; r3[1] = NULL;

    char** r11 = find_redirect(r1);
    assert(strcmp(r11[0], "grep 'patate' ") == 0);
    assert(strcmp(r11[1], " wc -l ") == 0);
    assert(strcmp(r11[2], " bele.txt") == 0);

    char** r22 = find_redirect(r2);
    assert(strcmp(r22[0], "clear") == 0);
    assert(r2[1] == NULL);

    char** r33 = find_redirect(r3);
    assert(strcmp(r33[0], "Documents/TN/reponses.txt ") == 0);
    assert(strcmp(r33[1], " grep") == 0);

    free(r1);
    free(r2);
    free(r3);
    free(r11);
    free(r22);
    free(r33);
}

void test_remove_space() {
    char** r1 = (char**)malloc(sizeof(char*)*6);
    r1[0] = "grep 'patate' ";
    r1[1] = " wc -l ";
    r1[2] = " bele.txt";
    r1[3] = NULL; r1[4] = NULL; r1[5] = NULL;

    char** r2 = (char**)malloc(sizeof(char*)*6);
    r2[0] = "clear";
    r2[1] = NULL; r2[2] = NULL; r2[3] = NULL; r2[4] = NULL; r2[5] = NULL;

    char** r3 = (char**)malloc(sizeof(char*)*6);
    r3[0] = "Documents/TN/reponses.txt ";
    r3[1] = " grep";
    r3[2] = NULL; r3[3] = NULL; r3[4] = NULL; r3[5] = NULL;

    char** r11 = find_redirect(r1);
    assert(strcmp(r11[0],"grep") == 0);
    assert(strcmp(r11[1], "'patate'") == 0);
    assert(strcmp(r11[2], "wc") == 0);
    assert(strcmp(r11[3], "-l") == 0);
    assert(strcmp(r11[4], "bele.txt"));
    char** r22 = find_redirect(r2);
    assert(strcmp(r22[0], "clear") == 0);
    char** r33 = find_redirect(r3);
    assert(strcmp(r33[0], "Documents/TN/reponses.txt") == 0);
    assert(strcmp(r33[1], "grep") == 0);


    free(r1);
    free(r2);
    free(r3);
    free(r11);
    free(r22);
    free(r33);
}

int main() {
    test_new_commands();
    test_call_fork_exec();
    test_count();
    test_find_pipes();
    test_find_redirect();
    test_find_redirect();
    printf("all tests executed with succes\n");
    return 0;
}