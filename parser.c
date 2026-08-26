#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "parser.h"

#define DIRECTIVES_AMOUNT 7
#define INSTRUCTIONS_AMOUNT 28

int is_reserved_word(char *name)
{
	/* List of all Assembly reserved words */
	char *reserved_words[] = { "mcro", "mcroend",
		".db", ".dw", ".dh", ".asciz", ".entry", ".extern",
		"db", "dw", "dh", "asciz", "entry", "extern",		
		"add", "sub", "and", "or", "nor", "move", "mvhi", "mvlo", 
		"addi", "subi", "andi", "ori", "nori", "bne", "beq", "blt", "bgt", "lb", "sb", "lw", "sw", "lh", "sh",
		"jmp", "la", "call", "hlt" ,
		"$0", "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", 
			"$17", "$18", "$19", "$20", "$21", "$22", "$23", "$24", "$25", "$26", "$27", "$28", "$29", "$30", "$31" };
	
	int num_words; /* Count of reserved words */
	int i;
	
	num_words = sizeof(reserved_words) / sizeof(reserved_words[0]);
	for (i = 0; i < num_words; i++)
	{
		if (strcmp(name, reserved_words[i]) == 0)
		{
			return 0;
		}
	}
	return 1;
}

Directive *find_directive_by_name(char *dir_name)
{
	Directive *dir_table_ptr; /* Pointer to the dynamically allocated table containing definitions */
	Directive *found_dir = NULL; /* Pointer to the newly allocated directive structure */
	int i;
	
	dir_table_ptr = get_directive_table();
	
	for (i = 0; i < (DIRECTIVES_AMOUNT - 1); i++) /* -1 for NULL value */
	{
		if (strcmp(dir_table_ptr[i].dir_name, dir_name) == 0)
		{
			found_dir = (Directive *)malloc(sizeof(Directive));
			if (found_dir == NULL)
			{
				printf("find_directive_by_name -> error allocating memory for found directive\n");
				return NULL;
			}
			
			found_dir -> dir_name = dir_table_ptr[i].dir_name;
			found_dir -> func_type = dir_table_ptr[i].func_type;
			found_dir -> sub_func_type = dir_table_ptr[i].sub_func_type;
			
			free(dir_table_ptr);
			return found_dir;
		}
	}
	
	free(dir_table_ptr);
	return found_dir;
}

Instruction *find_instruction_by_name(char *instr_name)
{
	Instruction *instr_table_ptr; /* Pointer to the dynamically allocated table containing definitions */
	Instruction *found_instr = NULL; /* Pointer to the newly allocated instruction structure */
	int i;
	
	instr_table_ptr = get_instruction_table();
	
	for (i = 0; i < (INSTRUCTIONS_AMOUNT - 1); i++) /* -1 for NULL value */
	{
		if (strcmp(instr_table_ptr[i].instr_name, instr_name) == 0)
		{
			found_instr = (Instruction *)malloc(sizeof(Instruction));
			if (found_instr == NULL)
			{
				printf("find_instruction_by_name -> error allocating memory for found instruction\n");
				return NULL;
			}
			
			found_instr -> instr_name = instr_table_ptr[i].instr_name;
			found_instr -> opcode = instr_table_ptr[i].opcode;
			found_instr -> func = instr_table_ptr[i].func;
			found_instr -> args = instr_table_ptr[i].args;
			found_instr -> func_type = instr_table_ptr[i].func_type;
			found_instr -> sub_func_type = instr_table_ptr[i].sub_func_type;
			
			free(instr_table_ptr);
			return found_instr;
		}
	}
	
	free(instr_table_ptr);
	return NULL;
}

Directive *get_directive_table()
{
	Directive *table_ptr = (Directive *)malloc(DIRECTIVES_AMOUNT * sizeof(Directive));
	if (table_ptr == NULL)
	{
		printf("get_directive_table -> error allocating memory for directive table\n");
		return NULL;
	}
	
	table_ptr[0].dir_name = ".db";
	table_ptr[0].func_type = DIRECTIVE;
	table_ptr[0].sub_func_type = INT_DATA;
	
	table_ptr[1].dir_name = ".dh";
	table_ptr[1].func_type = DIRECTIVE;
	table_ptr[1].sub_func_type = INT_DATA;
	
	table_ptr[2].dir_name = ".dw";
	table_ptr[2].func_type = DIRECTIVE;
	table_ptr[2].sub_func_type = INT_DATA;
	
	table_ptr[3].dir_name = ".asciz";
	table_ptr[3].func_type = DIRECTIVE;
	table_ptr[3].sub_func_type = STR_DATA;
	
	table_ptr[4].dir_name = ".entry";
	table_ptr[4].func_type = DIRECTIVE;
	table_ptr[4].sub_func_type = ENTRY;
	
	table_ptr[5].dir_name = ".extern";
	table_ptr[5].func_type = DIRECTIVE;
	table_ptr[5].sub_func_type = EXTERNAL;
	
	table_ptr[6].dir_name = NULL;
	table_ptr[6].func_type = FUNC_TYPE_NONE;
	table_ptr[6].sub_func_type = SUB_FUNC_TYPE_NONE;
	
	return table_ptr;
}

Instruction *get_instruction_table()
{
	Instruction *table_ptr = (Instruction *)malloc(INSTRUCTIONS_AMOUNT * sizeof(Instruction));
	if (table_ptr == NULL) 
	{
		printf("get_instruction_table -> error allocating memory for instruction table\n");
		return NULL;
	}
	
	table_ptr[0].instr_name = "add";
	table_ptr[0].opcode = OP_ADD;
	table_ptr[0].func = FUNC_ADD;
	table_ptr[0].args = ARGS_ADD;
	table_ptr[0].func_type = R_TYPE;
	table_ptr[0].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[1].instr_name = "sub";
	table_ptr[1].opcode = OP_SUB;
	table_ptr[1].func = FUNC_SUB;
	table_ptr[1].args = ARGS_SUB;
	table_ptr[1].func_type = R_TYPE;
	table_ptr[1].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[2].instr_name = "and";
	table_ptr[2].opcode = OP_AND;
	table_ptr[2].func = FUNC_AND;
	table_ptr[2].args = ARGS_AND;
	table_ptr[2].func_type = R_TYPE;
	table_ptr[2].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[3].instr_name = "or";
	table_ptr[3].opcode = OP_OR;
	table_ptr[3].func = FUNC_OR;
	table_ptr[3].args = ARGS_OR;
	table_ptr[3].func_type = R_TYPE;
	table_ptr[3].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[4].instr_name = "nor";
	table_ptr[4].opcode = OP_NOR;
	table_ptr[4].func = FUNC_NOR;
	table_ptr[4].args = ARGS_NOR;
	table_ptr[4].func_type = R_TYPE;
	table_ptr[4].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[5].instr_name = "move";
	table_ptr[5].opcode = OP_MOVE;
	table_ptr[5].func = FUNC_MOVE;
	table_ptr[5].args = ARGS_MOVE;
	table_ptr[5].func_type = R_TYPE;
	table_ptr[5].sub_func_type = COPY;
	
	table_ptr[6].instr_name = "mvhi";
	table_ptr[6].opcode = OP_MVHI;
	table_ptr[6].func = FUNC_MVHI;
	table_ptr[6].args = ARGS_MVHI;
	table_ptr[6].func_type = R_TYPE;
	table_ptr[6].sub_func_type = COPY;
	
	table_ptr[7].instr_name = "mvlo";
	table_ptr[7].opcode = OP_MVLO;
	table_ptr[7].func = FUNC_MVLO;
	table_ptr[7].args = ARGS_MVLO;
	table_ptr[7].func_type = R_TYPE;
	table_ptr[7].sub_func_type = COPY;
	
	table_ptr[8].instr_name = "addi";
	table_ptr[8].opcode = OP_ADDI;
	table_ptr[8].func = FUNC_ADDI;
	table_ptr[8].args = ARGS_ADDI;
	table_ptr[8].func_type = I_TYPE;
	table_ptr[8].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[9].instr_name = "subi";
	table_ptr[9].opcode = OP_SUBI;
	table_ptr[9].func = FUNC_SUBI;
	table_ptr[9].args = ARGS_SUBI;
	table_ptr[9].func_type = I_TYPE;
	table_ptr[9].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[10].instr_name = "andi";
	table_ptr[10].opcode = OP_ANDI;
	table_ptr[10].func = FUNC_ANDI;
	table_ptr[10].args = ARGS_ANDI;
	table_ptr[10].func_type = I_TYPE;
	table_ptr[10].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[11].instr_name = "ori";
	table_ptr[11].opcode = OP_ORI;
	table_ptr[11].func = FUNC_ORI;
	table_ptr[11].args = ARGS_ORI;
	table_ptr[11].func_type = I_TYPE;
	table_ptr[11].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[12].instr_name = "nori";
	table_ptr[12].opcode = OP_NORI;
	table_ptr[12].func = FUNC_NORI;
	table_ptr[12].args = ARGS_NORI;
	table_ptr[12].func_type = I_TYPE;
	table_ptr[12].sub_func_type = ARITHMETIC_AND_LOGIC;
	
	table_ptr[13].instr_name = "bne";
	table_ptr[13].opcode = OP_BNE;
	table_ptr[13].func = FUNC_BNE;
	table_ptr[13].args = ARGS_BNE;
	table_ptr[13].func_type = I_TYPE;
	table_ptr[13].sub_func_type = CONDITIONAL_BRANCH;
	
	table_ptr[14].instr_name = "beq";
	table_ptr[14].opcode = OP_BEQ;
	table_ptr[14].func = FUNC_BEQ;
	table_ptr[14].args = ARGS_BEQ;
	table_ptr[14].func_type = I_TYPE;
	table_ptr[14].sub_func_type = CONDITIONAL_BRANCH;
	
	table_ptr[15].instr_name = "blt";
	table_ptr[15].opcode = OP_BLT;
	table_ptr[15].func = FUNC_BLT;
	table_ptr[15].args = ARGS_BLT;
	table_ptr[15].func_type = I_TYPE;
	table_ptr[15].sub_func_type = CONDITIONAL_BRANCH;
	
	table_ptr[16].instr_name = "bgt";
	table_ptr[16].opcode = OP_BGT;
	table_ptr[16].func = FUNC_BGT;
	table_ptr[16].args = ARGS_BGT;
	table_ptr[16].func_type = I_TYPE;
	table_ptr[16].sub_func_type = CONDITIONAL_BRANCH;
	
	table_ptr[17].instr_name = "lb";
	table_ptr[17].opcode = OP_LB;
	table_ptr[17].func = FUNC_LB;
	table_ptr[17].args = ARGS_LB;
	table_ptr[17].func_type = I_TYPE;
	table_ptr[17].sub_func_type = LOADING_AND_SAVING;
	
	table_ptr[18].instr_name = "sb";
	table_ptr[18].opcode = OP_SB;
	table_ptr[18].func = FUNC_SB;
	table_ptr[18].args = ARGS_SB;
	table_ptr[18].func_type = I_TYPE;
	table_ptr[18].sub_func_type = LOADING_AND_SAVING;
	
	table_ptr[19].instr_name = "lw";
	table_ptr[19].opcode = OP_LW;
	table_ptr[19].func = FUNC_LW;
	table_ptr[19].args = ARGS_LW;
	table_ptr[19].func_type = I_TYPE;
	table_ptr[19].sub_func_type = LOADING_AND_SAVING;
	
	table_ptr[20].instr_name = "sw";
	table_ptr[20].opcode = OP_SW;
	table_ptr[20].func = FUNC_SW;
	table_ptr[20].args = ARGS_SW;
	table_ptr[20].func_type = I_TYPE;
	table_ptr[20].sub_func_type = LOADING_AND_SAVING;
	
	table_ptr[21].instr_name = "lh";
	table_ptr[21].opcode = OP_LH;
	table_ptr[21].func = FUNC_LH;
	table_ptr[21].args = ARGS_LH;
	table_ptr[21].func_type = I_TYPE;
	table_ptr[21].sub_func_type = LOADING_AND_SAVING;
	
	table_ptr[22].instr_name = "sh";
	table_ptr[22].opcode = OP_SH;
	table_ptr[22].func = FUNC_SH;
	table_ptr[22].args = ARGS_SH;
	table_ptr[22].func_type = I_TYPE;
	table_ptr[22].sub_func_type = LOADING_AND_SAVING;
	
	table_ptr[23].instr_name = "jmp";
	table_ptr[23].opcode = OP_JMP;
	table_ptr[23].func = FUNC_JMP;
	table_ptr[23].args = ARGS_JMP;
	table_ptr[23].func_type = J_TYPE;
	table_ptr[23].sub_func_type = JUMP;
	
	table_ptr[24].instr_name = "la";
	table_ptr[24].opcode = OP_LA;
	table_ptr[24].func = FUNC_LA;
	table_ptr[24].args = ARGS_LA;
	table_ptr[24].func_type = J_TYPE;
	table_ptr[24].sub_func_type = JUMP;
	
	table_ptr[25].instr_name = "call";
	table_ptr[25].opcode = OP_CALL;
	table_ptr[25].func = FUNC_CALL;
	table_ptr[25].args = ARGS_CALL;
	table_ptr[25].func_type = J_TYPE;
	table_ptr[25].sub_func_type = JUMP;
	
	table_ptr[26].instr_name = "hlt";
	table_ptr[26].opcode = OP_HLT;
	table_ptr[26].func = FUNC_HLT;
	table_ptr[26].args = ARGS_HLT;
	table_ptr[26].func_type = J_TYPE;
	table_ptr[26].sub_func_type = EXT;
	
	table_ptr[27].instr_name = NULL;
	table_ptr[27].opcode = OP_NONE;
	table_ptr[27].func = FUNC_NONE;
	table_ptr[27].args = ARGS_NONE;
	table_ptr[27].func_type = FUNC_TYPE_NONE;
	table_ptr[27].sub_func_type = SUB_FUNC_TYPE_NONE;
	
	return table_ptr;
}