#include "lists.h"

/**
 * get_dnodeint_at_index - returns an int at a specified index of a list
 * @head: the head of the list
 * @index: the index to return
 * Return: the node at the index position.
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i;

	if (!head)
		return (NULL);

	i = 0;
	while (head->next)
	{
		if (i == index)
			return (head);
		i++;
		head = head->next;
	}

	if (i == index)
		return (head);
	else
		return (NULL);
}
