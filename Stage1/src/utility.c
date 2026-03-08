/*
- SimpleShell - Utility Functions
- Stage 1 - This file contains implementations of all internall commands required for this stage.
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
#include <dirent.h>
#include <limits.h>

/*
- cd command : Changes current working directory.

- Usage: cd directory

- If no directory is provided, print current directory.
*/

int change_directory(char **args)
{
    if(args[1] == NULL)
    {
        char cwd[PATH_MAX];

        if(getcwd(cwd, sizeof(cwd)) != NULL)
            printf("%s\n", cwd);
    }
    else
    {
        if(chdir(args[1]) != 0)
            perror("cd failed");
    }

    return 0;
}



/*
- clr command : Clears the screen.
*/

int clear_screen(char **args)
{
    system("clear");
    return 0;
}



/*
- dir command : Lists contents of a directory.
*/

int list_directory(char **args)
{
    char *path = ".";

    if(args[1] != NULL)
        path = args[1];

    DIR *dir = opendir(path);

    if(dir == NULL)
    {
        perror("dir failed");
        return 1;
    }

    struct dirent *entry;

    while((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);

    return 0;
}



/*
- environ command : Print all environment variables.
*/

int print_environment(char **args)
{
    extern char **environ;

    for(char **env = environ; *env != NULL; env++)
    {
        printf("%s\n", *env);
    }

    return 0;
}



/*
- echo command : Print text to the terminal.
*/

int echo_message(char **args)
{
    for(int i = 1; args[i] != NULL; i++)
    {
        printf("%s ", args[i]);
    }

    printf("\n");

    return 0;
}



/*
- pause command: Pause shell until ENTER is pressed.
*/

int pause_shell(char **args)
{
    printf("Press ENTER to continue...");
    getchar();
    return 0;
}



/*
- help command : Display help manual using the more command.
*/

int display_help(char **args)
{
    system("more ../manual/readme.txt");
    return 0;
}



/*
- Batch Mode : Execute commands from a file.
*/

int run_batch_file(char *filename)
{
    FILE *file = fopen(filename, "r");

    if(file == NULL)
    {
        perror("Batch file error");
        return 1;
    }

    char line[MAX_INPUT];

    while(fgets(line, sizeof(line), file))
    {
        execute_command(line);
    }

    fclose(file);

    return 0;
}



/*
- Environment setup

Sets: shell=/full/path/to/simpleshell
*/

void set_shell_env(char *name)
{
    char *path = realpath(name, NULL);

    if(path != NULL)
    {
        setenv("shell", path, 1);
        free(path);
    }
}