# simpleshell - Stage 1 makefile

simpleshell: simpleshell.c utility.c simpleshell.h
	gcc -Wall simpleshell.c utility.c -o simpleshell