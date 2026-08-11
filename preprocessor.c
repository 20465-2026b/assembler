#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "preprocessor.h"
#include "macros_list.h"
#include "string_utils.h"
#include "files.h"

/* Maximum allowed chars in line, not including \n */
#define MAX_LINE_SIZE 80

int preprocess(char *src_file_name, char *dest_file_name, MacroNode **macros_list)
{
	FILE *src_file; /* The file to read */
	FILE *dest_file; /* The file after preprocess */
	char line_buffer[MAX_LINE_SIZE + 2]; /* Buffer for reading file lines (+2 for newline + null terminator) */
	char token_buffer[MAX_LINE_SIZE + 1]; /* Extracted token in current line (+1 for null terminator) */
	MacroNode *macro; /* Pointer to macro node found during list search */
	int line_number = 0; /* Current line in the file for logging */
	
	int index;
	int success = 1; /* Status flag for success or error */
	
	*macros_list = NULL;
	
	src_file = fopen(src_file_name, "r");
	if (src_file == NULL) {
		printf("preprocess -> could not open file for read: %s\n", src_file_name);
		return 0;
	}
	
	dest_file = fopen(dest_file_name, "w");
	if (dest_file == NULL)
	{
		printf("preprocess -> could not open file for write: %s\n", dest_file_name);
		fclose(src_file);
		return 0;
	}
	
	while (success && fgets(line_buffer, sizeof(line_buffer), src_file) != NULL)
	{
		line_number++;
		if (!validate_line_size(line_buffer, src_file))
		{
			success = 0;
			printf("preprocess -> line %d - line is too long or invalid char\n", line_number);
			continue;
		}
		
		/* Get first token in line */
		index = get_next_token(line_buffer, 0, token_buffer);
		if (index == -1)
		{
			/* Empty Line */
			if (!file_append(dest_file, line_buffer))
			{
				success = 0;
			}
			continue;
		}
		
		if (strcmp(token_buffer, "mcro") == 0)
		{
			/* Start of a macro */
			
			/* Get macro name */
			index = get_next_token(line_buffer, index, token_buffer);
			if (index == -1)
			{
				printf("preprocess -> line %d - macro definition must contain a name\n", line_number);
				success = 0;
				continue;
			}
			
			if (!is_empty(line_buffer, index))
			{
				printf("preprocess -> line %d - unexpected token after macro name\n", line_number);
				success = 0;
				continue;
			}
			
			if (!validate_macro_name(token_buffer))
			{
				printf("preprocess -> line %d - invalid macro name: %s\n", line_number, token_buffer);
				success = 0;
				continue;
			}
			
			if (find_macro_by_name(*macros_list, token_buffer) != NULL)
			{
				printf("preprocess -> line %d - duplicate macro name: %s\n", line_number, token_buffer);
				success = 0;
				continue;
			}
			
			if (!extract_macro(src_file, token_buffer, macros_list, &line_number))
			{
				success = 0;
			}
			continue;
		}
		
		macro = find_macro_by_name(*macros_list, token_buffer);
		if (macro != NULL)
		{
			/* First token is a macro name */
			
			/* Validate rest of the line is empty */
			if (!is_empty(line_buffer, index))
			{
				printf("preprocess -> line %d - unexpected token after macro name: %s\n", line_number, macro->name);
				success = 0;
				continue;
			}
			
			/* Save macro body to file */
			if (!file_append(dest_file, macro->body))
			{
				success = 0;
			}
			continue;
		}
		
		/* Not a macro definition or a macro, copy line as is */
		if (!file_append(dest_file, line_buffer))
		{
			success = 0;
		}
	}
	
	fclose(src_file);
	fclose(dest_file);
	
	if (!success)
	{
		remove(dest_file_name);
	}
	return success;
}

int validate_line_size(char *buffer, FILE *file)
{
	size_t len;
	
	len	= strlen(buffer);
	
	if (len == 0)
	{
		printf("validate_line_size -> line starts with null terminator.\n");
		return 0;
	}
	
	if (buffer[len - 1] != '\n' && !feof(file))
	{
		printf("validate_line_size -> line too long\n");
		return 0;
	}
	return 1;
}

int validate_macro_name(char *name)
{
	/* List of all Assembly reserved words */
	char *reserved_words[] = { "mcro", "mcroend",
		".db", ".dw", ".dh", ".asciz", ".entry", ".extern", 
		"add", "sub", "and", "or", "nor", "move", "mvhi", "mvlo", 
		"addi", "subi", "andi", "ori", "nori", "bne", "beq", "blt", "bgt", "lb", "sb", "lw", "sw", "lh", "sh",
		"jmp", "la", "call", "hlt" ,
		"$0", "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", 
			"$17", "$18", "$19", "$20", "$21", "$22", "$23", "$24", "$25", "$26", "$27", "$28", "$29", "$30", "$31" };
	
	int num_words; /* Count of reserved words */
	int i;
	
	num_words = sizeof(reserved_words) / sizeof(reserved_words[0]);
	for (i = 0; i < num_words; i++)
	{
		if (strcmp(name, reserved_words[i]) == 0)
		{
			return 0;
		}
	}
	return 1;
}

int extract_macro(FILE *file, char *macro_name_buffer, MacroNode **macros_list, int *line_number)
{
	char line_buffer[MAX_LINE_SIZE + 2]; /* Buffer for reading file lines (+2 for newline + null terminator) */
	char token_buffer[MAX_LINE_SIZE + 1]; /* Extracted token in current line (+1 for null terminator) */
	MacroNode *macro = NULL; /* The extracted macro node */
	size_t line_len; /* Length of current line buffer content */
	int index;
	int success = 1; /* Status flag of success or error */
	
	macro = create_macro_node(macro_name_buffer);
	if (macro == NULL)
	{
		printf("extract_macro -> error allocating memory for macro\n");
		return 0;
	}
	
	while (success && fgets(line_buffer, sizeof(line_buffer), file) != NULL)
	{
		(*line_number)++;
		if (!validate_line_size(line_buffer, file))
		{
			success = 0;
			printf("extract_macro -> line %d - line is too long or invalid char\n", *line_number);
			continue;
		}
		
		/* Get first token in line */
		index = get_next_token(line_buffer, 0, token_buffer);
		if (strcmp(token_buffer, "mcroend") == 0)
		{
			/* End of macro */
			
			/* Validate rest of the line is empty */
			if (!is_empty(line_buffer, index))
			{
				printf("extract_macro -> line %d - unexpected token after mcroend\n", *line_number);
				success = 0;
				continue;
			}
			
			append_macro_node(macros_list, macro);
			return 1;
		}
		
		/* Append line to body of macro */
		line_len = strlen(line_buffer);
		if (macro->body_length + line_len + 1 > macro->body_capacity)
		{
			size_t new_capacity = macro->body_capacity * 2;
			char *new_body;
			
			if (new_capacity < macro->body_length + line_len + 1)
			{
				new_capacity = macro->body_length + line_len + 1;
			}
			
			new_body = (char *)realloc(macro->body, new_capacity);
			if (new_body == NULL)
			{
				printf("extract_macro -> error allocating memory for macro\n");
				success = 0;
				continue;
			}
			macro->body = new_body;
			macro->body_capacity = new_capacity;
		}
		
		strcpy(macro->body + macro->body_length, line_buffer);
		macro->body_length += line_len;
	}
	
	/* Failed to extract macro */
	free(macro->name);
	free(macro->body);
	free(macro);
	return 0;
}

