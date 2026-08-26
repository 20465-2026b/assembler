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
	int mem_line; /* Memory address assigned to this instruction */
	int opcode; /* Numerical operation code */
	int rs; /* Source register number */
	int rt; /* Target register number */
	int rd; /* Destination register number */
	int func; /* Secondary function code for R-type instructions */
	int immed; /* Immediate numeric value or calculated branch offset */
	int reg; /*Register addressing flag for J-type instructions */
	int adrs;  /* Target memory address for J-type instructions */
	char *label_name; /* Dynamically allocated string of the unresolved label */
	FuncType func_type; /*Instruction category (R_TYPE, I_TYPE, J_TYPE) */
	SubFuncType sub_func_type; /* Sub-operation category (e.g., CONDITIONAL_BRANCH) */
	CodeRow *prev_row; /* Pointer to the preceding code row */
};

struct DataRow
{
	int mem_line; /* Memory offset for this data element */
	int value; /* Integer numeric value or ASCII character value */
	int size_type; /* Storage allocation size in bytes (1, 2, or 4) */
	SubFuncType sub_func_type; /* Directive type (INT_DATA or STR_DATA) */
	DataRow *prev_row; /* Pointer to the preceding data row */
};

struct SymbolRow
{
	char *symbol_name; /* Dynamically allocated label identifier string */
	int value; /* Memory address or line number associated with the symbol */
	SubFuncType attributes; /* Symbol type classification */
	int entry_flag; /* Flag set to 1 if marked with .entry */
	int extern_flag; /* Flag set to 1 if declared with .extern */
	SymbolRow *next_row; /* Pointer to the next symbol node in the list */
};

/**
* Recursively deallocates nodes and nested buffers for list
* 
* @param Head pointer to corresponding list
**/
void free_code_image(CodeRow *code_image);

/**
* Allocates and zero-initializes a new list row
* 
* @param mem_line: Memory line number
* @return Pointer to allocated row struct, or NULL on failure
**/
CodeRow *create_code_row(int mem_line);

/**
* Inserts a node into the corresponding linked list
* 
* @param code_image: pointer to list head
* @param row: pointer to new node
**/
void append_code_row(CodeRow **code_image, CodeRow *row);

/**
* Recursively deallocates nodes and nested buffers for list
* 
* @param Head pointer to corresponding list
**/
void free_data_image(DataRow *data_image);

/**
* Allocates and zero-initializes a new list row
* 
* @param mem_line: Memory line number
* @return Pointer to allocated row struct, or NULL on failure
**/
DataRow *create_data_row(int mem_line);

/**
* Inserts a node into the corresponding linked list
* 
* @param data_image: pointer to list head
* @param row: pointer to new node
**/
void append_data_row(DataRow **data_image, DataRow *row);

/**
* Recursively deallocates nodes and nested buffers for list
* 
* @param Head pointer to corresponding list
**/
void free_symbol_table(SymbolRow *symbol_table);

/**
* Allocates and zero-initializes a new list row
* 
* @param symbol_name: label name
* @return Pointer to allocated row struct, or NULL on failure
**/
SymbolRow *create_symbol_row(char *symbol_name);

/**
* Inserts a node into the corresponding linked list
* 
* @param symbol_table: pointer to list head
* @param row: pointer to new node
**/
void append_symbol_row(SymbolRow **symbol_table, SymbolRow *row);

/**
* Finds a symbol by name in the symbol table
* 
* @param symbol_table: Symbol table linked list head
* @param name: Symbol name string
* @return Pointer to matching SymbolRow, or NULL
**/
SymbolRow *find_symbol_by_name(SymbolRow *symbol_table, char *name);

/**
* Offsets data rows by total instruction memory size (IC)
* 
* @param data_image: Data list
* @param integer offset
**/
void fix_data_mem_line(DataRow *data_image, int IC);

/**
* Offsets data symbols by total instruction memory size (IC)
* 
* @param symbol_table: Data list
* @param integer offset
**/
void fix_symbol_mem_line(SymbolRow *symbol_table, int IC);

/**
* Marks symbols in symbol_table that match entries in entry_table
* 
* @param entry_table: List of declared .entry statements
* @param symbol_table: Complete symbol table
* @param label_name: Buffer to hold missing label name on error
* @param line_number: Pointer to store error line number
* @return 1 if all entry labels exist, 0 if an entry label is missing
**/
int add_entry_flag(SymbolRow *entry_table, SymbolRow *symbol_table, char *label_name, int *line_number);

/**
* Computes relative branch offsets and resolves jump addresses during the second pass
* 
* @param code_image: Code row list head
* @param symbol_table: Symbol table head
* @param external_label_usage: Output list tracking external label usage locations
* @return 1 on successful resolution, 0 on undefined labels or range errors
**/
int resolve_label(CodeRow *code_image, SymbolRow *symbol_table, SymbolRow **external_label_usage);

#endif