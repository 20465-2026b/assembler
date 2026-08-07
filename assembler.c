#include "assembler.h"

int main(int argc, char *argv[])
{
	int i;
	
	for (i = 1; i < argc; i++)
	{
		assemble_file(argv[i]);
	}
	
	return 0;
}

void assemble_file(char *file_name)
{
	char *base_name;
	
	base_name = extract_base_name(file_name);
	if (base_name != NULL)
	{
		/* pre_assembler(base_name);*/
	}
	
	free(base_name);
}

char *extract_base_name(char *file_name)
{
	char *extension;
	size_t base_name_len;
	char *base_name;
	
	extension = strrchr(file_name, '.');
	if (extension == NULL || strcmp(extension, ".as") != 0)
	{
		printf("extract_base_name -> invalid filename %s\n", file_name);
		return NULL;
	}
	
	base_name_len = extension - file_name;
	
	base_name = (char *)malloc(base_name_len + 1);
	if (base_name == NULL)
	{
		printf("extract_base_name -> error allocating memory\n");
		return NULL;
	}
	
	base_name[base_name_len] = '\0';
	return strncpy(base_name, file_name, base_name_len);
}
