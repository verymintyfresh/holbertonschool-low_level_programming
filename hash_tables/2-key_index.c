#include "hash_tables.h"

/**
 * key_index - returns the index of a key
 * @key: a string
 * @size: the size of the array in the hash table
 * Return: the index to store the key/value pair
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;

	hash = hash_djb2(key);
	return (hash % size);
}
