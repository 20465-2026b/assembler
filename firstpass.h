#ifndef FIRSTPASS_H
#define FIRSTPASS_H

#include "macros_list.h"
#include "data_struct.h"
#include "output_writer.h"

int first_pass(char *src_file_name, char *dest_file_name, MacroNode **macros_list, DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table);

int validate_label_name(char *label_name);

int validate_intdata_sentence(char *token_buffer, char *line_buffer, int line_number, int **datai_array, int *cd);

int validate_instr_sentence(char *token_buffer, char *line_buffer, int line_number, int **operand_array, int *array_len, Instruction *found_instr, char *operand_label);

#endif