#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * add_node - creates a node and adds it at the beginning of a list
 * @head: pointer to the head of the list
 * @key: the key
 * @value: the value (already duplicated)
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
static int add_node(hash_node_t **head, const char *key, char *value)
{
	hash_node_t *new;

	new = malloc(sizeof(hash_node_t));
	if (new == NULL)
		return (0);

	new->key = strdup(key);
	if (new->key == NULL)
	{
		free(new);
		return (0);
	}

	new->value = value;
	new->next = *head;
	*head = new;

	return (1);
}

/**
 * hash_table_set - adds an element to the hash table
 * @ht: the hash table
 * @key: the key (cannot be an empty string)
 * @value: the value associated with the key (will be duplicated)
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	unsigned long int index;
	char *value_copy;

	if (ht == NULL || ht->array == NULL || key == NULL ||
	    key[0] == '\0' || value == NULL)
		return (0);

	value_copy = strdup(value);
	if (value_copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);

	for (node = ht->array[index]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = value_copy;
			return (1);
		}
	}

	if (!add_node(&ht->array[index], key, value_copy))
	{
		free(value_copy);
		return (0);
	}

	return (1);
}
