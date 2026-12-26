#include <stdio.h>
#include <stdlib.h>
#include "shell.h"

char prompt[] = "minishell$: ";
char input_str[30];

int main()
{
    //minishell
    system("clear");
    scan_input(prompt, input_str);
    return 0;
}
