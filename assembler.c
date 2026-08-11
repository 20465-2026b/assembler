#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "assembler.h"
#include "files.h"
#include "preprocessor.h"
#include "macros_list.h"

int main(int argc, char *argv[])
{
	int success = 1; /* Status flag for success or error. */
	int i;
	
	if (argc < 2)
	{
		printf("error: no input files");
		return 1;
	}

	for (i = 1; i < argc; i++)
	{
		if (!assemble_file(argv[i]))
		{
			success = 0;
		}
	}
	
	return success ? 0 : 1;
}

int assemble_file(char *file_name)
{
	char *base_name = NULL; /* File name without .as extension */
	char *src_file_name = NULL; /* File name with .as extension */
	char *am_file_name = NULL; /* File name with .am extension */
	MacroNode *macros_list = NULL; /* Linked list of macros */

	int success = 1; /* Status flag for success or error. */
	
	printf("assemble_file -> start %s\n", file_name);
	base_name = extract_base_name(file_name);
	if (base_name == NULL) success = 0;

	if (success)
	{
		src_file_name = create_file_name(base_name, "as");
		am_file_name = create_file_name(base_name, "am");
		if (src_file_name == NULL || am_file_name == NULL) success = 0;
	}

	if (success)
	{
		if (!preprocess(src_file_name, am_file_name, &macros_list)) success = 0;
	}
	
	free(base_name);
	free(src_file_name);
	free(am_file_name);
	free_macros_list(macros_list);
	printf("assemble_file -> finish %s. success: %d\n", file_name, success);
	return success;
}
