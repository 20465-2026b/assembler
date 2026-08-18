assembler: assembler.o files.o preprocessor.o macros_list.o string_utils.o firstpass.o parser.o data_struct.o
	gcc -ansi -Wall -pedantic-errors -g assembler.o files.o preprocessor.o macros_list.o string_utils.o firstpass.o parser.o data_struct.o -o assembler.exe
assembler.o: assembler.c assembler.h files.o preprocessor.o macros_list.o firstpass.o parser.o data_struct.o
	gcc -ansi -Wall -pedantic-errors -g -c assembler.c
files.o: files.c files.h
	gcc -ansi -Wall -pedantic-errors -g -c files.c
preprocessor.o: preprocessor.c preprocessor.h macros_list.o string_utils.o
	gcc -ansi -Wall -pedantic-errors -g -c preprocessor.c
macros_list.o: macros_list.c macros_list.h
	gcc -ansi -Wall -pedantic-errors -g -c macros_list.c
firstpass.o: firstpass.c firstpass.h macros_list.o string_utils.o
	gcc -ansi -Wall -pedantic-errors -g -c firstpass.c -o firstpass.o
parser.o: parser.c parser.h string_utils.o
	gcc -ansi -Wall -pedantic-errors -g -c parser.c -o parser.o
data_struct.o: data_struct.c data_struct.h parser.o
	gcc -ansi -Wall -pedantic-errors -g -c data_struct.c -o data_struct.o
string_utils.o: string_utils.c string_utils.h
	gcc -ansi -Wall -pedantic-errors -g -c string_utils.c