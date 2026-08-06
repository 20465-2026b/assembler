assembler: assembler.c assembler.h
	gcc -ansi -Wall -pedantic-errors -g assembler.c -o assembler.out
