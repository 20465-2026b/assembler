#ifndef STRING_UTILS_H
#define STRING_UTILS_H

int get_next_token(char *line, int start_index, char *token_buffer);

int is_empty(char *line, int start_index);

char* copy_string(char *src);

int isdigits(char *line);

int validate_no_consecutive_commas(char *line);

#endif