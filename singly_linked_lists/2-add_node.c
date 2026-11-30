#include "lists.h"
#include <string.h>
#include <stdio.h>

/**
 * add_node - Adds a node to the start of a linked list
 * @head: pointer to the current head of the list
 * @str: new string to add into the list
 * Return: the new list
 */
list_t *add_node(list_t **head, const char *str)
{
	list_t *new;

	new = malloc(sizeof(list_t));
	if (new == NULL)
		return (NULL);

	new->str = strdup(str);
	new->len = strlen(str);
	new->next = *head;

	*head = new;
	
	return (new);
}
