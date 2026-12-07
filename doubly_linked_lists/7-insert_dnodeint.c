#include "lists.h"

/**
 * insert_dnodeint_at_index - Inserts a new node into a list.
 * @h: the head of the list
 * @idx: the position to add the new node
 * @n: the data to store.
 * Return: address of the new node, or NULL if failed
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *new_node;

	new_node = malloc(sizeof(dlistint_t));
	if (!new_node)
		return (NULL);

	new_node->n = n;
	new_node->prev = NULL;
	new_node->next = NULL;

	if (!(*h)) /* no list yet, head == NULL */
	{
		if (idx == 0)
		{
			*h = new_node;
			return (*h);
		}
		else
			return (NULL);
	}

	/* we're good to go */
	return (definitely_add_node(h, idx, new_node));
}

dlistint_t *definitely_add_node(dlistint_t **h,
				unsigned int idx, dlistint_t *new_node)
{
	dlistint_t *current;
	unsigned int i;

	i = 0;
	current = *h;
	while (current->next != NULL)
	{
		if (idx == i)
		{
			(current->prev)->next = new_node;
			new_node->prev = current->prev;
			new_node->next = current;
			current->prev = new_node;
			return (new_node);
		}
		i++;
		current = current->next;
	}
	if (idx == i)
	{
		new_node->next = current;
		current->prev = new_node;
		*h = new_node;
		return (new_node);
	}

	return (NULL);
}
