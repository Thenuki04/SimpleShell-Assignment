/*
- SimpleShell - Stage 2
- Author: Thenuki Munasinghe
- Student ID: A19998
- Module: CSC1021 Operating Systems
- I acknowledge DCU's Academic Integrity Policy and confirm
    this work is my own.
*/

#ifndef SIMPLESHELL_H
#define SIMPLESHELL_H

/*
-> Maximum length of user input
*/
#define MAX_INPUT 1024

/*
-> Maximum number of arguments
*/
#define MAX_ARGS 64

/* main shell functions */
void print_prompt(void);
int execute_command(char *input);

/* parsing helpers */
int has_balanced_quotes(const char *input);
void strip_quotes(char *str);
char *read_quoted_token(char *token);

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

/*
-> Executes an external command with optional
-> input, output, and stderr redirection
*/
int execute_external_command(char **args, char *input_file,
                             char *output_file, char *error_file,
                             int append_mode, int background);

#endif