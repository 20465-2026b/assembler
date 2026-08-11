#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "files.h"

char *extract_base_name(char *file_name)
{
	char *extension; /* Pointer to the last dot in file name */
	char *base_name; /* The name of file without the extention */
	size_t base_name_len; /* Length of base name */
	
	/* Find the last dot in file name */
	extension = strrchr(file_name, '.');

	if (extension != NULL && strcmp(extension, ".as") != 0)
	{
		printf("extract_base_name -> invalid extension in %s\n", file_name);
		return NULL;
	}
	
	base_name_len = (extension != NULL) ? (extension - file_name) : strlen(file_name); /* Calculate name size by subtracting memory address */
	
	base_name = (char *)malloc(base_name_len + 1);
	if (base_name == NULL)
	{
		printf("extract_base_name -> error allocating memory\n");
		return NULL;
	}

	strncpy(base_name, file_name, base_name_len);
	base_name[base_name_len] = '\0';

	return base_name;
}

char *create_file_name(char *base_name, char *extension)
{
	size_t base_len; /* Length of base name */
	size_t ext_len; /* Length of extension */
	char *result;

	base_len = strlen(base_name);
	ext_len = strlen(extension);
	
	result = (char *)malloc(base_len + ext_len + 2); /* +2 for '.' and null terminator */
	if (result == NULL)
	{
		printf("create_file_name -> error allocating memory\n");
		return NULL;
	}
	strcpy(result, base_name);
	strcat(result, ".");
	strcat(result, extension);

	return result;
}

int file_append(FILE *file, char *buffer)
{
	if (fputs(buffer, file) != EOF) return 1;
	
	printf("file_append -> could not write to file.\n");
	return 0;
}