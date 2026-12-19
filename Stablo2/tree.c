#include <stdlib.h>
#include <stdio.h>

#include "tree.h"

struct tree {
	int value;
	tree* left;
	tree* right;
};

static int height(tree* root)
{
	if (!root)
		return 0;

	if (!root->left && !root->right)
		return 1;

	return 1 + max(height(root->left), height(root->right));
}

tree* insertElement(tree* root, int value)
{
	if (!root) {
		DEBUG("Inserting %d\n", value);
		root = calloc(1, sizeof(*root));
		if (!root)
			return NULL;
		root->value = value;
		return root;
	}

	if (value >= root->value) {
		root->left = insertElement(root->left, value);
	}
	else {
		root->right = insertElement(root->right, value);
	}
	
	return root;
}

tree* deleteElement(tree* root, int value)
{
	if (!root)
		return NULL;

	if (value > root->value)
		root->left = deleteElement(root->left, value);
	else if (value < root->value)
		root->right = deleteElement(root->right, value);
	else {
		if (!root->left) {
			DEBUG("Deleting %d\n", root->value);
			tree* right = root->right;
			free(root);
			return right;
		}
		else if (!root->right) {
			DEBUG("Deleting %d\n", root->value);
			tree* left = root->left;
			free(root);
			return left;
		}

		tree* successor = root->right;
		while (successor->left)
			successor = successor->left;

		root->value = successor->value;
		root->right = deleteElement(root->right, successor->value);
	}
	return root;
}

tree* freeTree(tree* root)
{
	if (!root)
		return NULL;

	if (!root->left && !root->right) {
		DEBUG("Freeing %d\n", root->value);
		free(root);
		return NULL;
	}

	freeTree(root->left);
	freeTree(root->right);
	DEBUG("Freeing %d\n", root->value);
	free(root);
	return NULL;
}

tree* findElement(tree* root, int value)
{
	if (!root)
		return NULL;

	if (value == root->value)
		return root;
	else if (value < root->value)
		return findElement(root->right, value);
	else
		return findElement(root->left, value);
}

int traverseInOrder(tree* root, void* ctx, void (callback)(int, void*))
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		callback(root->value, ctx);
		return 0;
	}

	traverseInOrder(root->left, ctx, callback);
	callback(root->value, ctx);
	traverseInOrder(root->right, ctx, callback);

	return 0;
}

int traversePreOrder(tree* root, void* ctx, void (callback)(int, void*))
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		callback(root->value, ctx);
		return 0;
	}

	callback(root->value, ctx);
	traversePreOrder(root->left, ctx, callback);
	traversePreOrder(root->right, ctx, callback);

	return 0;
}

int traversePostOrder(tree* root, void* ctx, void (callback)(int, void*))
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		callback(root->value, ctx);
		return 0;
	}

	traversePostOrder(root->left, ctx, callback);
	traversePostOrder(root->right, ctx, callback);
	callback(root->value, ctx);

	return 0;
}

static int executeLevel(tree* root, void* ctx, void (callback)(int, void*), int level)
{
	if (!root)
		return 0;

	if (level == 0)
		callback(root->value, ctx);
	else if (level > 0) {
		executeLevel(root->left, ctx, callback, level - 1);
		executeLevel(root->right, ctx, callback, level - 1);
	}

	return 0;
}

int traverseLevelOrder(tree* root, void* ctx, void (callback)(int, void*))
{
	int h = height(root);

	for (int i = 0; i < h; i++) {
		executeLevel(root, ctx, callback, i);
		fputc('\n', stdout);
	}

	return 0;
}

int replace(tree* root)
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		int tmp = root->value;
		root->value = 0;
		return tmp;
	}

	int tmp = root->value, newVal = 0;

	newVal += replace(root->left);
	if (root->left)
		newVal += root->left->value;

	newVal += replace(root->right);
	if (root->right)
		newVal += root->right->value;

	root->value = newVal;
	return tmp;
}