/*
- SimpleShell - utility - Stage 2
- Author: Thenuki Munasinghe
- Student ID: A19998
- Module: CSC1021 Operating Systems
- I acknowledge DCU's Academic Integrity Policy and confirm
    this work is my own.
- Utility functions for SimpleShell
*/

#include "simpleshell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <fcntl.h>
#include <sys/wait.h>

/*
-> Changes current directory
*/
int change_directory(char **args)
{
    /*
    -> Buffer for current working directory
    */
    char cwd[PATH_MAX];

    /*
    -> If no directory was given, print current directory
    */
    if (args[1] == NULL)
    {
        if (getcwd(cwd, sizeof(cwd)) != NULL)
            printf("%s\n", cwd);
        else
            perror("getcwd failed");

        return 0;
    }

    /*
    -> Otherwise try to change directory
    */
    if (chdir(args[1]) != 0)
    {
        perror("cd failed");
        return 1;
    }


    /*
    -> Update PWD after successful directory change
    */
    if (getcwd(cwd, sizeof(cwd)) != NULL)
    {
        if (setenv("PWD", cwd, 1) != 0)
            perror("setenv failed");
    }
    else
    {
        perror("getcwd failed");
    }

    return 0;
}

/*
-> Clears the screen
*/
int clear_screen(char **args)
{
    system("clear");
    return 0;
}

/*
-> Lists directory contents using ls -al
*/
int list_directory(char **args)
{
    /*
    -> Use given path or current directory
    */
    char *path = (args[1] != NULL) ? args[1] : ".";

    /*
    -> Create child process
    */
    pid_t pid = fork();

    /*
    -> Child runs ls -al
    */
    if (pid == 0)
    {
        execlp("ls", "ls", "-al", path, NULL);
        exit(1);
    }
    /*
    -> Parent waits
    */
    else
    {
        wait(NULL);
    }

    return 0;
}

/*
-> Prints environment variables
*/
int print_environment(char **args)
{
    /*
    -> Access process environment
    */
    extern char **environ;

    /*
    -> Print each environment variable
    */
    for (char **env = environ; *env; env++)
        printf("%s\n", *env);

    return 0;
}

/*
-> Echo command
*/
int echo_message(char **args)
{
    /*
    -> Print all arguments after echo
    */
    for (int i = 1; args[i] != NULL; i++)
    {
        printf("%s", args[i]);

        /*
        -> Print spaces only between arguments
        */
        if (args[i + 1] != NULL)
            printf(" ");
    }

    printf("\n");
    return 0;
}

/*
-> Displays help file
*/
int display_help(char **args)
{
    system("more manual/readme.txt");
    return 0;
}

/*
-> Pauses shell until Enter is pressed
*/
int pause_shell(char **args)
{
    printf("Press Enter...");
    getchar();
    return 0;
}

/*
-> Runs commands from a batch file
*/
int run_batch_file(char *filename)
{
    /*
    -> Open batch file
    */
    FILE *file = fopen(filename, "r");

    /*
    -> Buffer for each line
    */
    char line[MAX_INPUT];

    /*
    -> Check file opened successfully
    */
    if (!file)
    {
        perror("batch error");
        return 1;
    }

    /*
    -> Execute each line
    */
    while (fgets(line, sizeof(line), file))
        execute_command(line);

    /*
    -> Close batch file
    */
    fclose(file);
    return 0;
}

/*
-> Sets shell environment variable
*/
void set_shell_env(char *name)
{
    /*
    -> Get full absolute path of shell executable
    */
    char *path = realpath(name, NULL);

    /*
    -> Save it in environment if available
    */
    if (path)
    {
        setenv("shell", path, 1);
        free(path);
    }
}

/*
-> Executes external commands
*/
int execute_external_command(char **args, char *input_file,
                             char *output_file, char *error_file,
                             int append_mode, int background)
{
    /*
    -> Create child process
    */
    pid_t pid = fork();

    /*
    -> Child process
    */
    if (pid == 0)
    {
        /*
        -> Read shell path from environment
        */
        char *shell = getenv("shell");

        /*
        -> Set parent variable if shell path exists
        */
        if (shell)
            setenv("parent", shell, 1);

        /*
        -> Input redirection
        */
        if (input_file)
        {
            /*
            -> Open input file for reading
            */
            int fd = open(input_file, O_RDONLY);

            /*
            -> Stop if open fails
            */
            if (fd < 0)
            {
                perror("open input file");
                exit(1);
            }

            /*
            -> Replace stdin with file
            */
            dup2(fd, STDIN_FILENO);

            /*
            -> Close original descriptor
            */
            close(fd);
        }

        /*
        -> Output redirection
        */
        if (output_file)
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
                exit(1);
            }

            /*
            -> Replace stdout with file
            */
            dup2(fd, STDOUT_FILENO);

            /*
            -> Close original descriptor
            */
            close(fd);
        }

        /*
        -> Stderr redirection
        */
        if (error_file)
        {
            /*
            -> Open error file in overwrite mode
            */
            int fd = open(error_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

            /*
            -> Stop if open fails
            */
            if (fd < 0)
            {
                perror("open stderr file");
                exit(1);
            }

            /*
            -> Replace stderr with file
            */
            dup2(fd, STDERR_FILENO);

            /*
            -> Close original descriptor
            */
            close(fd);
        }

        /*
        -> Run external command
        */
        execvp(args[0], args);

        /*
        -> Only runs if execvp fails
        */
        perror("exec failed");
        exit(1);
    }
    /*
    -> Parent process
    */
    else
    {
        /*
        -> Wait for foreground command
        */
        if (!background)
            wait(NULL);
        else
            printf("Running in background...\n");
    }

    return 0;
}