#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - deletes the node at index index of a dlistint_t
 * @head: pointer to the head of the list
 * @index: index of the node to delete
 * Return: 1 if it succeeded, -1 if it failed
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *tmp = *head;
	dlistint_t *old;
	unsigned int i;

	if (*head == NULL)
		return (-1);
	if (index == 0)
	{
		old = *head;
		*head = (*head)->next;
		if (*head != NULL)
			(*head)->prev = NULL;
		free(old);
		return (1);
	}
	for (i = 0; i < index && tmp != NULL; i++)
	{
		tmp = tmp->next;
		if (tmp == NULL)
			return (-1);
	}
	old = tmp;
	if (old->prev != NULL)
		old->prev->next = old->next;
	if (old->next != NULL)
		old->next->prev = old->prev;
	free(old);
	return (1);
}
