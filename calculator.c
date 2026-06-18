#include "calculator.h"

void token_to_string(token tk)
{
    printf("Token {type: %d, value: %s}\n", tk.type, tk.value);
}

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

void tokenize(char *input)
{
    int i = 0;
    char c;
    token tok;

    while (input[i] != '\0')
    {
        skip_whitespace(&i, input);

        if (input[i] == '\0')
            break;

        c = input[i];

        switch (c)
        {
        case '-':
            tok.type = SUB;
            tok.value = (char *)&c;
            i++;
            break;

        case '*':
            tok.type = MUL;
            tok.value = (char *)&c;
            i++;
            break;

        case '+':
            tok.type = ADD;
            tok.value = (char *)&c;
            i++;
            break;

        case '/':
            tok.type = DIV;
            tok.value = (char *)&c;
            i++;
            break;

        case '\0':
            tok.type = EOI;
            tok.value = (char *)&c;
            break;

        default:
            if (is_digit(c))
            {
                char literal[64];
                int start = i;

                while (input[i] != '\0' && is_digit(input[i]))
                    i++;

                int len = i - start;
                strncpy(literal, input + start, len);
                literal[len] = '\0';

                tok.type = NUM;
                tok.value = literal;

                token_to_string(tok);
                continue;
            }
            else
            {
                printf("Error: Invalid character '%c' at position %d\n", c, i);
                return;
            }
        }

        token_to_string(tok);
    }
}

int main()
{
    char input[256];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    tokenize(input);

    return 0;
}