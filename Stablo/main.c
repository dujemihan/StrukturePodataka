#include <stdlib.h>
#include <stdio.h>

#include "tree.h"

void printNumber(int num);

int main()
{ 
	tree* root = insertTree(NULL, 50);
	
	root = insertTree(root, 20);
	root = insertTree(root, 70);
	root = insertTree(root, 60);
	root = insertTree(root, 80);
	root = insertTree(root, 90);
	root = insertTree(root, 10);
	root = insertTree(root, 30);
	root = insertTree(root, 25);
	root = insertTree(root, 85);

	traverseInOrder(root, printNumber);
	fputc('\n', stdout);
	traversePreOrder(root, printNumber);
	fputc('\n', stdout);
	traversePostOrder(root, printNumber);
	fputc('\n', stdout);
	traverseLevelOrder(root, printNumber);

	freeTree(root);
	return 0;
}

void printNumber(int num)
{
	printf("%d\t", num);
}