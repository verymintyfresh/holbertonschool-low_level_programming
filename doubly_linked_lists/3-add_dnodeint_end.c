#include "lists.h"
#include <stdio.h>

/**
 * add_dnodeint_end - Adds a new node to the end of a dlistint_t
 * @head: the current head of the list
 * @n: an integer
 * Return: the address of the new element, or NULL if fail
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new_node;
	dlistint_t *current;

	new_node = malloc(sizeof(dlistint_t));
	if (!new_node)
		return (NULL);

	if (*head == NULL)
	{
		*head = new_node;
		return (*head);
	}

	current = *head;

	while (current->next != NULL)
	{
		printf("Moving from %i to next node.\n", current->n);
		current = current->next;
	}

	printf("Setting up new node (%i) pointing to (%i)\n", n, current->n);
	new_node->n = n;
	new_node->prev = current;
	new_node->next = NULL;
	current->next = new_node;

	return (new_node);
}
