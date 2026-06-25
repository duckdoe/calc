#include "calculator.h"

bool is_digit(char c)
{
    return c >= '0' && c <= '9';
}

bool is_whitespace(char c)
{
    return c == ' ' || c == '\n' || c == '\r';
}

void skip_whitespace(int *i, char *input)
{
    while (input[*i] != '\0' && is_whitespace(input[*i]))
    {
        (*i)++;
    }
}

token tokenize(char *input, int *pos)
{
    char c;
    token tok;

    skip_whitespace(pos, input);

    c = input[*pos];

    switch (c)
    {
    case '-':
        tok.type = SUB;
        tok.value = "-";
        (*pos)++;
        break;

    case '*':
        tok.type = MUL;
        tok.value = "*";
        (*pos)++;
        break;

    case '+':
        tok.type = ADD;
        tok.value = "+";
        (*pos)++;
        break;

    case '/':
        tok.type = DIV;
        tok.value = "/";
        (*pos)++;
        break;

    case '\0':
        tok.type = EOI;
        tok.value = NULL;
        break;

    default:
        if (is_digit(c))
        {
            char literal[64];
            int start = *pos;

            while (input[*pos] != '\0' && is_digit(input[*pos]))
                (*pos)++;

            int len = *pos - start;
            strncpy(literal, input + start, len);
            literal[len] = '\0';

            tok.type = NUM;
            tok.value = malloc(len + 1);

            if (tok.value == NULL)
            {
                // handle allocation failure

                tok.type = ERROR;
                tok.value = NULL;
                return tok;
            }
            strcpy(tok.value, literal);
            tok.value[len] = '\0';

            return tok;
        }
        else
        {
            tok.type = ERROR;
            tok.value = (char *)&c;
        }
    }

    return tok;
}

token *get_token_list(char *input, int *pos)
{
    token *tokens = NULL;
    int count = 0;
    token tk;

    while ((tk = tokenize(input, pos)).type != EOI)
    {
        token *tmp = realloc(tokens, sizeof(token) * (count + 1));

        if (tmp == NULL)
        {
            // free memory if realloc fails
            for (int i = 0; tokens[i].type != EOI; i++)
            {
                free(tokens[i].value);
            }

            free(tokens);
            return NULL;
        }

        tokens = tmp;
        tokens[count++] = tk;
    }

    // Add the EOI token at the end
    token *tmp = realloc(tokens, sizeof(token) * (count + 1));

    if (tmp == NULL)
    {
        // free memory if realloc fails
        for (int i = 0; tokens[i].type != EOI; i++)
        {
            free(tokens[i].value);
        }

        free(tokens);
        return NULL;
    }

    tokens = tmp;
    tokens[count++] = (token){EOI, NULL};

    return tokens;
}

int evaluate(int left, char operator, int right)
{

    switch (operator)
    {
    case '-':
        return left - right;
        break;
    case '+':
        return left + right;
        break;
    case '*':
        return left * right;
        break;
    case '/':
        return left / right;
        break;

    default:
        break;
    }
}

int main()
{
    char input[256];
    fgets(input, sizeof(input), stdin);

    input[strcspn(input, "\n")] = '\0';

    token *tokens = get_token_list(input, &(int){0});

    int i = 0;
    int res;

    if (tokens[i].type == NUM)
    {
        int left = atoi(tokens[i].value);
        if (tokens[i].type != NUM)
        {
            printf("Something happened while trying to solve your calculation, left");
            return 0;
        }

        while (tokens[i].type != EOI)
        {
            i++;

            if (tokens[i].type == EOI)
                break;

            char *operator = tokens[i].value;

            if (tokens[i].type != MUL && tokens[i].type != ADD && tokens[i].type != SUB && tokens[i].type != DIV)
            {
                printf("Something happened while i was trying to solve your calculation, op %s", tokens[i].value);
                return 0;
            }

            i++;
            int right = atoi(tokens[i].value);

            if (tokens[i].type != NUM)
            {
                printf("Something happened while trying to solve your calculation, right");
                return 0;
            }

            left = evaluate(left, operator[0], right);
        }
        printf("%d\n", left);
    }

    free(tokens);
}