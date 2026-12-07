#include "hash_tables.h"

/**
 * hash_table_get - Retrieves a value from a hash table.
 * @ht: the hash table
 * @key: the key to search for
 * Return: the value associated with the key, or NULL if not found
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	
	if (!ht)
		return (NULL);

	if (!strcmp(key, ""))
		return (NULL);

	index = key_index((unsigned char *)key, ht->size);
	if (ht->array[index])
		return (ht->array[index]->value);

	return (NULL);
}
