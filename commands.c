/*builtin commands*/

#include "shell.h"


char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
					"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
					"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};


void extract_external_commands(char **external_commands)
{
	//s1 -- open file in read mode and read till \n
	char cmd[50];
	int fd = open("external_cmd.txt", O_RDONLY);
	if(fd == -1)
	{
		printf("Failed to open failed\n");
		return;
	}

	int i = 0, j = 0;
	char ch;
	while(read(fd, &ch, 1) > 0)
	{
		if(ch == '\n')
		{
			cmd[i] = '\0';
			external_commands[j] = malloc(strlen(cmd) + 1);
			strcpy(external_commands[j], cmd);
			j++;
			i = 0;
		}
		else
		{
			cmd[i] = ch;
			i++;
		}
	}
	external_commands[j] = NULL;
	close(fd);
}

char *get_command(char *input_string)
{
	char cmd[40];
	sscanf(input_string, "%s", cmd);
	char *command = malloc(strlen(cmd) + 1);
	if(command == NULL)
		return -1;
	strcpy(command, cmd);
	return command;
}

int check_command_type(char *command)
{
	//Compare the cmd[] with builtin[][]
	for(int i = 0; builtins[i] != NULL; i++)
	{
		//if it is matching 
		if(strcmp(command, builtins[i]) == 0)
		{
			return BUILTIN;
		}
	}

	//compare cmd[] with external_cmd[][]
	extern char *external_cmd[152];
	for(int i = 0; external_cmd[i] != NULL; i++)
	{
		//if it is matching 
		if(strcmp(command, external_cmd[i]) == 0)
		{
			return EXTERNAL;
		}
	}
	//else 
	return NO_COMMAND;
}

void execute_internal_commands(char *input_string)
{
	// 1. cd
	// 2. pwd
	// 3. exit

	//Check the input_string contain cd or not
	if(strncmp(input_string, "cd ", 3) == 0)
	{
		chdir(input_string + 3);
	}
	else if(strcmp(string_string, "pwd") == 0)//Check the input_string contain cd or not
	{
		char buff[50]
		getcwd(buff, 50)
		printf("%s\n", buff);
	}
	else if(strcmp(input_string, "exit") == 0)//Check the input_string contains exit or not
	{
		exit(0);
	}
}

void execute_external_commands(char *input_string)
{
/*
	//Convert the 1d arr[] to 2d arr[][]   (where ' ' is occur increment the row )
	//Pipe is present or not 
	//if pipe is not present
		execvp(arr[0], arr)

	//if pipe is present 
		write a n-pipe logic
*/
}
