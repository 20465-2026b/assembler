#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include "output_writer.h"
#include "files.h"

int output_writer(DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table, SymbolRow **external_label_usage, char *ob_file, char *ent_file, char *ext_file)
{
	CodeRow *current_crow = NULL; /* Pointer used to iterate backward through the linked list of code rows */
	DataRow *current_drow = NULL; /* Pointer used to iterate backward through the linked list of data rows */
	SymbolRow *current_symbol = NULL; /* Pointer used to traverse the symbol tables for generating .ent and .ext files */
	BinRow *bin_image = NULL; /* Head pointer of the newly constructed binary output linked list */
	BinRow *bin_row = NULL; /* Pointer to a single binary output node during creation and traversal */
	FILE *dest_file = NULL; /* The object file after writung */
	char line_append[WORD * BITS_IN_BYTE]; /* Character buffer used to format and stage lines before writing them to the destination file */
	int IC = INIT_IC_VAL; /* Inital instruction memory line value */
	int ICF = 0; /* Final memory address reached by instructions in memory */
	int DCF = 0; /* Final memory address reached by data entries in memory */
	int PICF = 0; /* Total memory size in bytes occupied by instructions */
	int PDCF = 0; /* Total memory size in bytes occupied by data */
	int printrow; /* Tracks the byte offset within the current 4-byte word during output line formatting */
	int mem_len = 1; /* Number of digits needed to format memory address columns based on maximum address size */
	int PICF_len = 0; /* Number of digits in the instruction memory size count for header formatting */
	
	memset(line_append, '\0', strlen(line_append));
	current_drow = *data_image;
	if (current_drow != NULL) DCF = (current_drow -> mem_line) + (current_drow -> size_type);
	
	while (current_drow != NULL)
	{
		unsigned int code = 0; /* Stores the raw binary encoded machine code or masked numeric data value before writing it to a binary row */
		int shift = ((WORD * BITS_IN_BYTE) - ((current_drow -> size_type) * BITS_IN_BYTE)); /* Calculates the number of unused bits to shift for properly masking and sign-extending negative numbers according to the data type size */
		
		if ((current_drow -> value) < 0)
		{
			code = (((unsigned int)((current_drow -> value) << shift )) >> shift);
		}
		else
		{
			code = (current_drow -> value);
		}
		
		bin_row = create_bin_row();
		if (bin_row == NULL)
		{
			printf("output_writer -> error allocating memory for binary row\n");
			free_bin_image(bin_image);
			return 0;
		}
		
		bin_row -> mem_line = current_drow -> mem_line;
		bin_row -> size_type = current_drow -> size_type;
		sprint_binary(bin_row -> binary_code, code);
		append_bin_row(&bin_image, bin_row);
		
		current_drow = current_drow -> prev_row;
	}
	
	current_crow = *code_image;
	if (current_crow != NULL)
	{
		ICF = (current_crow -> mem_line) + WORD;
	}
	else 
	{
		ICF = INIT_IC_VAL;
	}
	
	while (current_crow != NULL)
	{
		unsigned int code = 0; /* Stores the raw binary encoded machine code or masked numeric data value before writing it to a binary row */ 
		
		if ((current_crow -> func_type) == R_TYPE)
		{
			code = ((current_crow -> opcode) << SHIFT_OPCODE) + ((current_crow -> rs) << SHIFT_RS) + ((current_crow -> rt) << SHIFT_RT) + ((current_crow -> rd) << SHIFT_RD) + ((current_crow -> func) << SHIFT_FUNC);
		}
		
		if ((current_crow -> func_type) == I_TYPE)
		{
			if ((current_crow -> immed) < 0)
			{
				code = ((current_crow -> opcode) << SHIFT_OPCODE) + ((current_crow -> rs) << SHIFT_RS) + ((current_crow -> rt) << SHIFT_RT) + ((unsigned int)((current_crow -> immed) << SHIFT_PIMMED) >> SHIFT_MIMMED);
			}
			else
			{
				code = ((current_crow -> opcode) << SHIFT_OPCODE) + ((current_crow -> rs) << SHIFT_RS) + ((current_crow -> rt) << SHIFT_RT) + ((current_crow -> immed) << SHIFT_IMMED);
			}
		}
		
		if ((current_crow -> func_type) == J_TYPE)
		{
			code = ((current_crow -> opcode) << SHIFT_OPCODE) + ((current_crow -> reg) << SHIFT_REG) + ((current_crow -> adrs) << SHIFT_ADRS);
		}
		
		bin_row = create_bin_row();
		if (bin_row == NULL)
		{
			printf("output_writer -> error allocating memory for binary row\n");
			free_bin_image(bin_image);
			return 0;
		}
		
		bin_row -> mem_line = current_crow -> mem_line;
		bin_row -> size_type = WORD;
		sprint_binary(bin_row -> binary_code, code);
		append_bin_row(&bin_image, bin_row);
		
		current_crow = current_crow -> prev_row;
	}
	
	bin_row = bin_image;
	printrow = 0;
	
	PDCF = DCF - ICF;
	if (PDCF < 0) PDCF = 0;
	PICF = ICF - IC;
	if (PICF < 0) PICF = 0;
	mem_len = (DCF > 0) ? (1 + (int)log10((double)DCF)) : 1;
	PICF_len = (PICF > 0) ? (1 + (int)log10((double)PICF)) : 1;
	
	dest_file = fopen(ob_file, "w");
	if (dest_file == NULL)
	{
		printf("preprocess -> could not open file for write: %s\n", ob_file);
		fclose(dest_file);
		free_bin_image(bin_image);
		return 0;
	}
	
	sprintf(line_append, "%*d %d\n", mem_len + PICF_len + 1, PICF, PDCF); /* +1 for the extra space */
	if (!file_append(dest_file, line_append))
	{
		printf("output_writer -> heder line is too long or invalid char\n");
		free_bin_image(bin_image);
		fclose(dest_file);
		return 0;
	}
	
	while (bin_row != NULL)
	{
		char bin_code [WORD * BITS_IN_BYTE] = {'\0'}; /* +1 for null terminator */
		char *bin_part_ptr; /* Pointer pointing to the specific 8-bit binary segment inside the 32-bit binary string buffer to convert it to hexadecimal format */
		int bin_part; /* Tracks the current byte position within the 4-byte word to extract bytes in Little-Endian order */
		int i;
		
		strcpy(bin_code, (bin_row -> binary_code));
		bin_part = WORD;
		
		for (i = 0; i < (bin_row -> size_type); i++)
		{
			char hex_code [BITS_IN_BYTE + 1] = {'\0'}; /* +1 for null terminator */
			
			memset(line_append, '\0', strlen(line_append));
			
			if (printrow == 0)
			{
				sprintf(line_append, "%0*d ", mem_len, IC);
				if (!file_append(dest_file, line_append))
				{
					printf("output_writer -> line %d is too long or invalid char\n", IC);
					free_bin_image(bin_image);
					fclose(dest_file);
					return 0;
				}
				memset(line_append, '\0', strlen(line_append));
			}
			
			bin_part_ptr = &(bin_code[BITS_IN_BYTE * (bin_part - 1)]);
			
			sprint_hexadecimal(hex_code, bin_part_ptr);
			sprintf(line_append, "%s", hex_code);
			if (!file_append(dest_file, line_append))
			{
				printf("output_writer -> line %d is too long or invalid char\n", IC);
				free_bin_image(bin_image);
				fclose(dest_file);
				return 0;
			}
			memset(line_append, '\0', strlen(line_append));
			
			bin_code[BITS_IN_BYTE * (bin_part - 1)] = '\0';
			bin_part--;
			printrow ++;
			
			if (printrow == WORD)
			{
				IC = IC + WORD;
				printrow = 0;
				sprintf(line_append, "\n");
				if (!file_append(dest_file, line_append))
				{
					printf("output_writer -> line %d is too long or invalid char\n", IC);
					free_bin_image(bin_image);
					fclose(dest_file);
					return 0;
				}
				memset(line_append, '\0', strlen(line_append));
			}
		}
		bin_row = bin_row -> next_row;
	}
	
	sprintf(line_append, "\n");
	if (!file_append(dest_file, line_append))
	{
		printf("output_writer -> line %d is too long or invalid char\n", IC);
		free_bin_image(bin_image);
		fclose(dest_file);
		return 0;
	}
	memset(line_append, '\0', strlen(line_append));
	
	fclose(dest_file);
	
	dest_file = NULL;
	current_symbol = *external_label_usage;
	dest_file = fopen(ext_file, "w");
	if (dest_file == NULL)
	{
		printf("preprocess -> could not open file for write: %s\n", ext_file);
		fclose(dest_file);
		free_bin_image(bin_image);
		return 0;
	}
	
	while (current_symbol != NULL)
	{
		sprintf(line_append, "%s %0*d\n", current_symbol -> symbol_name, WORD, current_symbol -> value);
		if (!file_append(dest_file, line_append))
		{
			printf("output_writer -> label %s is too long or invalid char\n", current_symbol -> symbol_name);
			free_bin_image(bin_image);
			fclose(dest_file);
			return 0;
		}
		memset(line_append, '\0', strlen(line_append));
		
		current_symbol = current_symbol -> next_row;
	}
	
	fclose(dest_file);
	
	dest_file = NULL;
	current_symbol = NULL;
	current_symbol = *symbol_table;
	dest_file = fopen(ent_file, "w");
	if (dest_file == NULL)
	{
		printf("preprocess -> could not open file for write: %s\n", ent_file);
		fclose(dest_file);
		free_bin_image(bin_image);
		return 0;
	}
	
	while (current_symbol != NULL)
	{
		if ((current_symbol -> entry_flag) == 1)
		{
			sprintf(line_append, "%s %0*d\n", current_symbol -> symbol_name, WORD, current_symbol -> value);
			if (!file_append(dest_file, line_append))
			{
				printf("output_writer -> label %s is too long or invalid char\n", IC);
				free_bin_image(bin_image);
				fclose(dest_file);
				return 0;
			}
			memset(line_append, '\0', strlen(line_append));
		}
		
		current_symbol = current_symbol -> next_row;
	}
	
	free_bin_image(bin_image);
	return 1;
}

void sprint_hexadecimal(char *hex_char, char *bin_code)
{
	int bin_num;
	
	if (bin_code == NULL)
	{
		printf("empty code\n");
		return;
	}
	
	bin_num = bin_to_int (bin_code);
	
	sprintf (hex_char, "%02X ", bin_num);
}

void sprint_binary(char * bin_char, int num)
{
	char binary_num[(WORD * BITS_IN_BYTE) + 1] = {'\0'}; /* Temporary string buffer holding the 32-character binary representation of the number, +1 for null terminator */
	unsigned int mask; /* Bitmask for setting bits */
	int i; 
	
	mask = 1 << ((WORD * BITS_IN_BYTE)-1);
	
	for (i = 0 ; i < (WORD * BITS_IN_BYTE); i++)
	{
		if (num & mask)
			binary_num[i] = '1';
		else
			binary_num[i] = '0';
		mask >>= 1;
	}
	
	strcpy(bin_char, binary_num);
}

int bin_to_int(char *bin_str)
{
	unsigned int musk; /* Bitmask for setting bits */
	int i;
	int num = 0; /* The result number to return */
	int len = 0; /* Input string length */
	
	
	if (bin_str == NULL) return 0;
	
	len = strlen(bin_str);
	if (len == 0) return 0;
	
	musk = 1 << (len - 1);
	for (i = 0; i < len; i++)
	{
		if (bin_str[i] == '1') num = num | musk;
		musk = musk >> 1;
	}
	
	return num;
}

void free_bin_image(BinRow *bin_image)
{
	if (bin_image == NULL) return;
	
	free_bin_image(bin_image -> next_row);
	
	free(bin_image);
}

BinRow *create_bin_row()
{
	BinRow *bin_row = (BinRow *)malloc(sizeof(BinRow));
	if (bin_row == NULL) return NULL;
	
	bin_row -> mem_line = 0;
	bin_row -> size_type = 0;
	memset((bin_row -> binary_code), '\0', sizeof((bin_row -> binary_code)));
	bin_row -> next_row = NULL;
	return bin_row;
}

void append_bin_row(BinRow **bin_image, BinRow *row)
{
	row -> next_row = *bin_image;
	*bin_image = row;
}