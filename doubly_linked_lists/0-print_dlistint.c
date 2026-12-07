#include "lists.h"
#include <stdio.h>

/**
 * print_dlistint - prints all the elements in a dlistint_t
 * @h: the head of the dlist
 * Return: the number of nodes traversed
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t n;

	if (h == NULL)
		return (0);

	n = 0;
	while (h->next != NULL)
	{
		printf("%i\n", h->n);
		n++;
		h = h->next;
	}
	printf("%i\n", h->n);
	n++;

	return (n);
}
