#ifndef MACROS_LIST_H
#define MACROS_LIST_H

typedef struct MacroNode MacroNode;

struct MacroNode
{
	char *name;
	char *body;
	size_t body_length;
	size_t body_capacity;
	MacroNode *next;
};

void free_macros_list(MacroNode *macros_list);

MacroNode *find_macro_by_name(MacroNode *macros_list, char *name);

MacroNode *create_macro_node(char *name_buffer);

void append_macro_node(MacroNode **macros_list, MacroNode *node);

#endif