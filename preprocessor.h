#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include "macros_list.h"

/**
* Reads .as source file, expands macros, and writes .am file
* 
* @param src_file_name: Path to input .as file
* @param dest_file_name: Path to output .am file
* @param macros_list: Pointer to the head pointer of the macro list
* @return 1 on success, 0 on syntax or I/O failure
**/
int preprocess(char *src_file_name, char *dest_file_name, MacroNode **macros_list);

/**
* Validates that a read line fits within the maximum length limit
* 
* @param buffer: Line character buffer
* @param file: Open file handle
* @return 1 if line size is valid, 0 if it exceeds 80 characters
**/
int validate_line_size(char *buffer, FILE *file);

/**
* Verifies that a given macro name follows naming rules and does not conflict with reserved language keywords
* 
* @param name: Macro name string to validate
* @return 1 if the macro name is valid, 0 if it is illegal or a reserved keyword
**/
int validate_macro_name(char *name);

/**
* Collects lines into a macro body until mcroend is encountered
* 
* @param file: Open source file pointer
* @param macro_name_buffer: Identified macro name
* @param macros_list: Pointer to the head pointer of the macro list
* @param line_number: Pointer to the line tracking counter
* @return 1 on successful extraction, 0 on error
**/
int extract_macro(FILE *file, char *macro_name_buffer, MacroNode **macros_list, int *line_number);

#endif