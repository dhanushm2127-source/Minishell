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
	else if(strcmp(input_string, "pwd") == 0)//Check the input_string contain cd or not
	{
		char buff[50];
		getcwd(buff, 50);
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
	char *arr[30];
	int cmd_index[30];
	int cmd_size = -1;
    int i = 0;

	cmd_index[0] = 0;

    char *token = strtok(input_string, " ");

    while (token != NULL)
    {
		if(strcmp(token, "|") == 0)
		{
        	arr[i] = NULL;
			i++;
        	cmd_index[cmd_size] = i;
			cmd_size++;
		}
		else
		{
			arr[i] = token;
			i++;
		}
		token = strtok(NULL, " ");
    }

    arr[i] = NULL;

	
	
	if(cmd_size == 1)
	{
		execvp(arr[0], arr);
	}
	else
	{
		pipe_execvp(arr,cmd_index,cmd_size);
	}
}


void pipe_execvp(char *argv[],int *cmd_indx,int cmd_size)
{
	int stdin = dup(0);
	int stdout = dup(1);

	int fd[2];
	for(int i=0;i<cmd_size;i++)
	{
		if(i < cmd_size-1)
		{
			if(pipe(fd)==-1)
				return;
		}

		int pid = fork();
		if(pid > 0)
		{
			if(i < cmd_size-1)
			{
				close(fd[1]);
				dup2(fd[0],0);
				close(fd[0]);
			}
			wait(NULL);
		}
		else if(pid == 0)
		{
			if(i < cmd_size-1)
			{
				close(fd[0]);
				dup2(fd[1],1);
			}
			execvp(argv[cmd_indx[i]],argv+cmd_indx[i]);
		}	
	}
	dup2(stdin,0);
	dup2(stdout,1);
	close(stdin);
	close(stdout);
}
