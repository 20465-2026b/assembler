#ifndef DATA_STRUCT_H
#define DATA_STRUCT_H
#include "parser.h"

#define REGISTER_AMOUNT 32 /* The amount of registers */
#define REGISTER_LEN 2 /* The amount of registers */
#define IMMED_OPERAND_LOC 2 /* The location of the immed operand in sentence */
#define RD_OPERAND_LOC 2 /* The location of the rd operand in sentence */

typedef struct CodeRow CodeRow;
typedef struct DataRow DataRow;
typedef struct SymbolRow SymbolRow;

typedef enum RegisterOrder {RS, RT, RD} RegisterOrder;

struct CodeRow
{
	int mem_line;
	int opcode;
	int rs;
	int rt;
	int rd;
	int func;
	int immed;
	int reg;
	int adrs; 
	char *label_name;
	FuncType func_type;
	SubFuncType sub_func_type;
	CodeRow *prev_row;
};

struct DataRow
{
	int mem_line;
	int value;
	int size_type;
	SubFuncType sub_func_type;
	DataRow *prev_row;
};

struct SymbolRow
{
	char *symbol_name;
	int value;
	SubFuncType attributes;
	int entry_flag;
	int extern_flag;
	SymbolRow *next_row;
};

void free_code_image(CodeRow *code_image);

CodeRow *create_code_row(int mem_line);

void append_code_row(CodeRow **code_image, CodeRow *row);

void free_data_image(DataRow *data_image);

DataRow *create_data_row(int mem_line);

void append_data_row(DataRow **data_image, DataRow *row);

void free_symbol_table(SymbolRow *symbol_table);

SymbolRow *create_symbol_row(char *symbol_name);

void append_symbol_row(SymbolRow **symbol_table, SymbolRow *row);

SymbolRow *find_symbol_by_name(SymbolRow *symbol_table, char *name);

void fix_data_mem_line(DataRow *data_image, int IC);

void fix_symbol_mem_line(SymbolRow *symbol_table, int IC);

int add_entry_flag(SymbolRow *entry_table, SymbolRow *symbol_table, char *label_name, int *line_number);

int resolve_label(CodeRow *code_image, SymbolRow *symbol_table, SymbolRow **external_label_usage, char *label_name, int *line_number);


int get_int_len(int value);

void print_dynamic_separator(int num_cols, int widths[]);

void print_code_table(CodeRow *head);

void print_data_table(DataRow *head);

void print_symbol_table(SymbolRow *head);

#endif