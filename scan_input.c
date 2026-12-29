#include <stdio.h>
#include "shell.h"
#include <string.h>
#include <signal.h>

int pid;
int status;
char *external_cmd[152];
extern char prompt[];
extern char input_str[30];


void signal_handler(int signum)
{
    if(signum == SIGINT)
    {
        if(pid == 0)
        printf("%s", prompt);
    }
    else if(signum == SIGTSTP)
    {
        if(pid == 0)
        {
            printf("%s", prompt);
        }
        else
            insert_first(input_str); //Store all the stopped process in the SLL
    }
    else if(signum == SIGCHLD)
    {
        //Clear the resources
    }
}

void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    extract_external_commands(external_cmd);

    while(1)
    {
        printf(ANSI_COLOR_GREEN "%s" ANSI_COLOR_RESET, prompt);
        char curr_dir[50];
        getcwd(curr_dir, 50);
        printf(ANSI_COLOR_BLUE "%s"": " ANSI_COLOR_RESET, curr_dir);
        scanf(" %[^\n]", input_string);

        //Check the input_str contain PS1= or not
        if(strncmp(input_string, "PS1=", 4) == 0)
        {
            //check the input_String contain space or not
            if(strchr(input_string + 4, ' ') == NULL)
            {
                //If space is not present
                strcpy(prompt, input_string + 4);
            }
            else
            {
                //If space is present 
                printf("ERROR.... PS1 invalid, can't change the prompt name\n");
            }
        }
        else
        {
            char *cmd = get_command(input_string);
            int ret = check_command_type(cmd);

            if(ret == BUILTIN)
            {
                //Logic for executing internal cmd
                execute_internal_commands(input_string);
            }
            else if(ret == EXTERNAL)
            {
                //Logic for executing external cmd
                pid = fork();
                if(pid > 0)
                {
                    //Parent
                    waitpid(pid, &status, WUNTRACED);
                }
                else if(pid == 0)
                {
                    //Child
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);
                    execute_external_commands(input_string);
                }
            }
            else
            {
                //print error
                printf("%s: command not found\n", input_string);
            }
        }
    }
}