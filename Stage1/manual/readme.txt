-> SimpleShell User Manual - Stage 1

-> Name: Thenuki Munasinghe
-> Student Number: A19998
-> Module: CSC1021 Operating Systems
-> I acknowledge DCU's Academic Integrity Policy and confirm
    this work is my own.

-> INTERNAL COMMANDS:


cd <directory>
    Change the current working directory.
    If no directory is given, displays the current directory.
    Example: cd /tmp
             cd

clr
    Clear the terminal screen using the system's clear command.
    Example: clr

dir <directory>
    List the contents of a directory using ls -al.
    If no directory is given, lists the current directory.
    Example: dir /home
             dir

environ
    Display all environment variables currently set in the shell.
    Example: environ

echo <text>
    Display text on the screen followed by a new line.
    Multiple spaces/tabs are reduced to a single space.
    Example: echo Hello World

pause
    Pause the shell's operation until the Enter key is pressed.
    Example: pause

help
    Display this user manual using the 'more' filter.
    Example: help

quit
    Exit the SimpleShell program.
    Example: quit

BATCH MODE:
-----------
The shell can process commands from a file:
    ./simpleshell batchfile.txt

Example batch file (commands.txt):
    echo Starting batch processing
    dir
    echo Done
    quit

ENVIRONMENT:
------------
The shell sets the environment variable:
    shell=/full/path/to/simpleshell

ERROR HANDLING:
---------------
The shell provides error messages when operations fail
(e.g., invalid directory, missing batch file).