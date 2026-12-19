#include <stdlib.h>
#include <stdio.h>

#include "tree.h"

void printNumber(int num);

static int doAllPrints(tree* root)
{
	traverseInOrder(root, printNumber);
	fputc('\n', stdout);
	traversePreOrder(root, printNumber);
	fputc('\n', stdout);
	traversePostOrder(root, printNumber);
	fputc('\n', stdout);
	traverseLevelOrder(root, printNumber);
	fputs("------------------------------------\n", stdout);

	return 0;
}

static tree* insert(void)
{
	tree* root = insertElement(NULL, 2);
	root = insertElement(root, 5);
	root = insertElement(root, 7);
	root = insertElement(root, 8);
	root = insertElement(root, 11);
	root = insertElement(root, 1);
	root = insertElement(root, 4);
	root = insertElement(root, 2);
	root = insertElement(root, 3);
	root = insertElement(root, 7);
	return root;
}

int main()
{ 
	tree* root = insert();
	doAllPrints(root);

	replace(root);
	doAllPrints(root);

	freeTree(root);
	return 0;
}

void printNumber(int num)
{
	printf("%d\t", num);
}