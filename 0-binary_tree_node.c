#include "binary_trees.h"


/**
 * binary_tree_node - creates a binary tree node
 * @parent: pointer to the parent node of the node to create
 * @value: the value to put in the new node
 * - when created, a node does not have any child
 *
 * Return: a pointer to the new node, NULL otherwise
 */
binary_tree_t *binary_tree_node(binary_tree_t *parent, int value)
{
	binary_tree_t *new;

	new = malloc(sizeof(*new));
	if (new)
	{
		new->left = new->right = NULL;
		new->n = value;
		new->parent = parent;
	}
	return (new);
}
