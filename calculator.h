#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef enum
{
    NUM,
    MUL,
    SUB,
    ADD,
    DIV,
    EOI // End of input
} token_type;

typedef struct
{
    token_type type;
    char *value;
} token;
