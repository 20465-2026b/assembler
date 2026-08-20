#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "assembler.h"
#include "files.h"
#include "preprocessor.h"
#include "macros_list.h"
#include "firstpass.h"
#include "data_struct.h"

#define MIN_ARGC 2

int main(int argc, char *argv[])
{
	int success = 1; /* Status flag for success or error. */
	int i;
	
	if (argc < MIN_ARGC)
	{
		printf("error: no input files");
		return 1;
	}
	
	for (i = 1; i < argc; i++)
	{
		if (!assemble_file(argv[i]))
		{
			success = 0;
		}
	}
	
	return success ? 0 : 1;
}

int assemble_file(char *file_name)
{
	char *base_name = NULL; /* File name without .as extension */
	char *src_file_name = NULL; /* File name with .as extension */
	char *am_file_name = NULL; /* File name with .am extension */
	char *ob_file_name = NULL; /* File name with .am extension */
	char *ext_file_name = NULL; /* File name with .am extension */
	char *ent_file_name = NULL; /* File name with .am extension */
	MacroNode *macros_list = NULL; /* Linked list of macros */
	DataRow *data_image = NULL; /* Linked list of data row */
	CodeRow *code_image = NULL; /* Linked list of code row */
	SymbolRow *symbol_table = NULL; /* Linked line of symbol row */
	SymbolRow *external_label_usage = NULL; /* Linked line of symbol row for external label usage*/
	
	int success = 1; /* Status flag for success or error. */
	
	printf("assemble_file -> start work on file %s\n", file_name);
	base_name = extract_base_name(file_name);
	if (base_name == NULL) success = 0;

	if (success)
	{
		src_file_name = create_file_name(base_name, "as");
		am_file_name = create_file_name(base_name, "am");
		if (src_file_name == NULL || am_file_name == NULL) success = 0;
	}

	if (success)
	{
		if (!preprocess(src_file_name, am_file_name, &macros_list)) success = 0;
	}
	
	if (success)
	{
		printf("assemble_file -> start work on file %s\n", am_file_name);
		if (!first_pass(src_file_name, am_file_name, &macros_list, &data_image, &code_image, &symbol_table)) success = 0;
	}
	
	if (success)
	{
		int line_number;
		char label_name [81];
		
		if (code_image != NULL)
		{
			int IC = (code_image -> mem_line) + WORD;
			fix_symbol_mem_line(symbol_table, IC);
			fix_data_mem_line(data_image, IC);
		}
		
		success = resolve_label(code_image, symbol_table, &external_label_usage, label_name, &line_number);
		if (success == 0)
		{
			printf("??? -> line %d - Undefined label or illegal use of external label: %s\n", line_number, label_name);
		}
		if (success == -1) success = 0;
		
	}
	
	printf("\n");
	print_code_table(code_image);
	print_data_table(data_image);
	print_symbol_table(symbol_table);
	printf("\nexternal label usage:  ");
	print_symbol_table(external_label_usage);
	printf("\n");
	
	if (success)
	{
		ob_file_name = create_file_name(base_name, "ob");
		ext_file_name = create_file_name(base_name, "ext");
		ent_file_name = create_file_name(base_name, "ent");
		if(!output_writer(&data_image, &code_image, &symbol_table, &external_label_usage, ob_file_name, ent_file_name, ext_file_name)) success = 0;
	}
	
	free(base_name);
	free(src_file_name);
	free(am_file_name);
	free(ob_file_name);
	free_macros_list(macros_list);
	free_data_image(data_image);
	free_code_image(code_image);
	free_symbol_table(symbol_table);
	free_symbol_table(external_label_usage);
	printf("assemble_file -> finish %s. success: %d\n", file_name, success);
	return success;
}
