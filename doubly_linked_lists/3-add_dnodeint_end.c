#include "lists.h"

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

	new_node->n = n;
	new_node->next = NULL;
	new_node->prev = NULL;
	
	if (*head == NULL)
	{
		*head = new_node;
		return (*head);
	}

	current = *head;

	while (current->next != NULL)
		current = current->next;

	new_node->prev = current;
	current->next = new_node;

	return (new_node);
}
