#include <stdlib.h>
#include <stdio.h>

#include "tree.h"

struct tree {
	int value;
	int balFactor;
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

static tree* rotateLeft(tree* oldRoot)
{
	tree* newRoot = oldRoot->right;
	tree* orphan = newRoot->left;

	newRoot->left = oldRoot;
	oldRoot->right = orphan;

	return newRoot;
}

static tree* rotateRight(tree* oldRoot)
{
	tree* newRoot = oldRoot->left;
	tree* orphan = newRoot->right;

	newRoot->right = oldRoot;
	oldRoot->left = orphan;

	return newRoot;
}

static tree* fixImbalances(tree* root)
{
	root->balFactor = height(root->left) - height(root->right);
	if (root->balFactor > 1) {
		if (root->left->balFactor >= 0) {
			DEBUG("%d has a left - left case\n", root->value);
			root = rotateRight(root);
		}
		else {
			DEBUG("%d has a left-right case\n", root->value);
			root->left = rotateLeft(root->left);
			root = rotateRight(root);
		}
	}
	else if (root->balFactor < -1) {
		if (root->right->balFactor <= 0) {
			DEBUG("%d has a right-right case\n", root->value);
			root = rotateLeft(root);
		}
		else {
			DEBUG("%d has a right-left case\n", root->value);
			root->right = rotateRight(root->right);
			root = rotateLeft(root);
		}
	}

	return root;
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

	if (value < root->value) {
		root->left = insertElement(root->left, value);
	}
	else {
		root->right = insertElement(root->right, value);
	}
	
	return fixImbalances(root);
}

tree* deleteElement(tree* root, int value)
{
	if (!root)
		return NULL;

	if (value < root->value)
		root->left = deleteElement(root->left, value);
	else if (value > root->value)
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
	return fixImbalances(root);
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

static tree* findMin(tree* root)
{
	if (!root)
		return NULL;

	if (!root->left)
		return root;

	return findMin(root->left);
}

int findMinValue(tree* root)
{
	return findMin(root)->value;
}

tree* findElement(tree* root, int value)
{
	if (!root)
		return NULL;

	if (value == root->value)
		return root;
	else if (value > root->value)
		return findElement(root->right, value);
	else
		return findElement(root->left, value);
}

int traverseInOrder(tree* root, void (callback)(int))
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		callback(root->value);
		return 0;
	}

	traverseInOrder(root->left, callback);
	callback(root->value);
	traverseInOrder(root->right, callback);

	return 0;
}

int traversePreOrder(tree* root, void (callback)(int))
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		callback(root->value);
		return 0;
	}

	callback(root->value);
	traversePreOrder(root->left, callback);
	traversePreOrder(root->right, callback);

	return 0;
}

int traversePostOrder(tree* root, void (callback)(int))
{
	if (!root)
		return 0;

	if (!root->left && !root->right) {
		callback(root->value);
		return 0;
	}

	traversePostOrder(root->left, callback);
	traversePostOrder(root->right, callback);
	callback(root->value);

	return 0;
}

static int executeLevel(tree* root, void (callback)(int), int level)
{
	if (!root)
		return 0;

	if (level == 0)
		callback(root->value);
	else if (level > 0) {
		executeLevel(root->left, callback, level - 1);
		executeLevel(root->right, callback, level - 1);
	}

	return 0;
}

int traverseLevelOrder(tree* root, void (callback)(int))
{
	int h = height(root);

	for (int i = 0; i < h; i++) {
		executeLevel(root, callback, i);
		fputc('\n', stdout);
	}

	return 0;
}