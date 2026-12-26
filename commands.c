/*builtin commands*/

#include "shell.h"

extern char *external_cmd[152];
char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
					"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
					"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};


void extract_external_commands(char **external_commands)
{
	//s1 -- open file in read mode and read till \n
	//s2 -- take a length of first cmd
	//s3 -- allocate col memory based on the length
	//s4 -- store teh cmd[] in external_cmd[][]
}

char *get_command(char *input_string)
{
	//fetch the first word  -> input_str =  ls - l
	// fetch only the ls and return 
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
/*	1. cd
		2. pwd
		3. exit

	//Check the input_string contain cd or not
	//If it is 
		chdir(input_string + 3);


	//Check the input_string contain cd or not
	//If it is
		char buff[50]
		getcwd(buff, 50)
		print the buff

	//Check the input_string contains exit or not
	//If it is 
		exit(0)
*/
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
