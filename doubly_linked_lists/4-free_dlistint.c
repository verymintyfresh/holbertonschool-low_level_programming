#include "lists.h"

/**
 * free_dlistint - Frees a doubly linked list.
 * @head: the head of the list.
 * Return: nothing.
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *current;
	dlistint_t *next;

	if (!head)
		return;
	
	current = head;
	while (current->next)
	{
		next = current->next;
		free(current);
		current = next;
	}

	free(current);
}
