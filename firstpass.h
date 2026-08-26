#ifndef FIRSTPASS_H
#define FIRSTPASS_H

#include "macros_list.h"
#include "data_struct.h"
#include "output_writer.h"

/**
* Parses .am file, builds symbol table, code image, and data image
* 
* @param src_file_name: Original .as path
* @param am_file_name: Processed .am path
* @param macros_list: Pointer to macro list
* @param data_image: Pointer to data image list head
* @param code_image: Pointer to code image list head
* @param symbol_table: Pointer to symbol table list head
* @return 1 if first pass succeeds without errors, 0 otherwise
**/
int first_pass(char *src_file_name, char *dest_file_name, MacroNode **macros_list, DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table);

/**
* Detects, extracts, and validates an optional label at the start of a line
* 
* @param line_buffer: Raw line string
* @param index: Pointer to current character index in line
* @param token_buffer: Extracted token string
* @param token_len: Pointer to token length
* @param label_name: Buffer to store label name
* @param macros_list: Pointer to macro list for name collision checks
* @param line_number: Current source line number
* @param label_flag: Pointer to flag set to 1 if label exists
* @return 1 if label syntax is valid or absent, 0 on syntax error
**/
int validate_and_check_for_label(char *line_buffer, int *index, char *token_buffer, int *token_len, char *label_name, MacroNode **macros_list, int line_number, int *label_flag);

/**
* Checks length, alphanumeric characters, and reserved words for a label
* 
* @param label_name: Label string to validate
* @return 1 if label is valid, 0 if illegal
**/
int validate_label_name(char *label_name);

/**
* Parses integer values for .db, .dh, and .dw directives
* 
* @param token_buffer: Directive name string
* @param line_buffer: Remaining arguments in line
* @param line_number: Current source line number
* @param datai_array: Pointer to dynamically allocated output int array
* @param dc: Pointer to count of parsed data elements
* @return 1 on valid syntax and ranges, 0 on error
**/
int validate_intdata_sentence(char *token_buffer, char *line_buffer, int line_number, int **datai_array, int *cd);

/**
* Parses and checks register/immediate operands for CPU instructions
* 
* @param token_buffer: Instruction name
* @param line_buffer: Line argument string
* @param line_number: Current source line number
* @param operand_array: Pointer to output integer array of operands
* @param array_len: Pointer to number of parsed operands
* @param found_instr: Pointer to matching instruction metadata
* @param operand_label: Buffer to store operand label if present
* @return 1 on valid operands, 0 on syntax or count mismatch
**/
int validate_instr_sentence(char *token_buffer, char *line_buffer, int line_number, int **operand_array, int *array_len, Instruction *found_instr, char *operand_label);

#endif