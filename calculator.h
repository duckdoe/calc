#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

// Tokens
typedef enum
{
    NUM,
    MUL,
    SUB,
    ADD,
    DIV,
    EOI,   // End of input
    ERROR, // If we have something we don't understand
} token_type;

typedef struct
{
    token_type type;
    char *value;
} token;

// Parser tree
typedef enum
{
    NODE_NUMBER,
    NODE_BINOP
} NodeType;

typedef struct Node Node;

struct Node
{
    NodeType type;

    union
    {
        int number;

        struct
        {
            Node *left;
            char *operator;
            Node *right;
        } binop;
    };
};