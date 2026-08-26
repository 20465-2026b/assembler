#ifndef ASSEMBLER_H
#define ASSEMBLER_H

/**
* Runs preprocessing, first pass, second pass (label resolution), and output generation for a single file
* 
* @param file_name: Name of the source file to process
* @return 1 if all stages succeed, 0 on any error
**/
int assemble_file(char *file_name);

#endif
