#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "data_struct.h"
#include "parser.h"
#include "string_utils.h"
#include "output_writer.h"

#define ADDRESS_SIZE 25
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

int resolve_label(CodeRow *code_image, SymbolRow *symbol_table, SymbolRow **external_label_usage)
{
	SymbolRow *symbol = NULL;
	
	if (code_image == NULL) return 1;
	
	if ((code_image -> label_name) != NULL)
	{
		symbol = find_symbol_by_name(symbol_table, code_image -> label_name);
		if (symbol == NULL)
		{
			if ((code_image -> sub_func_type) == CONDITIONAL_BRANCH)
				printf("resolve_label -> line %d - Undefined label: %s\n", (code_image -> immed), (code_image -> label_name));
			else
				printf("resolve_label -> line %d - Undefined label: %s\n", (code_image -> adrs), (code_image -> label_name));
			return 0;
		}
		
		if ((code_image -> sub_func_type) == CONDITIONAL_BRANCH)
		{
			int diff = 0; /* The branch difference address */
			
			if ((symbol -> extern_flag) == 1)
			{
				printf("resolve_label -> line %d - Illegal use of external label: %s\n", (code_image -> immed), (code_image -> label_name));
				return 0;
			}
			
			diff = (symbol -> value) - (code_image -> mem_line);
			
			if ((diff < -(1 << ((H_WORD * BITS_IN_BYTE) - 1))) || (diff > ((1 << ((H_WORD * BITS_IN_BYTE) - 1)) - 1)))
			{
				printf("resolve_label -> line %d - branch difference out of bounds for label: %s\n", (code_image -> immed), (code_image -> label_name));
				return 0;
			}
			
			(code_image -> immed) = diff;
			return resolve_label(code_image -> prev_row, symbol_table, external_label_usage);
		}
		
		if ((symbol -> extern_flag) == 1)
		{
			SymbolRow *extern_symbol = NULL;
			extern_symbol = create_symbol_row(symbol -> symbol_name);
			if (extern_symbol == NULL)
			{
				printf("first_pass -> error allocating memory for symbol\n");
				return 0;
			}
			
			(extern_symbol -> value) = (code_image -> mem_line);
			(extern_symbol -> attributes) = (symbol -> attributes);
			(extern_symbol -> entry_flag) = (symbol -> entry_flag);
			(extern_symbol -> extern_flag) = (symbol -> extern_flag);
			
			append_symbol_row(external_label_usage, extern_symbol);
		}
		else
		{
			if (((symbol -> value) < 0) || ((symbol -> value) > (pow(BIN_BASE, ADDRESS_SIZE))))
			{
				printf("resolve_label -> line %d - branch difference out of bounds for label: %s\n", (code_image -> adrs), (code_image -> label_name));
				return 0;
			}
		}
		(code_image -> adrs) = (symbol -> value);
	}
	
	return resolve_label(code_image -> prev_row, symbol_table, external_label_usage);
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