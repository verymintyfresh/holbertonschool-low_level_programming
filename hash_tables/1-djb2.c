#include "hash_tables.h"

/**
 * hash_djb2 - calculates the djb2 hash of a string
 * @str: the string
 * Return: the djb2 hash of the string
 */
unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash;
	int c;

	hash = 5381;
	while ((c = *str++))
	{
		hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
	}
	return (hash);
}
