#include "hash_tables.h"

/**
 * hash_table_delete - deletes a hash table
 * @ht: the hash table
 */
void hash_table_delete(hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *current;
	hash_node_t *next;

	if (!ht)
		return;

	i = 0;
	while (i < ht->size)
	{
		current = ht->array[i];
		if (current)
		{
			while (current->next)
			{
				next = current->next;
				free(current->value);
				free(current->key);
				free(current);
				current = next;
			}
			free(current->value);
			free(current->key);
			free(current);
		}
		i++;
	}
	free(ht->array);
	free(ht);
}
