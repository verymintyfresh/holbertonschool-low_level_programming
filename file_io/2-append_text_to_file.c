#include "main.h"

/**
 * append_text_to_file - Appends a file with specified content.
 * @filename: The file to be appended.
 * @text_content: The content to insert into the file.
 *
 * Return: 1 on success, -1 on failure
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int file;
	size_t written;
	size_t bytes;

	if (!filename)
		return (-1);

	file = open(filename, O_WRONLY | O_APPEND);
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
