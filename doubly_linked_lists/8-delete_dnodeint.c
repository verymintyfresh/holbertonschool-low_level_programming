#include "lists.h"

/**
 * delete_dnodeint_at_index - Deletes a node from a list.
 * @head: the head of the list
 * @index: the position to delete
 * Return: 1 (success), -1 (failure)
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	unsigned int i;
	dlistint_t *current;

	if (!(*head)) /* no list yet, head == NULL */
		return (-1);

	current = *head;
	if (index == 0)
	{
		if (current->next)
			(current->next)->prev = NULL;
		*head = current->next;
		free(current);
		return (1);
	}

	i = 0;
	while (current->next)
	{
		if (index == i)
		{
			(current->next)->prev = current->prev;
			(current->prev)->next = current->next;
			free(current);
			return (1);
		}
		current = current->next;
		i++;
	}
	if (index == i) /* end of list */
	{
		(current->prev)->next = NULL;
		free(current);
		return (1);
	}

	return (-1);
}

dlistint_t *definitely_add_node(dlistint_t **h,
				unsigned int idx, dlistint_t *new_node)
{
	dlistint_t *current;
	unsigned int i;

	if (idx == 0)
	{
		(*h)->prev = new_node;
		new_node->next = *h;
		*h = new_node;
		return (new_node);
	}

	i = 1;
	current = *h;
	while (current->next != NULL)
	{
		if (idx == i)
		{
			new_node->prev = current;
			new_node->next = current->next;
			(current->next)->prev = new_node;
			current->next = new_node;
			return (new_node);
		}
		i++;
		current = current->next;
	}
	if (idx == i) /* end of list */
	{
		new_node->prev = current;
		current->next = new_node;
		return (new_node);
	}

	return (NULL);
}
