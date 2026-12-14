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

int main()
{ 
	tree* root = insertElement(NULL, 50);
	
	root = insertElement(root, 20);
	root = insertElement(root, 70);
	root = insertElement(root, 60);
	root = insertElement(root, 80);
	root = insertElement(root, 90);
	root = insertElement(root, 10);
	root = insertElement(root, 30);
	root = insertElement(root, 25);
	root = insertElement(root, 85);
	doAllPrints(root);

	root = deleteElement(root, 50);
	root = deleteElement(root, 60);
	doAllPrints(root);

	freeTree(root);
	return 0;
}

void printNumber(int num)
{
	printf("%d\t", num);
}