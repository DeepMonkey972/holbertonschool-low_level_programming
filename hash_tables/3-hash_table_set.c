#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_set - Adds an element to the hash table
 * @ht: The hash table you want to add or update the key/value to
 * @key: The key. Cannot be an empty string
 * @value: The value associated with the key. Must be duplicated.
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	char *cp;
	unsigned long int i;
	hash_node_t *node, *new;

	if (value == NULL || key == NULL || ht == NULL)
		return (0);
	if (key[0] == '\0')
		return (0);
	cp = strdup(value);
	if (cp == NULL)
		return (0);
	i = key_index((const unsigned char *)key, ht->size);
	node = ht->array[i];
	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = cp;
			return (1);
		}
		node = node->next;
	}
	new = malloc(sizeof(hash_node_t));
	if (new == NULL)
	{
		free(cp);
		return (0);
	}
	new->key = strdup(key);
	if (new->key == NULL)
	{
		free(cp);
		free(new);
		return (0);
	}
	new->value = cp;
	new->next = ht->array[i];
	ht->array[i] = new;
	return (1);
}
