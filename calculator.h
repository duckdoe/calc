#include <stdio.h>

typedef enum {
    NUM,
    MUL,
    SUB,
    ADD,
    DIV
} token_type;

typedef struct 
{
    token_type type;
    char *value;
} token;
