#ifndef STRING_UTILS_H
#define STRING_UTILS_H

/**
* Extracts the next whitespace-delimited word from a line
* 
* @param line: Source line string
* @param start_index: Starting character offset
* @param token_buffer: Target buffer to store extracted token
* @return Ending character index in source line, or -1 if no token found
**/
int get_next_token(char *line, int start_index, char *token_buffer);

/**
* Checks if remainder of a line contains only whitespace
* 
* @param line: Source line string
* @param start_index: Starting index to check from
* @return 1 if empty or whitespace only, 0 if characters remain
**/
int is_empty(char *line, int start_index);

/**
* Allocates heap memory and duplicates a source string
* 
* @param src: Source string to duplicate
* @return Pointer to new allocated string copy, or NULL on allocation failure
**/
char* copy_string(char *src);

/**
* Verifies if a string represents an integer (with optional negative sign)
* 
* @param line: String to inspect
* @return 1 if purely numeric digits, 0 otherwise
**/
int isdigits(char *line);

/**
* Checks for illegal multiple commas without operands between them
* 
* @param line: Character line to check
* @return 1 if no consecutive commas exist, 0 if consecutive commas found
**/
int validate_no_consecutive_commas(char *line);

#endif