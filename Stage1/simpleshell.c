
/*
- SimpleShell - Stage1
- Author: Thenuki Munasinghe
- Student ID: A19998
- Module: CSC1021 Operating Systems
- I acknowledge DCU's Academic Integrity Policy and confirm
this work is my own.
*/

#include "simpleshell.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

/*
-> Prints the shell prompt.
-> The prompt must display the current working directory
    as required by the assignment specification.
*/

void print_prompt()
{
    char cwd[PATH_MAX];

    /* get current working directory */
    if(getcwd(cwd, sizeof(cwd)) != NULL)
    {
        printf("%s> ", cwd);
    }
    else
    {
        printf("shell> ");
    }
}

/* Main Function*/

int main(int argc, char *argv[])
{
    char input[MAX_INPUT];

    /* set environment variable shell=/path/to/simpleshell */
    set_shell_env(argv[0]);

    if(argc > 1)
    {
        FILE *batch = fopen(argv[1], "r");

        if(batch == NULL)
        {
            perror("Batch file error");
            return 1;
        }

        while(fgets(input, MAX_INPUT, batch))
        {
            execute_command(input);
        }

        fclose(batch);
        return 0;
    }

    while(1)
    {
        /* print prompt */
        print_prompt();
        
        /* read user input */
        if(fgets(input, MAX_INPUT, stdin) == NULL)
        {
            printf("\n");
            break;
        }
        
        /* process command */
        execute_command(input);
    }

    return 0;
}

/*
- Command Parser
-> This function breaks user input into tokens (arguments)
    and calls the correct internal command.
*/

int execute_command(char *input)
{
    char *args[MAX_ARGS];
    char *token;

    int i = 0;

    /* split input into tokens */
    token = strtok(input, " \t\n");

    while(token != NULL && i < MAX_ARGS-1)
    {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }

    args[i] = NULL;

    /* empty command */
    if(args[0] == NULL)
        return 0;

    /* check internal commands */
    if(strcmp(args[0], "cd") == 0)
        return change_directory(args);

    if(strcmp(args[0], "clr") == 0)
        return clear_screen(args);

    if(strcmp(args[0], "dir") == 0)
        return list_directory(args);

    if(strcmp(args[0], "environ") == 0)
        return print_environment(args);

    if(strcmp(args[0], "echo") == 0)
        return echo_message(args);

    if(strcmp(args[0], "help") == 0)
        return display_help(args);

    if(strcmp(args[0], "pause") == 0)
        return pause_shell(args);

    if(strcmp(args[0], "quit") == 0)
        exit(0);

    printf("Command not recognised\n");

    return 1;
}