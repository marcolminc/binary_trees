# 0x1D. C - Binary trees

## Requirements
* Allowed editors: vi, vim, emacs
* All your files will be compiled on Ubuntu 20.04 LTS using gcc, using the options -Wall -Werror -Wextra -pedantic -std=gnu89
* All your files should end with a new line
* A README.md file, at the root of the folder of the project, is mandatory
* Your code should use the Betty style. It will be checked using betty-style.pl and betty-doc.pl
* You are not allowed to use global variables
* No more than 5 functions per file
* You are allowed to use the standard library
* In the following examples, the main.c files are shown as examples. You can use them to test your functions, but you don’t have to push them to your repo (if you do we won’t take them into account). We will use our own main.c files at compilation. Our main.c files might be different from the one shown in the examples
* The prototypes of all your functions should be included in your header file called binary_trees.h
* Don’t forget to push your header file
* All your header files should be include guarded

## Data structures
Use the following data structures and types for binary trees:
### Basic Binary Tree
```C
/**
 * struct binary_tree_s - Binary tree node
 *
 * @n: Integer stored in the node
 * @parent: Pointer to the parent node
 * @left: Pointer to the left child node
 * @right: Pointer to the right child node
 */
struct binary_tree_s
{
    int n;
    struct binary_tree_s *parent;
    struct binary_tree_s *left;
    struct binary_tree_s *right;
};

typedef struct binary_tree_s binary_tree_t;
```
### Binary Search Tree
```C
typedef struct binary_tree_s bst_t;
```
### AVL Tree
```C
typedef struct binary_tree_s avl_t;
```
### Max Binary Heap
```C
typedef struct binary_tree_s heap_t;
```
Note: For tasks 0 to 23 (included), you have to deal with simple binary trees.
They are not BSTs, thus they don't follow any kind of rule.

### Print function
To match the examples in the tasks, we're given this function:
### Binary Search Tree
```C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "binary_trees.h"

/* Original code from http://stackoverflow.com/a/13755911/5184480 */

/**
 * print_t - Stores recursively each level in an array of strings
 *
 * @tree: Pointer to the node to print
 * @offset: Offset to print
 * @depth: Depth of the node
 * @s: Buffer
 *
 * Return: length of printed tree after process
 */
static int print_t(const binary_tree_t *tree, int offset, int depth, char **s)
{
	char b[6];
	int width, left, right, is_left, i;

	if (!tree)
		return (0);
	is_left = (tree->parent && tree->parent->left == tree);
	width = sprintf(b, "(%03d)", tree->n);
	left = print_t(tree->left, offset, depth + 1, s);
	right = print_t(tree->right, offset + left + width, depth + 1, s);
	for (i = 0; i < width; i++)
		s[depth][offset + left + i] = b[i];
	if (depth && is_left)
	{
		for (i = 0; i < width + right; i++)
			s[depth - 1][offset + left + width / 2 + i] = '-';
		s[depth - 1][offset + left + width / 2] = '.';
	}
	else if (depth && !is_left)
	{
		for (i = 0; i < left + width; i++)
			s[depth - 1][offset - width / 2 + i] = '-';
		s[depth - 1][offset + left + width / 2] = '.';
	}
	return (left + width + right);
}

/**
 * _height - Measures the height of a binary tree
 *
 * @tree: Pointer to the node to measures the height
 *
 * Return: The height of the tree starting at @node
 */
static size_t _height(const binary_tree_t *tree)
{
	size_t height_l;
	size_t height_r;

	height_l = tree->left ? 1 + _height(tree->left) : 0;
	height_r = tree->right ? 1 + _height(tree->right) : 0;
	return (height_l > height_r ? height_l : height_r);
}

/**
 * binary_tree_print - Prints a binary tree
 *
 * @tree: Pointer to the root node of the tree to print
 */
void binary_tree_print(const binary_tree_t *tree)
{
	char **s;
	size_t height, i, j;

	if (!tree)
		return;
	height = _height(tree);
	s = malloc(sizeof(*s) * (height + 1));
	if (!s)
		return;
	for (i = 0; i < height + 1; i++)
	{
		s[i] = malloc(sizeof(**s) * 255);
		if (!s[i])
			return;
		memset(s[i], 32, 255);
	}
	print_t(tree, 0, 0, s);
	for (i = 0; i < height + 1; i++)
	{
		for (j = 254; j > 1; --j)
		{
			if (s[i][j] != ' ')
				break;
			s[i][j] = '\0';
		}
		printf("%s\n", s[i]);
		free(s[i]);
	}
	free(s);
}
```
It is used only for visualization purposes. It may not be used during the correction!

## Tasks
1. 0 - New node: write a function that creates a binary tree node
2. 1 - Insert left: write a function that inserts a node as the left-child of another node
3. 2 - Insert right: Write a function that inserts a node as the right-child of another node
4. 3 - Delete: Write a function that deletes an entire binary tree
5. 4 - Is leaf: Write a function that checks if a node is a leaf
6. 5 - Is root: Write a function that checks if a given node is a root
7. 6 - Pre-order traversal: Write a function that goes through a binary tree using pre-order traversal
8. 7 - In-order traversal: Write a function that goes through a binary tree using in-order traversal
9. 8 - Post-order traversal: Write a function that goes through a binary tree using post-order traversal
10. 9 - Height: Write a function that measures the height of a binary tree
11. 10 - Depth: Write a function that measures the depth of a node in a binary tree
12. 11 - Size: Write a function that measures the size of a binary tree
13. 12 - Leaves: Write a function that counts the leaves in a binary tree
14. 13 - Nodes: Write a function that counts the nodes with at least 1 child in a binary tree
15. 14 - Balance factor: Write a function that measures the balance factor of a binary tree
16. 15 - Is full: Write a function that checks if a binary tree is full
17. 16 - Is perfect: Write a function that checks if a binary tree is perfect
18. 17 - Sibling: Write a function that finds the sibling of a node
19. 18 - Uncle: Write a function that finds the uncle of a node
20. 19 - Lowest common ancestor: Write a function that finds the lowest common ancestor of two nodes
21. 20 - Level-order traversal: Write a function that goes through a binary tree using level-order traversal
22. 21 - Is complete: checks if a binary tree is complete
23. 22 - Rotate left: Write a function that performs a left-rotation on a binary tree
24. 23 - Rotate right: Write a function that performs a right-rotation on a binary tree
25. 24 - Is BST: Write a function that checks if a binary tree is a valid Binary Search Tree
26. 

