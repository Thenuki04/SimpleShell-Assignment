/*

- SimpleShell - Stage 1
- Author: Thenuki Munasinghe
- Student ID: A19998
- Module: CSC1021 Operating Systems
- I acknowledge DCU's Academic Integrity Policy and confirm
    this work is my own.
*/

/*
- This header file contains:

1. Constant definitions used across the shell
2. Function prototypes
3. Shared declarations for multiple files

- Including this file allows simpleshell.c and utility.c
    to use the same functions and constants.
*/

#define SIMPLESHELL_H
#define SIMPLESHELL_H


/* Maximum length of a command line */
#define MAX_INPUT 1024

/* Maximum number of arguments */
#define MAX_ARGS 64



/* command parser */
int execute_command(char *input);

/* internal commands */
int change_directory(char **args);
int clear_screen(char **args);
int list_directory(char **args);
int print_environment(char **args);
int echo_message(char **args);
int display_help(char **args);
int pause_shell(char **args);

/* batch mode */
int run_batch_file(char *filename);

/* environment setup */
void set_shell_env(char *name);

/* prompt */
void print_prompt();


#endif