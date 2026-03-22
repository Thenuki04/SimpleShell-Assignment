SimpleShell User Manual - Stage 2

Name: Thenuki Munasinghe
Student Number: A19998
Module: CSC1021 Operating Systems
I acknowledge DCU's Academic Integrity Policy and confirm this work is my own.

--------------------------------------------------
1. INTRODUCTION
--------------------------------------------------
SimpleShell is a simple command line shell written in C for Linux.

Stage 2 extends Stage 1 by adding:
- External command execution
- Input and output redirection
- Background execution

--------------------------------------------------
2. RUNNING THE SHELL
--------------------------------------------------
To run the shell in interactive mode:

    ./bin/simpleshell

To run the shell in batch mode:

    ./bin/simpleshell batchfile.txt

--------------------------------------------------
3. PROMPT
--------------------------------------------------
The shell prompt displays the current working directory.

Example:
/home/student/Stage2>

--------------------------------------------------
4. INTERNAL COMMANDS
--------------------------------------------------

cd <directory>
    Changes the current directory.
    If no directory is given, it prints the current directory.

clr
    Clears the terminal screen.

dir <directory>
    Lists the contents of a directory using "ls -al".
    If no directory is given, it lists the current directory.

environ
    Displays all environment variables.

echo <text>
    Displays text followed by a new line.

help
    Displays this manual using the "more" command.

pause
    Pauses the shell until the Enter key is pressed.

quit
    Exits the shell.

--------------------------------------------------
5. BATCH MODE
--------------------------------------------------
The shell can execute commands from a file.

Example:

    ./bin/simpleshell batch.txt

Each line in the file is executed as a command.
The shell exits when the end of the file is reached.

--------------------------------------------------
6. EXTERNAL COMMANDS
--------------------------------------------------
Any command that is not an internal command is treated as an external command.

The shell creates a child process using fork() and executes the program using execvp().

Examples:
    ls
    pwd
    date
    cat file.txt

--------------------------------------------------
7. ENVIRONMENT VARIABLES
--------------------------------------------------
The shell sets the following environment variable:

    shell=/full/path/to/simpleshell

When executing external commands, the child process sets:

    parent=/full/path/to/simpleshell

The PWD variable is updated when the directory changes using cd.

--------------------------------------------------
8. INPUT AND OUTPUT REDIRECTION
--------------------------------------------------

Input Redirection (<)
    Redirects input from a file.

Example:
    sort < input.txt

Output Redirection (>)
    Redirects output to a file.
    The file is created if it does not exist.
    The file is overwritten if it exists.

Example:
    ls > output.txt

Append Redirection (>>)
    Appends output to a file.
    The file is created if it does not exist.

Example:
    date >> log.txt

Input and output can be used together:

    sort < input.txt > output.txt

--------------------------------------------------
9. INTERNAL COMMAND REDIRECTION
--------------------------------------------------
Output redirection is supported for:

    dir
    environ
    echo
    help

Examples:
    dir > list.txt
    environ > env.txt
    echo hello > message.txt
    help > help.txt

--------------------------------------------------
10. BACKGROUND EXECUTION
--------------------------------------------------
A command followed by "&" runs in the background.

The shell immediately returns to the prompt without waiting.

Example:
    sleep 5 &

Background execution is only supported for external commands.

--------------------------------------------------
11. ERROR HANDLING
--------------------------------------------------
The shell displays error messages for:
- invalid directory changes
- missing files for redirection
- invalid batch files
- failed system calls (fork, exec, open)

--------------------------------------------------
