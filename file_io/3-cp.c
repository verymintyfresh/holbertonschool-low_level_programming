#include "main.h"
#include <stdio.h>

/**
 * main - Entry point of the program
 * @argc: the number of arguments to the program
 * @argv: an array of arguments to the program
 *
 * Return: 0 (success), 97-100 (error code)
 */
int main(int argc, char *argv[])
{
	int from;
	int to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO,
			"Usage: cp file_from file_to\n");
		return (97);
	}
	from = open(argv[1], O_RDONLY);
	if (from == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		return (98);
	}
	to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (to == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't write to %s\n", argv[2]);
		return (99);
	}

	copy_file(to, argv[2], from, argv[1]);

	if (close(from) == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't close fd %d\n", from);
		return (100);
	}
	if (close(to) == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't close fd %d\n", to);
		return (100);
	}

	return (0);
}

/**
 * copy_file - Copies the contents from one file to another
 * @dest: The destination file descriptor
 * @dest_name: The name of the destination file
 * @src: The source file descriptor
 * @src_name: The name of the source file
 *
 * Return: Nothing.
 */
void copy_file(int dest, const char *dest_name, int src, const char *src_name)
{
	char buf[1024];
	ssize_t bytes_read;

	bytes_read = read(src, buf, 1024);
	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", src_name);
		exit(98);
	}
	while (bytes_read == 1024)
	{
		if (write(dest, buf, 1024) == -1)
		{
			dprintf(STDERR_FILENO,
				"Error: Can't write to %s\n", dest_name);
			exit(99);
		}
		bytes_read = read(src, buf, 1024);
		if (bytes_read == -1)
		{
			dprintf(STDERR_FILENO,
				"Error: Can't read from file %s\n", src_name);
			exit(98);
		}
	}
	if (write(dest, buf, bytes_read) == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't write to %s\n", dest_name);
		exit(99);
	}
}
