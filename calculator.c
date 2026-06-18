#include "calculator.h"

int main()
{
    char *input;
    fgets(input, sizeof(input), stdin);

    printf("%s", input);

    return 0;
}