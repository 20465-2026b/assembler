#ifndef MACROS_LIST_H
#define MACROS_LIST_H

typedef struct MacroNode MacroNode;

struct MacroNode
{
	char *name; /* Dynamically allocated string holding the macro name */
	char *body; /* Dynamically allocated string holding the expanded macro lines */
	size_t body_length; /* Current character count of the macro body */
	size_t body_capacity; /* Allocated buffer size for the macro body */
	MacroNode *next; /* Pointer to the next macro node in the list */
};

/**
* Recursively deallocates all nodes and strings in the macro list
* 
* @param macros_list: Head pointer of the macro list
**/
void free_macros_list(MacroNode *macros_list);

/**
* Searches the macro list for a matching name
* 
* @param macros_list: Head of the macro linked list
* @param name: Macro name string to search for
* @return Pointer to matching MacroNode, or NULL if not found
**/
MacroNode *find_macro_by_name(MacroNode *macros_list, char *name);

/**
* Allocates and initializes a new macro node
* 
* @param name_buffer: Macro identifier string
* @return Pointer to new MacroNode, or NULL on allocation failure
**/
MacroNode *create_macro_node(char *name_buffer);

/**
* Inserts a macro node at the beginning of the list
* 
* @param macros_list: Pointer to head pointer of the list
* @param node: Pointer to node to append
**/
void append_macro_node(MacroNode **macros_list, MacroNode *node);

#endif