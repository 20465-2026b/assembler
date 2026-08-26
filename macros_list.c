#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "macros_list.h"
#include "string_utils.h"

/* Start capacity for macro body */
#define MACRO_BODY_START_CAPACITY 64

void free_macros_list(MacroNode *macros_list)
{
	if (macros_list == NULL) return;
	
	free(macros_list->name);
	free(macros_list->body);
	
	free_macros_list(macros_list->next);
	
	free(macros_list);
}

MacroNode *find_macro_by_name(MacroNode *macros_list, char *name)
{
	if (macros_list == NULL) return NULL;
	if (strcmp(macros_list->name, name) == 0) return macros_list;
	return find_macro_by_name(macros_list->next, name);
}

MacroNode *create_macro_node(char *name_buffer)
{
	MacroNode *macro = (MacroNode *)malloc(sizeof(MacroNode));
	if (macro == NULL) return NULL;
	
	macro->name = copy_string(name_buffer);
	if (macro->name == NULL)
	{
		printf("create_macro_node -> error allocating memory\n");
		free(macro);
		return NULL;
	}
	macro->body_length = 0;
	macro->body_capacity = MACRO_BODY_START_CAPACITY;
	macro->body = (char *)malloc(macro->body_capacity);
	if (macro->body == NULL)
	{
		printf("create_macro_node -> error allocating memory\n");
		free(macro->name);
		free(macro);
		return NULL;
	}
	macro->body[0] = '\0';
	macro->next = NULL;
	return macro;
}

void append_macro_node(MacroNode **macros_list, MacroNode *node)
{
	node->next = *macros_list;
	*macros_list = node;
}