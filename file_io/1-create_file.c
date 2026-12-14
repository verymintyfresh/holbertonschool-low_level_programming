#include "main.h"

/**
 * create_file - Creates a file with specified content.
 * @filename: The file to be created.
 * @text_content: The content to insert into the file.
 *
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int file;
	size_t written;
	size_t bytes;

	if (!filename)
		return (-1);

	file = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (file == -1)
		return (-1);

	if (!text_content)
	{
		close(file);
		return (1);
	}

	bytes = _strlen(text_content);
	written = write(file, text_content, bytes);
	if (written != bytes)
		return (-1);
	else
		return (1);
}

/**
 * _strlen - Calculates the number of bytes in a char *.
 * @str: The string to calculate.
 *
 * Return: The number of bytes in the char *.
 */
size_t _strlen(const char *str)
{
	size_t bytes;

	bytes = 0;
	while (*str != '\0')
	{
		bytes++;
		str++;
	}

	return (bytes);
}
