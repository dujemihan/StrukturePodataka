#include <stdlib.h>
#include <stdio.h>

#include "tree.h"

void printNumber(int num);

int main()
{ 
	tree* root = insertTree(NULL, 5);
	
	root = insertTree(root, 2);
	root = insertTree(root, 3);
	root = insertTree(root, 4);
	root = insertTree(root, 7);

	traverseInOrder(root, printNumber);
	fputc('\n', stdout);
	traversePreOrder(root, printNumber);
	fputc('\n', stdout);
	traversePostOrder(root, printNumber);
	fputc('\n', stdout);
	traverseLevelOrder(root, printNumber);
	fputc('\n', stdout);

	printf("2 is at %p\n3 is at %p\n4 is at %p\n",
		findElement(root, 2),
		findElement(root, 3),
		findElement(root, 4));

	freeTree(root);
	return 0;
}

void printNumber(int num)
{
	printf("%d\t", num);
}