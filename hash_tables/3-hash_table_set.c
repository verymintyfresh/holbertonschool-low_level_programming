#include "hash_tables.h"

/**
 * hash_table_set - stores a key/value pair in a hash table
 * @ht: the hash table
 * @key: the key
 * @value: the value
 * Return: 1 (success), 0 (failure)
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *new_kv;

	if (!strcmp(key, ""))
		return (0); /* key cannot be blank */

	if (!ht) /* no hash table */
		return (0);

	new_kv = malloc(sizeof(hash_node_t));
	if (!new_kv)
		return (0);

	new_kv->key = strdup(key);
	new_kv->value = strdup(value);
	new_kv->next = NULL;

	index = key_index((unsigned char *)key, ht->size);

	/*
	 * if (ht->array[index])
	 *	new_kv->next = ht->array[index];
	 */

	ht->array[index] = new_kv;
	return (1);
}
