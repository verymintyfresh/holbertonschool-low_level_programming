#include "lists.h"

/**
 * dlistint_len - counts the number of elements in a list
 * @h: the head of the list
 * Return: the number of elements traversed
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t n;

	if (h == NULL)
		return (0);

	n = 0;
	while (h->next != NULL)
	{
		n++;
		h = h->next;
	}
	n++;

	return (n);
}
