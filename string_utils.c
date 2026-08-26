#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "string_utils.h"

int get_next_token(char *line, int start_index, char *token_buffer)
{
	int i;
	int j;
	
	i = start_index;
	j = 0;
	
	while (line[i] != '\0' && isspace(line[i]))
	{
		i++;
	}
	
	if (line[i] == '\0')
	{
		token_buffer[0] = '\0';
		return -1;
	}
	
	while (line[i] != '\0' && !isspace(line[i]))
	{
		token_buffer[j] = line[i];
		j++;
		i++;
	}
	
	token_buffer[j] = '\0';
	return i;
}

int is_empty(char *line, int start_index)
{
	int i;
	
	if (line == NULL) return 1;
	
	i = start_index;
	while (line[i] != '\0')
	{
		if (!isspace(line[i]))
		{
			return 0;
		}
		else
		{
			i++;
		}
	}
	return 1;
}

char* copy_string(char *src)
{
	char *result; /* The new string to return */
	
	result = (char*)malloc(strlen(src) +1);
	
	if (result == NULL) return NULL;
	
	strcpy(result, src);
	
	return result;
}

int isdigits(char *line)
{
	int i = 0;
	
	if(line[i] == '-') i++;
	
	while (line[i] != '\0')
	{
		if (!isdigit(line[i]))
		{
			return 0;
		}
		
		i++;
	}
	
	return 1;
}

int validate_no_consecutive_commas(char *line)
{
	int consecutive_commas_counter = 0; /* Counter for consecutive commas */
	int value_between_sentences = 0; /*flag used to counte new characters */
	
	while (*line != '\0' && *line != '\n' && *line != ';')
	{
		if (*line == ',')
		{
			if (!value_between_sentences) return 0;
			if (consecutive_commas_counter == 1) return 0;
			consecutive_commas_counter = 1;
			value_between_sentences = 0;
		}
		else if (*line != ' ' && *line != '\t')
		{
			consecutive_commas_counter = 0;
			value_between_sentences = 1;
		}
		line++;
	}
	
	if (consecutive_commas_counter) return 0;
	
	return 1;
}