assembler: assembler.o files.o preprocessor.o macros_list.o string_utils.o firstpass.o parser.o data_struct.o output_writer.o
	gcc -ansi -Wall -pedantic-errors -g assembler.o files.o preprocessor.o macros_list.o string_utils.o firstpass.o parser.o data_struct.o output_writer.o -o assembler.out -lm
assembler.o: assembler.c assembler.h files.o preprocessor.o macros_list.o firstpass.o parser.o data_struct.o output_writer.o
	gcc -ansi -Wall -pedantic-errors -g -c assembler.c -o assembler.o
files.o: files.c files.h
	gcc -ansi -Wall -pedantic-errors -g -c files.c -o files.o
preprocessor.o: preprocessor.c preprocessor.h macros_list.o string_utils.o
	gcc -ansi -Wall -pedantic-errors -g -c preprocessor.c -o preprocessor.o
macros_list.o: macros_list.c macros_list.h
	gcc -ansi -Wall -pedantic-errors -g -c macros_list.c -o macros_list.o
firstpass.o: firstpass.c firstpass.h macros_list.o string_utils.o output_writer.o
	gcc -ansi -Wall -pedantic-errors -g -c firstpass.c -o firstpass.o
parser.o: parser.c parser.h string_utils.o
	gcc -ansi -Wall -pedantic-errors -g -c parser.c -o parser.o
data_struct.o: data_struct.c data_struct.h parser.o
	gcc -ansi -Wall -pedantic-errors -g -c data_struct.c -o data_struct.o
output_writer.o: output_writer.c output_writer.h string_utils.o data_struct.o parser.o
	gcc -ansi -Wall -pedantic-errors -g -c output_writer.c -o output_writer.o
string_utils.o: string_utils.c string_utils.h
	gcc -ansi -Wall -pedantic-errors -g -c string_utils.c -o string_utils.o
