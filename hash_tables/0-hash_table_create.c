#include "hash_tables.h"

/**
 * hash_table_create - creates a specified size of hash table
 * @size: the size of the hash table
 * Return: pointer to the new hash table
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_node_t **array;
	hash_table_t *new_table;

	array = malloc(sizeof(hash_node_t *) * size);
	if (!array)
		return (NULL);
	new_table = malloc(sizeof(hash_table_t));
	if (!new_table)
		return (NULL);

	new_table->size = size;
	new_table->array = array;

	return (new_table);
}
