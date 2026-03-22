/*
- SimpleShell - Stage 2
- Author: Thenuki Munasinghe
- Student ID: A19998
- Module: CSC1021 Operating Systems
- I acknowledge DCU's Academic Integrity Policy and confirm
this work is my own.
*/

#include "simpleshell.h"

/*
-> Standard input/output functions
*/
#include <stdio.h>

/*
-> Standard library functions
*/
#include <stdlib.h>

/*
-> String handling functions
*/
#include <string.h>

/*
-> System calls
*/
#include <unistd.h>

/*
-> Directory/path limits
*/
#include <limits.h>

/*
-> File control functions
*/
#include <fcntl.h>

/*
-> Checks whether double quotes are balanced
-> Returns 1 if balanced, 0 otherwise
*/
int has_balanced_quotes(const char *input)
{
    /*
    -> Count quote characters
    */
    int count = 0;

    /*
    -> Scan input string
    */
    for (int i = 0; input[i] != '\0'; i++)
    {
        /*
        -> Count each double quote present
        */
        if (input[i] == '"')
            count++;
    }

    /*
    -> Even count means balanced
    */
    return (count % 2 == 0);
}

/*
-> Removes surrounding quotes from a string
*/
void strip_quotes(char *str)
{
    /*
    -> Get string length
    */
    int len = strlen(str);

    /*
    -> Remove leading quote
    */
    if (len > 0 && str[0] == '"')
    {
        memmove(str, str + 1, len);
        len--;
    }

    /*
    -> Remove trailing quote
    */
    if (len > 0 && str[len - 1] == '"')
    {
        str[len - 1] = '\0';
    }
}

/*
-> Reads one argument that may be quoted across multiple tokens
-> Example: "test file.txt"
-> Returns pointer to a static buffer containing the combined text
*/
char *read_quoted_token(char *token)
{
    /*
    -> Static buffer to hold combined quoted token
    */
    static char buffer[MAX_INPUT];

    /*
    -> No token means no result
    */
    if (token == NULL)
        return NULL;

    /*
    -> If token does not start with quote, return original token directly
    -> This avoids input_file and output_file sharing one static buffer
    */
    if (token[0] != '"')
    {
        strip_quotes(token);
        return token;
    }

    /*
    -> Clear buffer first
    */
    buffer[0] = '\0';

    /*
    -> Start building quoted string
    */
    strcpy(buffer, token);

    /*
    -> Keep reading until closing quote appears
    */
    while (buffer[strlen(buffer) - 1] != '"')
    {
        token = strtok(NULL, " \t\n");

        /*
        -> Stop if input ended unexpectedly
        */
        if (token == NULL)
            break;

        /*
        -> Add a space and next token
        */
        strcat(buffer, " ");
        strcat(buffer, token);
    }

    /*
    -> Remove surrounding quotes
    */
    strip_quotes(buffer);

    return buffer;
}


/*
-> Prints the current working directory as the shell prompt
*/
void print_prompt(void)
{
    /*
    -> Buffer to store current directory
    */
    char cwd[PATH_MAX];

    /*
    -> Print current directory if available
    */
    if (getcwd(cwd, sizeof(cwd)) != NULL)
        printf("%s> ", cwd);
    else
        printf("shell> ");
}

/*
-> Handles and executes one command line
*/
int execute_command(char *input)
{
    /*
    -> Array to store normal command arguments
    */
    char *args[MAX_ARGS];

    /*
    -> Token pointer used for parsing
    */
    char *token;

    /*
    -> Argument index
    */
    int i = 0;

    /*
    -> Redirection file pointers
    */
    char *input_file = NULL;
    char *output_file = NULL;
    char *error_file = NULL;

    /*
    -> Flags for append/background
    */
    int append_mode = 0;
    int background = 0;

    /*
    -> Reject unterminated quotes
    */
    if (!has_balanced_quotes(input))
    {
        fprintf(stderr, "syntax error: unterminated quote\n");
        return 1;
    }

    /*
    -> Start tokenising input
    */
    token = strtok(input, " \t\n");

    /*
    -> Parse each token
    */
    while (token != NULL && i < MAX_ARGS - 1)
    {
        /*
        -> Handle quoted arguments like "my file.txt"
        */
        if (token[0] == '"')
        {
            /*
            -> Safe temporary buffer for full quoted text
            */
            static char buffer[MAX_INPUT];

            /*
            -> Copy first token into buffer
            */
            strcpy(buffer, token);

            /*
            -> Keep reading until closing quote is found
            */
            while (buffer[strlen(buffer) - 1] != '"')
            {
                token = strtok(NULL, " \t\n");

                /*
                -> Safety check
                */
                if (token == NULL)
                    break;

                /*
                -> Append next token with a space
                */
                strcat(buffer, " ");
                strcat(buffer, token);
            }

            /*
            -> Remove surrounding quotes
            */
            strip_quotes(buffer);

            /*
            -> Store combined argument
            */
            args[i++] = buffer;
        }

        /*
        -> Input redirection <
        */
        else if (strcmp(token, "<") == 0)
        {
            /*
            -> Read filename after <
            */
            token = strtok(NULL, " \t\n");

            /*
            -> Reject missing filename
            */
            if (token == NULL)
            {
                fprintf(stderr, "syntax error: missing filename after <\n");
                return 1;
            }

            /*
            -> Read full filename, including quoted names with spaces
            */
            input_file = read_quoted_token(token);
        }

        /*
        -> Output overwrite redirection >
        */
        else if (strcmp(token, ">") == 0)
        {
            /*
            -> Read filename after >
            */
            token = strtok(NULL, " \t\n");

            /*
            -> Reject missing filename
            */
            if (token == NULL)
            {
                fprintf(stderr, "syntax error: missing filename after >\n");
                return 1;
            }

            /*
            -> Read full filename, including quoted names with spaces
            */
            output_file = read_quoted_token(token);

            /*
            -> Use overwrite mode
            */
            append_mode = 0;
        }

        /*
        -> Output append redirection >>
        */
        else if (strcmp(token, ">>") == 0)
        {
            /*
            -> Read filename after >>
            */
            token = strtok(NULL, " \t\n");

            /*
            -> Reject missing filename
            */
            if (token == NULL)
            {
                fprintf(stderr, "syntax error: missing filename after >>\n");
                return 1;
            }

            /*
            -> Read full filename, including quoted names with spaces
            */
            output_file = read_quoted_token(token);

            /*
            -> Use append mode
            */
            append_mode = 1;
        }

        /*
        -> Stderr redirection 2>
        */
        else if (strcmp(token, "2>") == 0)
        {
            /*
            -> Read filename after 2>
            */
            token = strtok(NULL, " \t\n");

            /*
            -> Reject missing filename
            */
            if (token == NULL)
            {
                fprintf(stderr, "syntax error: missing filename after 2>\n");
                return 1;
            }

            /*
            -> Read full filename, including quoted names with spaces
            */
            error_file = read_quoted_token(token);
        }

        /*
        -> Background execution
        */
        else if (strcmp(token, "&") == 0)
        {
            /*
            -> Mark command as background
            */
            background = 1;
        }

        /*
        -> Normal unquoted token
        */
        else
        {
            /*
            -> Remove quotes if any
            */
            strip_quotes(token);

            /*
            -> Store normal argument
            */
            args[i++] = token;
        }

        /*
        -> Move to next token
        */
        token = strtok(NULL, " \t\n");
    }

    /*
    -> Null-terminate argument list
    */
    args[i] = NULL;

    /*
    -> Empty command, do nothing
    */
    if (args[0] == NULL)
        return 0;

    /*
    -> Save stdout for internal-command redirection
    */
    int saved_stdout = dup(STDOUT_FILENO);

    /*
    -> Check dup succeeded
    */
    if (saved_stdout < 0)
    {
        perror("dup failed");
        return 1;
    }

    /*
    -> Apply stdout redirection for internal commands
    */
    if (output_file != NULL)
    {
        /*
        -> File descriptor for output file
        */
        int fd;

        /*
        -> Open in append or overwrite mode
        */
        if (append_mode)
            fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        else
            fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

        /*
        -> Stop if open fails
        */
        if (fd < 0)
        {
            perror("open output file");
            close(saved_stdout);
            return 1;
        }

        /*
        -> Redirect stdout
        */
        dup2(fd, STDOUT_FILENO);

        /*
        -> Close original fd
        */
        close(fd);
    }

    /*
    -> Dispatch internal commands
    */
    if (strcmp(args[0], "cd") == 0)
        change_directory(args);
    else if (strcmp(args[0], "clr") == 0)
        clear_screen(args);
    else if (strcmp(args[0], "dir") == 0)
        list_directory(args);
    else if (strcmp(args[0], "environ") == 0)
        print_environment(args);
    else if (strcmp(args[0], "echo") == 0)
        echo_message(args);
    else if (strcmp(args[0], "help") == 0)
        display_help(args);
    else if (strcmp(args[0], "pause") == 0)
        pause_shell(args);
    else if (strcmp(args[0], "quit") == 0)
        exit(0);
    else
    {
        /*
        -> Run external command
        */
        execute_external_command(args, input_file, output_file,
                                 error_file, append_mode, background);
    }

    /*
    -> Restore stdout after internal command
    */
    dup2(saved_stdout, STDOUT_FILENO);

    /*
    -> Close saved descriptor
    */
    close(saved_stdout);

    return 0;
}

/*
-> Main function
*/
int main(int argc, char *argv[])
{
    /*
    -> Input buffer
    */
    char input[MAX_INPUT];

    /*
    -> Set shell environment variable
    */
    set_shell_env(argv[0]);

    /*
    -> Batch mode
    */
    if (argc > 1)
        return run_batch_file(argv[1]);

    /*
    -> Interactive shell loop
    */
    while (1)
    {
        /*
        -> Print prompt
        */
        print_prompt();

        /*
        -> Read input
        */
        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        /*
        -> Execute command
        */
        execute_command(input);
    }

    return 0;
}