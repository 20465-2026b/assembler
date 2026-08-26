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
	int mem_line; /* Target output memory address */
	char binary_code[(WORD * BITS_IN_BYTE) + 1]; /* String representation of the 32-bit binary instruction. +1 for null terminator */
	int size_type; /* Byte length of this entry */
	BinRow *next_row; /* Pointer to the next binary output node */
};

/**
* Generates .ob, .ent, and .ext output files from binary and symbol images
* 
* @param data_image: Double pointer to data image list
* @param code_image: Double pointer to code image list
* @param symbol_table: Double pointer to symbol table
* @param external_label_usage: Double pointer to external reference list
* @param ob_file: Output .ob filename
* @param ent_file: Output .ent filename
* @param ext_file: Output .ext filename
* @return 1 on successful file generation, 0 on file error
**/
int output_writer(DataRow **data_image, CodeRow **code_image, SymbolRow **symbol_table, SymbolRow **external_label_usage, char *ob_file, char *ent_file_name, char *ext_file_name);

/**
* Formats an 8-bit binary string slice into two hex digits
* 
* @param hex_char: Target hex string buffer
* @param bin_code: 8-character binary string slice
**/
void sprint_hexadecimal(char *hex_char, char *bin_code);

/**
* Converts a 32-bit integer into a 32-character binary string
* 
* @param bin_char: Target character buffer
* @param num: Numeric value to encode
**/
void sprint_binary(char * bin_char, int num);

/**
* Converts a binary ASCII string to an integer value
* 
* @param bin_str: Binary string
* @return Computed integer value
**/
int bin_to_int(char *bin_str);

/**
* Recursive cleanup for binary output rows
* 
* @param bin_image: List pointe
**/
void free_bin_image(BinRow *bin_image);

/**
* Memory allocation for binary output rows
* 
* @return Pointer to new row node
**/
BinRow *create_bin_row();

/**
* Insertion for binary output rows
* 
* @param bin_image: List pointers
* @param row: Row pointers
**/
void append_bin_row(BinRow **bin_image, BinRow *row);

#endif