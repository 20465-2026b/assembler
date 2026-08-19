#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_struct.h"
#include "parser.h"
#include "string_utils.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

void free_code_image(CodeRow *code_image)
{
	if (code_image == NULL) return;
	
	free(code_image -> label_name);
	
	free_code_image(code_image -> prev_row);
	
	free(code_image);
}

CodeRow *create_code_row(int mem_line)
{
	CodeRow *code_row = (CodeRow *)malloc(sizeof(CodeRow));
	if (code_row == NULL) return NULL;
	
	code_row -> mem_line = mem_line;
	code_row -> opcode = 0;
	code_row -> rs = 0;
	code_row -> rt = 0;
	code_row -> rd = 0;
	code_row -> func = 0;
	code_row -> immed = 0;
	code_row -> reg = 0;
	code_row -> adrs = 0;
	code_row -> label_name = NULL;
	code_row -> func_type = FUNC_TYPE_NONE;
	code_row -> sub_func_type = SUB_FUNC_TYPE_NONE;
	code_row -> prev_row = NULL;
	return code_row;
}

void append_code_row(CodeRow **code_image, CodeRow *row)
{
	row-> prev_row = *code_image;
	*code_image = row;
}

void free_data_image(DataRow *data_image)
{
	if (data_image == NULL) return;
	
	free_data_image(data_image -> prev_row);
	
	free(data_image);
}

int resolve_label(CodeRow *code_image, SymbolRow *symbol_table, SymbolRow **external_label_usage, char *label_name, int *line_number)
{
	SymbolRow *symbol = NULL;
	
	if (code_image == NULL) return 1;
	
	if ((code_image -> label_name) != NULL)
	{
		symbol = find_symbol_by_name(symbol_table, code_image -> label_name);
		if (symbol == NULL)
		{
			strcpy(label_name, (code_image -> label_name));
			((code_image -> sub_func_type) == CONDITIONAL_BRANCH) ? ((*line_number) = (code_image -> immed)) : ((*line_number) = (code_image -> adrs));
			return 0;
		}
		
		if ((code_image -> sub_func_type) == CONDITIONAL_BRANCH)
		{
			if ((symbol -> extern_flag) == 1)
			{
				strcpy(label_name, (code_image -> label_name));
				(*line_number) = (code_image -> immed);
				return 0;
			}
			
			(code_image -> immed) = (symbol -> value) - (code_image -> mem_line);
			return resolve_label(code_image -> prev_row, symbol_table, external_label_usage, label_name, line_number);
		}
		
		if ((symbol -> extern_flag) == 1)
		{
			SymbolRow *extern_symbol = NULL;
			extern_symbol = create_symbol_row(symbol -> symbol_name);
			if (extern_symbol == NULL)
			{
				printf("first_pass -> error allocating memory for symbol\n");
				return -1;
			}
			
			(extern_symbol -> value) = (code_image -> mem_line);
			(extern_symbol -> attributes) = (symbol -> attributes);
			(extern_symbol -> entry_flag) = (symbol -> entry_flag);
			(extern_symbol -> extern_flag) = (symbol -> extern_flag);
			
			append_symbol_row(external_label_usage, extern_symbol);
		}
		
		(code_image -> adrs) = (symbol -> value);
	}
	
	return resolve_label(code_image -> prev_row, symbol_table, external_label_usage, label_name, line_number);
}

DataRow *create_data_row(int mem_line)
{
	DataRow *data_row = (DataRow *)malloc(sizeof(DataRow));
	if (data_row == NULL) return NULL;
	
	data_row -> mem_line = mem_line;
	data_row -> value = 0;
	data_row -> size_type =  0;
	data_row -> sub_func_type = SUB_FUNC_TYPE_NONE;
	data_row -> prev_row = NULL;
	return data_row;
}

void append_data_row(DataRow **data_image, DataRow *row)
{
	row-> prev_row = *data_image;
	*data_image = row;
}

void free_symbol_table(SymbolRow *symbol_table)
{
	if (symbol_table == NULL) return;
	
	free(symbol_table -> symbol_name);
	
	free_symbol_table(symbol_table -> next_row);
	
	free(symbol_table);
}

SymbolRow *create_symbol_row(char *symbol_name)
{
	SymbolRow *symbol_row = (SymbolRow *)malloc(sizeof(SymbolRow));
	if (symbol_row == NULL) return NULL;
	
	symbol_row -> symbol_name = copy_string(symbol_name);
	if (symbol_row -> symbol_name == NULL)
	{
		printf("create_symbol_row -> error allocating memory\n");
		free(symbol_row);
		return NULL;
	}
	symbol_row -> value = 0;
	symbol_row -> attributes = SUB_FUNC_TYPE_NONE;
	symbol_row -> entry_flag = 0;
	symbol_row -> extern_flag = 0;
	symbol_row -> next_row = NULL;
	return symbol_row;
}

void append_symbol_row(SymbolRow **symbol_table, SymbolRow *row)
{
	row-> next_row = *symbol_table;
	*symbol_table = row;
}

SymbolRow *find_symbol_by_name(SymbolRow *symbol_table, char *name)
{
	if (symbol_table == NULL) return NULL;
	if (strcmp(symbol_table->symbol_name, name) == 0) return symbol_table;
	return find_symbol_by_name(symbol_table -> next_row, name);
}

void fix_data_mem_line(DataRow *data_image, int IC)
{
	if (data_image == NULL) return;
	
	data_image -> mem_line = (data_image -> mem_line) + IC;
	
	fix_data_mem_line(data_image -> prev_row, IC);
}

void fix_symbol_mem_line(SymbolRow *symbol_table, int IC)
{ 
	if (symbol_table == NULL) return;
	
	if ((symbol_table -> attributes == INT_DATA) || (symbol_table -> attributes == STR_DATA))
		symbol_table -> value = (symbol_table -> value) + IC;
	
	fix_symbol_mem_line(symbol_table -> next_row, IC);
}

int add_entry_flag(SymbolRow *entry_table, SymbolRow *symbol_table, char *label_name, int *line_number)
{ 
	if (entry_table == NULL) return 1;
	
	if (find_symbol_by_name(symbol_table, entry_table -> symbol_name)  != NULL)
	{
		find_symbol_by_name(symbol_table, entry_table -> symbol_name) -> entry_flag = 1;
	}
	else
	{
		strcpy(label_name, entry_table -> symbol_name);
		*line_number = entry_table -> value;
		return 0;
	}
	
	return add_entry_flag(entry_table -> next_row, symbol_table, label_name, line_number);
}

/* Print functions */

int get_int_len(int value)
{
	int len = 1;
	if (value < 0)
	{
		len++;
		value = -value;
	}
	while (value > 9)
	{
		len++;
		value /= 10;
	}
	return len;
}

void print_dynamic_separator(int num_cols, int widths[])
{
	int i, j;
	for (i = 0; i < num_cols; i++)
	{
		printf("+");
		for (j = 0; j < widths[i] + 2; j++)
		{
			printf("-");
		}
	}
	printf("+\n");
}

void print_code_table(CodeRow *head)
{
	int w[11] = {3, 4, 2, 2, 2, 4, 5, 3, 4, 5, 7};
	CodeRow *current = head;

	if (head == NULL)
	{
		printf("Code Image is empty.\n");
		return;
	}

	while (current != NULL)
	{
		w[0] = MAX(w[0], get_int_len(current->mem_line));
		w[1] = MAX(w[1], get_int_len(current->opcode));
		w[2] = MAX(w[2], get_int_len(current->rs));
		w[3] = MAX(w[3], get_int_len(current->rt));
		w[4] = MAX(w[4], get_int_len(current->rd));
		w[5] = MAX(w[5], get_int_len(current->func));
		w[6] = MAX(w[6], get_int_len(current->immed));
		w[7] = MAX(w[7], get_int_len(current->reg));
		w[8] = MAX(w[8], get_int_len(current->adrs));
		w[9] = MAX(w[9], get_int_len(current->func_type));
		w[10] = MAX(w[10], get_int_len(current->sub_func_type));
		current = current->prev_row;
	}

	printf("\n--- Code Image Table ---\n");
	print_dynamic_separator(11, w);
	
	printf("| %-*s | %-*s | %-*s | %-*s | %-*s | %-*s | %-*s | %-*s | %-*s | %-*s | %-*s |\n",
		   w[0], "Mem", w[1], "Opcd", w[2], "RS", w[3], "RT", w[4], "RD",
		   w[5], "Func", w[6], "Immed", w[7], "Reg", w[8], "Adrs", w[9], "FType", w[10], "SubType");
	
	print_dynamic_separator(11, w);

	current = head;
	while (current != NULL)
	{
		printf("| %-*d | %-*d | %-*d | %-*d | %-*d | %-*d | %-*d | %-*d | %-*d | %-*d | %-*d |\n",
			   w[0], current->mem_line, w[1], current->opcode, w[2], current->rs, 
			   w[3], current->rt, w[4], current->rd, w[5], current->func, 
			   w[6], current->immed, w[7], current->reg, w[8], current->adrs, 
			   w[9], current->func_type, w[10], current->sub_func_type);
		current = current->prev_row;
	}
	print_dynamic_separator(11, w);
}

void print_data_table(DataRow *head)
{
	int w[4] = {3, 5, 4, 7};
	DataRow *current = head;

	if (head == NULL)
	{
		printf("Data Image is empty.\n");
		return;
	}

	while (current != NULL)
	{
		w[0] = MAX(w[0], get_int_len(current->mem_line));
		w[1] = MAX(w[1], get_int_len(current->value));
		w[2] = MAX(w[2], get_int_len(current->size_type));
		w[3] = MAX(w[3], get_int_len(current->sub_func_type));
		current = current->prev_row;
	}

	printf("\n--- Data Image Table ---\n");
	print_dynamic_separator(4, w);
	
	printf("| %-*s | %-*s | %-*s | %-*s |\n", w[0], "Mem", w[1], "Value", w[2], "Size", w[3], "SubType");
	
	print_dynamic_separator(4, w);

	current = head;
	while (current != NULL)
	{
		printf("| %-*d | %-*d | %-*d | %-*d |\n",
			   w[0], current->mem_line, w[1], current->value, 
			   w[2], current->size_type, w[3], current->sub_func_type);
		current = current->prev_row;
	}
	print_dynamic_separator(4, w);
}

void print_symbol_table(SymbolRow *head)
{
	int w[5] = {11, 5, 4, 5, 6};
	SymbolRow *current = head;
	int len;
	char *name;

	if (head == NULL)
	{
		printf("Symbol Table is empty.\n");
		return;
	}

	while (current != NULL)
	{
		if (current->symbol_name != NULL)
		{
			len = strlen(current->symbol_name);
			w[0] = MAX(w[0], len);
		}
		w[1] = MAX(w[1], get_int_len(current->value));
		w[2] = MAX(w[2], get_int_len(current->attributes));
		w[3] = MAX(w[3], get_int_len(current->entry_flag));
		w[4] = MAX(w[4], get_int_len(current->extern_flag));
		
		current = current->next_row;
	}

	printf("\n--- Symbol Table ---\n");
	print_dynamic_separator(5, w);
	
	printf("| %-*s | %-*s | %-*s | %-*s | %-*s |\n", w[0], "Symbol Name", w[1], "Value", w[2], "Attr", w[3], "Entry", w[4], "Extern");
	
	print_dynamic_separator(5, w);

	current = head;
	while (current != NULL)
	{
		name = (current->symbol_name != NULL) ? current->symbol_name : "(null)";
		
		printf("| %-*s | %-*d | %-*d | %-*d | %-*d |\n",
			   w[0], name, w[1], current->value, w[2], current->attributes, 
			   w[3], current->entry_flag, w[4], current->extern_flag);
		current = current->next_row;
	}
	print_dynamic_separator(5, w);
}