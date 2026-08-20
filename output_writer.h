#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include "data_struct.h"
#include "string_utils.h"
#include "parser.h"

#define BIN_BASE 2 /* The binary base */
#define BITS_IN_BYTE 8 /* Bits per byte */
#define BYTE 1 /* Byte - Default for saving data */
#define STR_BYTE_SIZE 3 /* The length of characters on byte number */
#define H_WORD 2 /* Byte per half word */
#define STR_H_WORD_SIZE 5 /* The length of characters on half word number */
#define WORD 4 /* Bytes per word */
#define STR_WORD_SIZE 10 /* The length of characters on word number */

typedef struct BinRow BinRow;

typedef enum BitShift
{
	SHIFT_OPCODE = 26,
	SHIFT_RS = 21,
	SHIFT_RT = 16,
	SHIFT_RD = 11,
	SHIFT_FUNC = 6,
	SHIFT_IMMED = 0,
	SHIFT_PIMMED = 16,
	SHIFT_MIMMED = 16,
	SHIFT_REG = 25,
	SHIFT_ADRS = 0
} BitShift;

struct BinRow
{
	int mem_line;
	char binary_code[(WORD * BITS_IN_BYTE) + 1]; /* +1 for null terminator */
	int size_type;
	BinRow *next_row;
};

int output_writer(DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table, SymbolRow **external_label_usage, char *ob_file, char *ent_file_name, char *ext_file_name);

void sprint_hexadecimal(char *hex_char, char *bin_code);

void sprint_binary(char * bin_char, int num);

int bin_to_int(char *bin_str);

void free_bin_image(BinRow *bin_image);

BinRow *create_bin_row();

void append_bin_row(BinRow **bin_image, BinRow *row);

#endif