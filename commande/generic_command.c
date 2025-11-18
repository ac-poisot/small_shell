#include <stdio.h>
#include <stdlib.h>

// define tokens for parsing
#define TOK_MYPS
#define TOK_MYPSTREE
#define TOK MYNETSTAT
#define TOK_MYARP
#define TOK_MYEXE

// une fonction qui creer un buffer pour identifier les partie
// une fonction qui reconnait les tokens et creer une phrase (entre |, < et >)
// une fonction qui appelle fork-exec