#ifndef PARSER_H
#define PARSER_H

#define INIT_IC_VAL 100 /* Inital instruction memory line value */

typedef struct Directive Directive;
typedef struct Instruction Instruction;

typedef enum FuncType
{
	FUNC_TYPE_NONE, /* 0 */
	R_TYPE, /* 1 */
	I_TYPE, /* 2 */
	J_TYPE, /* 3 */
	DIRECTIVE /* 4 */
} FuncType;

typedef enum SubFuncType
{
	SUB_FUNC_TYPE_NONE, /* 0 */
	ARITHMETIC_AND_LOGIC, /* 1 */
	COPY, /* 2 */
	CONDITIONAL_BRANCH, /* 3 */
	LOADING_AND_SAVING, /* 4 */
	JUMP, /* 5 */
	EXT, /* 6 */
	INT_DATA, /* 7 */
	STR_DATA, /* 8 */
	CODE, /* 9 */
	ENTRY, /* 10 */
	EXTERNAL /* 11 */
} SubFuncType;

typedef enum Opcode
{
	OP_NONE = 0, OP_ADD = 0, OP_SUB = 0, OP_AND = 0, OP_OR = 0, OP_NOR = 0, OP_MOVE = 1, OP_MVHI = 1, OP_MVLO = 1, OP_ADDI = 10, OP_SUBI = 11, OP_ANDI = 12,
	OP_ORI = 13, OP_NORI = 14, OP_BNE = 15, OP_BEQ = 16, OP_BLT = 17, OP_BGT = 18, OP_LB = 19, OP_SB = 20, OP_LW = 21, OP_SW = 22, OP_LH = 23, OP_SH = 24, 
	OP_JMP = 30, OP_LA = 31, OP_CALL = 32, OP_HLT = 63
} Opcode;

typedef enum Func
{
	FUNC_NONE = 0, FUNC_ADD = 1, FUNC_SUB = 2, FUNC_AND = 3, FUNC_OR = 4, FUNC_NOR = 5, FUNC_MOVE = 1, FUNC_MVHI = 2, FUNC_MVLO = 3, FUNC_ADDI = 0, FUNC_SUBI = 0,
	FUNC_ANDI = 0, FUNC_ORI = 0, FUNC_NORI = 0,	FUNC_BNE = 0, FUNC_BEQ = 0, FUNC_BLT = 0, FUNC_BGT = 0, FUNC_LB = 0, FUNC_SB = 0, FUNC_LW = 0,
	FUNC_SW = 0, FUNC_LH = 0, FUNC_SH = 0, FUNC_JMP = 0, FUNC_LA = 0, FUNC_CALL = 0, FUNC_HLT = 0
} Func;

typedef enum Argument
{
	ARGS_NONE = 0, ARGS_ADD = 3, ARGS_SUB = 3, ARGS_AND = 3, ARGS_OR = 3, ARGS_NOR = 3, ARGS_MOVE = 2, ARGS_MVHI = 2, ARGS_MVLO = 2, ARGS_ADDI = 3, ARGS_SUBI = 3,
	ARGS_ANDI = 3, ARGS_ORI = 3, ARGS_NORI = 3, ARGS_BNE = 3, ARGS_BEQ = 3, ARGS_BLT = 3, ARGS_BGT = 3, ARGS_LB = 3, ARGS_SB = 3, ARGS_LW = 3,
	ARGS_SW = 3, ARGS_LH = 3, ARGS_SH = 3, ARGS_JMP = 1, ARGS_LA = 1, ARGS_CALL = 1, ARGS_HLT = 0
} Argument;

struct Directive
{
	char *dir_name;
	FuncType func_type;
	SubFuncType sub_func_type;
};

struct Instruction
{
	char *instr_name;
	Opcode opcode;
	Func func;
	Argument args;
	FuncType func_type;
	SubFuncType sub_func_type;
};

/**
* Checks if a string matches any assembly instruction, directive, macro, or register name
* 
* @param name: String identifier to check
* @return 0 if reserved, 1 if free to use
**/
int is_reserved_word(char *name);

/**
* Looks up directive metadata for a given token
* 
* @param dir_name: Directive token string
* @return Pointer to newly allocated Directive copy, or NULL if not found
**/
Directive *find_directive_by_name(char *dir_name);

/**
* Looks up instruction metadata for an opcode token
* 
* @param instr_name: Instruction name string
* @return Pointer to newly allocated Instruction copy, or NULL if not found
**/
Instruction *find_instruction_by_name(char *instr_name);

/**
* Allocates and populates static definition table
* 
* @return Pointer to allocated directive array
**/
Directive *get_directive_table();

/**
* Allocates and populates static definition table
* 
* @return Pointer to allocated instruction array
**/
Instruction *get_instruction_table();

#endif