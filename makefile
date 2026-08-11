assembler: assembler.o files.o preprocessor.o macros_list.o string_utils.o
	gcc -ansi -Wall -pedantic-errors -g assembler.o files.o preprocessor.o macros_list.o string_utils.o -o assembler.out
assembler.o: assembler.c assembler.h files.o preprocessor.o macros_list.o
	gcc -ansi -Wall -pedantic-errors -g -c assembler.c -o assembler.o
files.o: files.c files.h
	gcc -ansi -Wall -pedantic-errors -g -c files.c -o files.o
preprocessor.o: preprocessor.c preprocessor.h macros_list.o string_utils.o
	gcc -ansi -Wall -pedantic-errors -g -c preprocessor.c -o preprocessor.o
macros_list.o: macros_list.c macros_list.h
	gcc -ansi -Wall -pedantic-errors -g -c macros_list.c -o macros_list.o
string_utils.o: string_utils.c string_utils.h
	gcc -ansi -Wall -pedantic-errors -g -c string_utils.c  -o string_utils.o
