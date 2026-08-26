#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include "firstpass.h"
#include "string_utils.h"
#include "parser.h"

#define MAX_LINE_SIZE 80 /* Maximum allowed chars in line, not including \n */
#define MAX_LABEL_SIZE 31 /* Maximum allowed chars in label */

int first_pass(char *src_file_name, char *am_file_name, MacroNode **macros_list, DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table)
{
	SymbolRow *entry_table = NULL;
	
	int IC = INIT_IC_VAL; /* Instruction counter */
	int DC = 0; /* Data counter */
	
	FILE *am_file; /* The file to read */
	char line_buffer[MAX_LINE_SIZE + 2]; /* Buffer for reading file lines (+2 for newline + null terminator) */
	char token_buffer[MAX_LINE_SIZE + 1]; /* Extracted token in current line (+1 for null terminator) */
	int line_number = 0; /* Current line in the file for logging */
	char comment_token[MAX_LINE_SIZE + 1]; /* Extracted token in current line a comment at the end of the line (+1 for null terminator) */
	char label_name[MAX_LABEL_SIZE + 1] = {'\0'}; /* Name holder for current label (+1 for null terminator) */
	
	int index; /* The location in the line's characters array that the current word ends with a whitespace note */
	int success = 1; /* Status flag for success or error */
	
	am_file = fopen(am_file_name, "r");
	if (am_file == NULL)
	{
		printf("first_pass -> could not open file for read: %s\n", am_file_name);
		return 0;
	}
	
	while (fgets(line_buffer, sizeof(line_buffer), am_file) != NULL)
	{
		int token_len = 0; /* The size of the string inside the variable token_buffer */
		int label_flag = 0; /* Status flag for label existence */
		Instruction *found_instr = NULL; /* Holds the current insertion in the sentence */
		
		
		SubFuncType datrb = SUB_FUNC_TYPE_NONE; /* Type of directive symbol */
		SubFuncType catrb = SUB_FUNC_TYPE_NONE; /* Type of code symbol */
		int *data_array = NULL; /* Holds the data in the current sentence */
		char operand_label[MAX_LABEL_SIZE] = {'\0'}; /* Holds the label name from the data in the current sentence */
		int array_len = 0; /* The amount of data in the current sentence */
		int data_size = 0; /* The size type (in bit) of data */
		
		/* Line parsing stage */
		
		line_number++;
		memset(label_name, 0, sizeof(label_name));
		
		index = get_next_token(line_buffer, 0, token_buffer);
		token_len = strlen(token_buffer);
		
		if (index == -1) continue; /* Empty Line */
		
		if (token_buffer[0] == ';') continue; /* Comment line */
		
		if(!validate_and_check_for_label(line_buffer, &index, token_buffer, &token_len, label_name, macros_list, line_number, &label_flag)) continue; /* check label in sentence & valid */
		
		if (token_buffer[0] == '.')
		{
			Directive *found_dir; /* Holds the current directive in the sentence */
			
			found_dir = find_directive_by_name(token_buffer);
			
			if (found_dir == NULL)
			{
				printf("first_pass -> line %d - unknown directive name: %s\n", line_number, token_buffer);
				success = 0;
				continue;
			}
			
			if ((*found_dir).sub_func_type == INT_DATA)
			{
				char *linecpy = (char *)malloc(strlen(line_buffer) + 1); /* Copy of the row to avoid damaging its content */
				char *linecpy_tkn; /* Temporary pointer that can be promoted to allow dynamic allocation to be released */
				
				if(linecpy == NULL)
				{
					printf("first_pass -> error allocating memory for linecpy\n");
					success = 0;
					free(found_dir);
					continue;
				}
				
				strcpy(linecpy, line_buffer);
				linecpy_tkn = linecpy + index;
				
				if (!validate_intdata_sentence(token_buffer, linecpy_tkn, line_number, &data_array, &array_len))
				{
					free(data_array);
					success = 0;
					free(linecpy);
					free(found_dir);
					continue;
				}
				
				if (strcmp((*found_dir).dir_name, ".db") == 0) data_size = BYTE;
				if (strcmp((*found_dir).dir_name, ".dh") == 0) data_size = H_WORD;
				if (strcmp((*found_dir).dir_name, ".dw") == 0) data_size = WORD;
				
				free(linecpy);
			}
			
			if ((*found_dir).sub_func_type == STR_DATA)
			{
				int i;
				int *temp_array = NULL; /* Temporary array for reallocation */
				
				get_next_token(line_buffer, index, comment_token);
				if ((is_empty(line_buffer, index)) || (comment_token[0] == ';'))
				{
					printf("first_pass -> line %d - missing arguments in the statement\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				index = get_next_token(line_buffer, index, token_buffer);
				token_len = strlen(token_buffer);
				get_next_token(line_buffer, index, comment_token);
				
				if ((!((is_empty(line_buffer, index)) || (comment_token[0] == ';'))) && (token_buffer[token_len - 1] == '"'))
				{
					printf("first_pass -> line %d - to many arguments in the statement\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				if (token_buffer[0] != '"')
				{
					printf("first_pass -> line %d - arguments missing quotes\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				array_len = 0;
				i = 1; /* Counter for i = 1 and -1 for quotes */
				while ((index != -1) && (token_buffer[token_len - 1] != '"'))
				{
					temp_array = (int *)realloc(data_array, ((array_len + 1) * sizeof(int)));
					if (temp_array == NULL)
					{
						printf("first_pass -> error allocating memory for data array\n");
						free(data_array);
						data_array = NULL;
						success = 0;
						free(found_dir);
						free(data_array);
						continue;
					}
					
					data_array = temp_array;
					data_array[array_len] = (int)token_buffer[i];
					
					array_len++;
					i++;
					
					if ((token_len <= i) && (token_buffer[token_len - 1] != '"'))
					{
						temp_array = (int *)realloc(data_array, ((array_len + 1) * sizeof(int)));
						if (temp_array == NULL)
						{
							printf("first_pass -> error allocating memory for data array\n");
							free(data_array);
							data_array = NULL;
							success = 0;
							free(found_dir);
							free(data_array);
							continue;
						}
						
						data_array = temp_array;
						data_array[array_len] = ' ';
						
						array_len++;
						
						index = get_next_token(line_buffer, index, token_buffer);
						token_len = strlen(token_buffer);
						get_next_token(line_buffer, index, comment_token);
						i = 0; /* Initial counter for i = 1 for quotes */
					}
				}
				
				if ((index == -1)) /*(token_buffer[token_len - 1] != '"') && (token_buffer != '\0'))*/
				{
					printf("first_pass -> line %d - arguments missing quotes\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				for (i = 0; i < token_len - 1; i++) /* Index for i = 1 and -1 for quotes */
				{
					if (array_len == 0) i++;
					
					temp_array = (int *)realloc(data_array, ((array_len + 1) * sizeof(int)));
					if (temp_array == NULL)
					{
						printf("first_pass -> error allocating memory for data array\n");
						free(data_array);
						data_array = NULL;
						success = 0;
						free(found_dir);
						free(data_array);
						continue;
					}
					
					data_array = temp_array;
					data_array[array_len] = (int)token_buffer[i];
					
					array_len++;
				}
				
				if (!((is_empty(line_buffer, index)) || (comment_token[0] == ';')))
				{
					printf("first_pass -> line %d - to many arguments in the statement\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				data_size = BYTE;
			}
			
			if ((label_flag) && (((*found_dir).sub_func_type == EXTERNAL) || ((*found_dir).sub_func_type == ENTRY)))
			{
				printf("first_pass -> line %d - Warning: Label in a not data directive sentence: %s\n", line_number, label_name);
				label_flag = 0;
			}
			
			if (((*found_dir).sub_func_type == EXTERNAL) || ((*found_dir).sub_func_type == ENTRY))
			{
				get_next_token(line_buffer, index, comment_token);
				if ((is_empty(line_buffer, index)) || (comment_token[0] == ';'))
				{
					printf("first_pass -> line %d - missing arguments in the statement\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				index = get_next_token(line_buffer, index, token_buffer);
				token_len = strlen(token_buffer);
				get_next_token(line_buffer, index, comment_token);
				
				if (!((is_empty(line_buffer, index)) || (comment_token[0] == ';')))
				{
					printf("first_pass -> line %d - to many arguments in the statement\n", line_number);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				strcpy(label_name, token_buffer);
				
				if (!validate_label_name(label_name))
				{
					printf("first_pass -> line %d - invalid label name: %s \n", line_number, label_name);
					success = 0;
					free(found_dir);
					free(data_array);
					continue;
				}
				
				label_flag = 1;
			}
			
			datrb = (*found_dir).sub_func_type;
			
			free(found_dir);
		}
		else
		{
			char *linecpy = NULL; /* Copy of the row to avoid damaging its content */
			char *linecpy_tkn; /* Temporary pointer that can be promoted to allow dynamic allocation to be released */
			
			found_instr = find_instruction_by_name(token_buffer);
			if (found_instr == NULL)
			{
				printf("first_pass -> line %d - unknown instruction name: %s\n", line_number, token_buffer);
				success = 0;
				free(data_array);
				continue;
			}
			
			linecpy = (char *)malloc(strlen(line_buffer) + 1);
			if(linecpy == NULL)
			{
				printf("first_pass -> error allocating memory for linecpy\n");
				success = 0;
				free(found_instr);
				free(data_array);
				continue;
			}
			
			strcpy(linecpy, line_buffer);
			linecpy_tkn = linecpy + index;
			
			if (!validate_instr_sentence(token_buffer, linecpy_tkn, line_number, &data_array, &array_len, found_instr, operand_label))
			{
				success = 0;
				free(linecpy);
				free(found_instr);
				free(data_array);
				continue;
			}
			
			catrb = found_instr -> sub_func_type;
			
			free(linecpy);
		}
		
		/* Line writing stage */
		
		if ((found_instr != NULL) && success)
		{
			CodeRow *crow = NULL; /* Temporary data row for insertion */
			int i;
			int operand_counter = 0; /* Index tracking outgoing register from the array */
			
			crow = create_code_row(IC);
			if (crow == NULL)
			{
				printf("first_pass -> error allocating memory for instruction row\n");
				success = 0;
				free(found_instr);
				free(data_array);
				continue;
			}
			
			for (i = 0; i < array_len; i++)
			{
				if (found_instr -> func_type == J_TYPE)
				{
					crow -> adrs = data_array[i];
					crow -> reg = 1;
					continue;
				}
				
				if ((found_instr -> sub_func_type == COPY) && (i == (RD_OPERAND_LOC - 1)))
				{
					crow -> rd = data_array[i];
					continue;
				}
				
				if ((found_instr -> func_type == I_TYPE) && (found_instr -> sub_func_type != CONDITIONAL_BRANCH) && (i == (IMMED_OPERAND_LOC - 1)))
				{
					crow -> immed = data_array[i];
					continue;
				}
				
				if (operand_counter == RS) crow -> rs = data_array[i];
				if (operand_counter == RT) crow -> rt = data_array[i];
				if (operand_counter == RD) crow -> rd = data_array[i];
				
				operand_counter++;
			}
			
			crow -> opcode = found_instr -> opcode;
			crow -> func = found_instr -> func;
			
			if (strlen(operand_label) != 0)
			{
				crow -> label_name = (char *)malloc(sizeof(char) * (strlen(operand_label) + 1));
				if (crow -> label_name == NULL)
				{
					printf("first_pass -> error allocating memory for operand label\n");
					success = 0;
					free(crow);
					free(found_instr);
					free(data_array);
					continue;
				}
				
				strcpy(crow -> label_name, operand_label);
				(found_instr -> sub_func_type == CONDITIONAL_BRANCH) ? ((crow -> immed) = line_number) : ((crow -> adrs) = line_number);
			}
			crow -> func_type = found_instr -> func_type;
			crow -> sub_func_type = catrb;
			
			free(found_instr);
			append_code_row(code_image, crow);
			
			IC = IC + WORD;
		}
		
		if (label_flag && success)
		{
			SymbolRow *symbol = NULL; /* Temporary symbol row for insertion */
			
			if (((find_symbol_by_name(*symbol_table, label_name) != NULL) && (datrb != ENTRY)) || ((find_symbol_by_name(entry_table, label_name) != NULL) && (datrb == ENTRY)))
			{
				if ((find_symbol_by_name(*symbol_table, label_name) -> attributes != EXTERNAL) && (datrb != ENTRY))
				{
					(datrb == EXTERNAL) ? printf("first_pass -> line %d - External label defined within the file: %s\n", line_number, label_name) : printf("first_pass -> line %d - duplicate label name: %s\n", line_number, label_name);
					success = 0;
				}
				else if ((datrb == EXTERNAL) || (find_symbol_by_name(entry_table, label_name) != NULL))
				{
					printf("first_pass -> line %d - Warning: duplicate declaration on a label: %s\n", line_number, label_name);
				}
				
				free(data_array);
				continue;
			}
			symbol = create_symbol_row(label_name);
			if (symbol == NULL)
			{
				printf("first_pass -> error allocating memory for symbol\n");
				success = 0;
				free(data_array);
				continue;
			}
			
			((datrb == INT_DATA) || (datrb == STR_DATA)) ? (symbol -> value = DC) : (symbol -> value = IC) ;
			symbol -> attributes = datrb;
			if (datrb == EXTERNAL)
			{
				symbol -> extern_flag = 1;
				symbol -> value = 0;
			}
			if (datrb == ENTRY)
			{
				symbol -> entry_flag = 1;
				symbol -> value = line_number;
			}
			
			if (catrb != SUB_FUNC_TYPE_NONE) symbol -> attributes = catrb;
			
			(datrb == ENTRY) ? append_symbol_row(&entry_table, symbol) : append_symbol_row(symbol_table, symbol);
		}
		
		if ((datrb == INT_DATA) && success)
		{
			int i;
			
			for (i=0; i < (array_len); i++) 
			{
				DataRow *drow = NULL; /* Temporary data row for insertion */
				
				drow = create_data_row(DC);
				if (drow == NULL)
				{
					printf("first_pass -> error allocating memory for data row\n");
					success = 0;
					free(data_array);
					continue;
				}
				drow -> value = data_array[i];
				drow -> size_type =  data_size;
				drow -> sub_func_type = datrb;
				
				append_data_row(data_image, drow);
				
				DC = DC + data_size;
			}
		}
		
		if ((datrb == STR_DATA) && success)
		{
			int i;
			
			for (i=0; i < (array_len); i++) 
			{
				DataRow *drow = NULL; /* Temporary data row for insertion */
				
				drow = create_data_row(DC);
				if (drow == NULL)
				{
					printf("first_pass -> error allocating memory for data row\n");
					success = 0;
					free(data_array);
					continue;
				}
				drow -> value = data_array[i];
				drow -> size_type =  data_size;
				drow -> sub_func_type = datrb;
				
				append_data_row(data_image, drow);
				
				DC = DC + data_size;
			}
			
			if (success)
			{
				DataRow *drow = NULL; /* Temporary data row for insertion */
				
				drow = create_data_row(DC);
				if (drow == NULL)
				{
					printf("first_pass -> error allocating memory for data row\n");
					success = 0;
					free(data_array);
					continue;
				}
				drow -> value = 0;
				drow -> size_type =  data_size;
				drow -> sub_func_type = datrb;
				
				append_data_row(data_image, drow);
				
				DC = DC + data_size;
			}
		}
		
		free(data_array);
	}
	
	fclose(am_file);
	
	if ((!add_entry_flag(entry_table, *symbol_table, label_name, &line_number)) && success)
	{
		printf("first_pass -> line %d - Entry label undefined within the file: %s\n", line_number, label_name);
		success = 0;
	}
	
	free_symbol_table(entry_table);
	
	return success;
}

int validate_and_check_for_label(char *line_buffer, int *index, char *token_buffer, int *token_len, char *label_name, MacroNode **macros_list, int line_number, int *label_flag)
{
	char comment_token[MAX_LINE_SIZE + 1]; /* Extracted token in current line a comment at the end of the line (+1 for null terminator) */
	
	if (token_buffer[*token_len - 1] == ':') /* -1 for colon */
	{
		
		token_buffer[*token_len - 1] = '\0';
		strcpy(label_name, token_buffer);
		
		if (!validate_label_name(token_buffer))
		{
			printf("first_pass -> line %d - invalid label name: %s \n", line_number, token_buffer);
			return 0;
		}
		
		if (find_macro_by_name(*macros_list, token_buffer) != NULL)
		{
			printf("first_pass -> line %d - label name can not be a macro name: %s\n", line_number, token_buffer);
			return 0;
		}
		
		get_next_token(line_buffer, *index, comment_token);
		if ((is_empty(line_buffer, *index)) || (comment_token[0] == ';'))
		{
			printf("first_pass -> line %d - missing arguments in the statement\n", line_number);
			return 0;
		}
		
		*label_flag = 1;
		
		*index = get_next_token(line_buffer, *index, token_buffer);
		*token_len = strlen(token_buffer);
	}
	
	return 1;
}

int validate_label_name(char *label_name)
{
	int i;
	int label_len = strlen(label_name);
	
	if ((label_len == 0) || (label_len > MAX_LABEL_SIZE)) return 0;
	
	if (!isalpha(label_name[0])) return 0; /* first character in label must be a letter */
	
	for (i = 1; i < label_len; i++)
	{
		if (!(isalpha(label_name[i])) && !(isdigit(label_name[i]))) return 0;
	}
	
	if (!is_reserved_word(label_name)) return 0;
	
	return 1;
}

int validate_intdata_sentence(char *token_buffer, char *line_buffer, int line_number, int **datai_array, int *dc)
{
	char *next_token = NULL; /* Original extracted token in current line */
	int pwr; /* Power to calculate maximum size of a number */
	int num_size; /* Selected length of a number */
	
	if (!validate_no_consecutive_commas(line_buffer))
	{
		printf("validate_intdata_sentence -> line %d - More commas than required in statement\n", line_number);
		free(*datai_array);
		*datai_array = NULL;
		return 0;
	}
	
	*dc = 0; /* Data counter */
	if (strcmp(token_buffer, ".db") == 0)
	{
		pwr = BITS_IN_BYTE - 1;
		num_size = STR_BYTE_SIZE;
	}
	
	if (strcmp(token_buffer, ".dh") == 0)
	{
		pwr = (H_WORD * BITS_IN_BYTE) - 1;
		num_size = STR_H_WORD_SIZE;
	}
	
	if (strcmp(token_buffer, ".dw") == 0)
	{
		pwr = (WORD * BITS_IN_BYTE) - 1;
		num_size = STR_WORD_SIZE;
	}
	
	next_token = strtok(line_buffer, ",");
	*datai_array = (int *)malloc(sizeof(int));
	if (*datai_array == NULL)
	{
		printf("validate_intdata_sentence -> error allocating memory for data array\n");
		return 0;
	}
	
	while (next_token != '\0')
	{
		int num; /* The finel number to add to the data image */
		char comment_token[MAX_LINE_SIZE + 1]; /* Extracted token in current line a comment at the end of the line (+1 for null terminator) */
		char num_token[MAX_LINE_SIZE + 1]; /* Extracted token in current line without whitspace notes (+1 for null terminator) */
		int index; /* The location in the line's characters array that the current word ends with a whitespace note */
		char max_num [STR_WORD_SIZE + 1]; /* Maximum number size in the two's complement method on byte data size (+1 for null terminator) */
		char *num_ptr = num_token; /* Pointer to the extracted token to handle negatives and leading zeros */
		int *temp_array = NULL; /* Temporary array for reallocation */
		
		index = get_next_token(next_token, 0, num_token);
		get_next_token(next_token, index, comment_token);
		
		if ((*dc == 0) && ((index == -1) || (num_token[0] == ';')))
		{
			printf("validate_intdata_sentence -> line %d - Missing arguments in the statement\n", line_number);
			free(*datai_array);
			*datai_array = NULL;
			return 0;
		}
		
		if ((*dc > 0) && ((index == -1) || (num_token[0] == ';')  || (comment_token[0] == ',')))
		{
			printf("validate_intdata_sentence -> line %d - More commas than required in statement\n", line_number);
			free(*datai_array);
			*datai_array = NULL;
			return 0;
		}
		
		if ((!(is_empty(next_token, index))) && !(comment_token[0] == ';'))
		{
			printf("validate_intdata_sentence -> line %d - Missing comma in statement\n", line_number);
			free(*datai_array);
			*datai_array = NULL;
			return 0;
		}
		
		if (!isdigits(num_token))
		{
			printf("validate_intdata_sentence -> line %d - Invalid argument: '%s' not a number\n", line_number, num_token);
			free(*datai_array);
			*datai_array = NULL;
			return 0;
		}
		
		if (num_token[0] == '-')
		{
			sprintf(max_num, "%.0f", pow(BIN_BASE, pwr));
			num_ptr++;
		}
		else
		{
			sprintf(max_num, "%.0f", pow(BIN_BASE, pwr) - 1);
		}
		
		while (num_ptr[0] == '0') num_ptr++;
		
		if (strlen(num_ptr) > num_size) 
		{
			printf("validate_intdata_sentence -> line %d - Invalid argument: not match the directive type size: %s\n", line_number, num_ptr);
			free(*datai_array);
			*datai_array = NULL;
			return 0;
		}
		
		if ((strcmp(num_ptr, max_num) > 0) && (strlen(num_ptr) == num_size))
		{
			printf("validate_intdata_sentence -> line %d - Invalid argument: not match the directive type size: %s\n", line_number, num_ptr);
			free(*datai_array);
			*datai_array = NULL;
			return 0;
		}
		
		if (!(num_token[0] == ';'))
		{
			num = atoi(num_token);
			(*datai_array)[(*dc)] = num;
			
			(*dc)++;
			temp_array = (int *)realloc(*datai_array, (((*dc) + 1) * sizeof(int)));
			if (temp_array == NULL)
			{
				printf("validate_intdata_sentence -> error allocating memory for data array\n");
				free(*datai_array);
				*datai_array = NULL;
				return 0;
			}
			*datai_array = temp_array;
		}
		
		next_token = strtok(NULL, ",");
	}
	
	if (*dc == 0)
	{
		printf("validate_intdata_sentence -> line %d - Missing arguments in the statement\n", line_number);
		free(*datai_array);
		*datai_array = NULL;
		return 0;
	}
	
	return 1;
}

int validate_instr_sentence(char *token_buffer, char *line_buffer, int line_number, int **operand_array, int *array_len, Instruction *found_instr, char *operand_label)
{
	char comment_token[MAX_LINE_SIZE + 1]; /* Extracted token in current line a comment at the end of the line (+1 for null terminator) */
	char operand_token[MAX_LINE_SIZE + 1]; /* Extracted token in current line without whitspace notes (+1 for null terminator) */
	int index; /* The location in the line's characters array that the current word ends with a whitespace note */
	char *next_token = NULL; /* Original extracted token in current line */
	
	int operand_counter = 0; /* Index tracking of incoming elements into an array */
	
	if (!validate_no_consecutive_commas(line_buffer))
	{
		printf("validate_intdata_sentence -> line %d - More commas than required in statement\n", line_number);
		return 0;
	}
	
	(*array_len) = 0;
	next_token = strtok(line_buffer, ",");
	
	if (next_token != NULL)
	{
		index = get_next_token(next_token, 0, operand_token);
		get_next_token(next_token, index, comment_token);
	}
	
	*operand_array = (int *)malloc(sizeof(int));
	if (*operand_array == NULL)
	{
		printf("validate_instr_sentence -> error allocating memory for operand array\n");
		return 0;
	}
	
	while ((operand_counter < found_instr -> args) && (next_token != '\0') && (index != -1) && (operand_token[0] != ';'))
	{
		int num; /* The finel number operand to add to the operand array */
		int *temp_array = NULL; /* Temporary array for reallocation */
		char *num_ptr = operand_token; /* Pointer to the extracted token to handle negatives and leading zeros or $ */
		
		char max_num [STR_WORD_SIZE + 1]; /* Maximum number size in the two's complement method on byte data size (+1 for null terminator) */
		
		if (((found_instr -> sub_func_type == CONDITIONAL_BRANCH) && (operand_counter == (found_instr -> args - 1))) || ((found_instr -> func_type == J_TYPE) && !((strcmp(token_buffer, "jmp") == 0) && (operand_token[0] == '$'))))
		{
			if (!validate_label_name(operand_token))
			{
				printf("validate_instr_sentence -> line %d - invalid operand label name: %s \n", line_number, operand_token);
				free(*operand_array);
				*operand_array = NULL;
				return 0;
			}
			
			strcpy(operand_label, operand_token);
			operand_counter++;
			
			next_token = strtok(NULL, ",");
			if (next_token != NULL)
			{
				index = get_next_token(next_token, 0, operand_token);
				get_next_token(next_token, index, comment_token);
			}
			continue;
		}
		
		if ((found_instr -> func_type == I_TYPE) && (found_instr -> sub_func_type != CONDITIONAL_BRANCH) && (operand_counter == (IMMED_OPERAND_LOC - 1)))
		{
			int pwr; /* Power to calculate maximum size of a number */
			int num_size; /* Selected length of a number */
			
			if (num_ptr[0] == '$')
			{
				printf("validate_instr_sentence -> line %d - invalid operand - immed function: %s \n", line_number, operand_token);
				free(*operand_array);
				*operand_array = NULL;
				return 0;
			}
			
			pwr = (H_WORD * BITS_IN_BYTE) - 1;
			num_size = STR_H_WORD_SIZE;
			
			if (operand_token[0] == '-')
			{
				sprintf(max_num, "%.0f", pow(BIN_BASE, pwr));
				num_ptr++;
			}
			else
			{
				sprintf(max_num, "%.0f", pow(BIN_BASE, pwr) - 1);
			}
			
			while (num_ptr[0] == '0') num_ptr++;
			
			if (strlen(num_ptr) > num_size) 
			{
				printf("validate_instr_sentence -> line %d - Invalid argument: not match the function operand type size: %s\n", line_number, num_ptr);
				free(*operand_array);
				*operand_array = NULL;
				return 0;
			}
			
			if ((strcmp(num_ptr, max_num) > 0) && (strlen(num_ptr) == num_size))
			{
				printf("validate_instr_sentence -> line %d - Invalid argument: not match the function operand type size: %s\n", line_number, num_ptr);
				free(*operand_array);
				*operand_array = NULL;
				return 0;
			}
			
			num = atoi(operand_token);
			(*operand_array)[(*array_len)] = num;
			operand_counter++;
			(*array_len)++;
			
			next_token = strtok(NULL, ",");
			if (next_token != NULL)
			{
				index = get_next_token(next_token, 0, operand_token);
				get_next_token(next_token, index, comment_token);
				
				temp_array = (int *)realloc(*operand_array, (((*array_len) + 1) * sizeof(int)));
				if (temp_array == NULL)
				{
					printf("validate_instr_sentence -> error allocating memory for data array\n");
					free(*operand_array);
					*operand_array = NULL;
					return 0;
				}
				*operand_array = temp_array;
			}
			continue;
		}
		
		if (num_ptr[0] != '$')
		{
			printf("validate_instr_sentence -> line %d -  Invalid argument: invalid register name: %s \n", line_number, operand_token);
			free(*operand_array);
			*operand_array = NULL;
			return 0;
		}
		
		num_ptr++;
		sprintf(max_num, "%d", (REGISTER_AMOUNT - 1));
		
		if (strlen(num_ptr) > REGISTER_LEN) 
		{
			printf("validate_instr_sentence -> line %d - Invalid argument: not match the function operand type size: %s\n", line_number, operand_token);
			free(*operand_array);
			*operand_array = NULL;
			return 0;
		}
		
		if ((strcmp(num_ptr, max_num) > 0) && (strlen(num_ptr) == REGISTER_LEN))
		{
			printf("validate_instr_sentence -> line %d - Invalid argument: not match the function operand type size: %s\n", line_number, operand_token);
			free(*operand_array);
			*operand_array = NULL;
			return 0;
		}
		
		num = atoi(num_ptr);
		
		(*operand_array)[(*array_len)] = num;
		operand_counter++;
		(*array_len)++;
		
		next_token = strtok(NULL, ",");
		if (next_token != NULL)
		{
			index = get_next_token(next_token, 0, operand_token);
			get_next_token(next_token, index, comment_token);
			
			temp_array = (int *)realloc(*operand_array, (((*array_len) + 1) * sizeof(int)));
			if (temp_array == NULL)
			{
				printf("validate_instr_sentence -> error allocating memory for data array\n");
				free(*operand_array);
				*operand_array = NULL;
				return 0;
			}
			*operand_array = temp_array;
			continue;
		}
	}
	
	if ((operand_counter) < (found_instr -> args))
	{
		printf("validate_instr_sentence -> line %d - Missing operands in function\n", line_number);
		free(*operand_array);
		*operand_array = NULL;
		return 0;
	}
	
	if ((!(is_empty(next_token, 0)) || !((is_empty(comment_token, 0)) || (comment_token[0] == ';'))) && !(((found_instr -> args) == 0) && (operand_counter == 0)))
	{
		printf("validate_instr_sentence -> line %d - To many operand in the statement\n", line_number);
		free(*operand_array);
		*operand_array = NULL;
		return 0;
	}
	
	return 1;
}