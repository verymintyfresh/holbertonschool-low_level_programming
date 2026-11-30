#include "lists.h"

/**
 * list_len - Returns the number of elements of a linked list
 * @h: the head of the list
 * Return: the number of elements of the list
 */
size_t list_len(const list_t *h)
{
	size_t i;

	i = 0;
	while (h != NULL)
	{
		i++;
		h = h->next;
	}

	return (i);
}
