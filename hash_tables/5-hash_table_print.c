#include "hash_tables.h"
#include <stdio.h>

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table
 *
 * Return: nothing.
 */
void hash_table_print(const hash_table_t *ht)
{
	if (!ht)
	{
		printf("{}\n");
		return;
	}
	else
	{
		printf("{");
		print_helper(ht);
		printf("}\n");
	}
}

/**
 * print_helper - prints the main body of a hash table
 * @ht: the hash table
 * Return: nothing
 */
void print_helper(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *current;
	unsigned long int j;
	int printed;

	i = 0;
	printed = 0;
	while (i < ht->size)
	{
		j = i + 1;
		current = ht->array[i];
		while (current && current->next)
		{
			printf("'%s': '%s', ", current->key, current->value);
			current = current->next;
		}
		if (current)
		{
			printed = 1;
			printf("'%s': '%s'", current->key, current->value);
		}
		while (j + 1 < ht->size)
		{
			if (ht->array[j + 1]) /* more to come */
			{
				if (printed)
					printf(", ");
				i = j;
				break;
			}
			j++;
			break;
		}
		i++;
	}
}
