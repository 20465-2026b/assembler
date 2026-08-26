#ifndef FIRSTPASS_H
#define FIRSTPASS_H

#include "macros_list.h"
#include "data_struct.h"
#include "output_writer.h"

int first_pass(char *src_file_name, char *dest_file_name, MacroNode **macros_list, DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table);

int validate_and_check_for_label(char *line_buffer, int *index, char *token_buffer, int *token_len, char *label_name, MacroNode **macros_list, int line_number, int *label_flag);

int validate_label_name(char *label_name);

int validate_intdata_sentence(char *token_buffer, char *line_buffer, int line_number, int **datai_array, int *cd);

int validate_instr_sentence(char *token_buffer, char *line_buffer, int line_number, int **operand_array, int *array_len, Instruction *found_instr, char *operand_label);

#endif