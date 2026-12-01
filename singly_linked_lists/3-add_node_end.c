#include "lists.h"
#include <string.h>
#include <stdio.h>

/**
 * add_node_end - Adds a node to the start of a linked list
 * @head: pointer to the current head of the list
 * @str: new string to add into the list
 * Return: the new list
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new;
	list_t *end;

	new = malloc(sizeof(list_t));
	if (new == NULL)
		return (NULL);

	new->str = strdup(str);
	new->len = _strlen(str);
	new->next = NULL;

	if (*head == NULL)
	{
		printf("Empty list, storing at %p -> %p\n", (void *)new, (void *)new->next);
		*head = new;
		return (*head);
	}
	
	end = *head;
	while (end->next != NULL)
	{
		end = end->next;
	}
	end->next = new;

	return (*head);
}

/**
 * _strlen - Returns the length of a string
 * @str: the string
 * Return: the length of str
 */
size_t _strlen(const char *str)
{
	size_t i;

	i = 0;
	while (*str != '\0')
	{
		i++;
		str++;
	}

	return (i);
}
