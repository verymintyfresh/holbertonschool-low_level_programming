#include "lists.h"

/**
 * add_dnodeint - Adds a new node to the beginning of a dlistint_t
 * @head: the current head of the list
 * @n: an integer
 * Return: the new head of the list, or NULL if fail
 */
dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	dlistint_t *new_node;

	new_node = malloc(sizeof(dlistint_t));
	if (!new_node)
		return (NULL);

	new_node->n = n;
	new_node->prev = NULL;
	new_node->next = *head;

	if (*head == NULL)
	{
		*head = new_node;
		return (*head);
	}

	(*head)->prev = new_node;
	*head = new_node;

	return (*head);
}
