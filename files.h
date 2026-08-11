#ifndef FILES_H
#define FILES_H

/**
 * Expects a file name with optional '.as' extension and returns the base name.
 * 
 * @param file_name File name with optional ".as" extension (e.g "test.as", "test"),
 * @return Dynamically allocated base string, or NULL if invalid extension or allocation failure.
 */
char *extract_base_name(char *file_name);

/**
 * Combines the specified base file name and extension into a file name string.
 *
 * @param base_name Base file name string (e.g., "test").
 * @param ext File extension without dot (e.g., "am").
 * @return Dynamically allocated formatted filename (e.g., "test.am"), or NULL on failure.
 */
char *create_file_name(char *base_name, char *extension);

/**
 * Appends string buffer to an open file.
 *
 * @param file Pointer to an open file with write access.
 * @param buffer String buffer to append to file.
 * @return 1 on success, or 0 on error.
 */
int file_append(FILE *file, char *buffer);

#endif
