#include "main.h"
#include <stdio.h>

/**
 * read_textfile - Copies a file to the standard output
 * @filename: The name of the file
 * @letters: How many letters to read and print
 *
 * Return: the actual number of letters read and printed
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int file;
	ssize_t bytes_printed;
	char *buf;

	if (!filename)
		return (0);

	if (letters == 0)
		return (0);
	
	file = open(filename, O_RDONLY);

	if (file == -1)
		return (0);

	buf = malloc(letters);

	bytes_printed = read(file, buf, letters);
	if (bytes_printed == 0)
		return (0);
	bytes_printed = write(STDOUT_FILENO, buf, bytes_printed);

	close(file);

	return (bytes_printed);

}
