#include "lists.h"

/**
 * sum_dlistint - Returns the sum of all data in a dlistint.
 * @head: the head of the list
 * Return: the sum of the data.
 */
int sum_dlistint(dlistint_t *head)
{
	int sum;

	sum = 0;

	if (!head)
		return (sum);

	while (head->next)
	{
		sum += head->n;
		head = head->next;
	}

	sum += head->n;

	return (sum);
}
