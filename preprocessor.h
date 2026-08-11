#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include "macros_list.h"

int preprocess(char *src_file_name, char *dest_file_name, MacroNode **macros_list);

int validate_line_size(char *buffer, FILE *file);

int validate_macro_name(char *name);

int extract_macro(FILE *file, char *macro_name_buffer, MacroNode **macros_list, int *line_number);

#endif