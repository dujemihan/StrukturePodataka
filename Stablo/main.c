#include <stdlib.h>
#include <stdio.h>

#include "tree.h"

int main()
{ 
	tree* root = insertTree(NULL, 5);
	
	root = insertTree(root, 2);
	root = insertTree(root, 3);
	root = insertTree(root, 7);

	printf("2 is at %p\n3 is at %p\n4 is at %p\n",
		findElement(root, 2),
		findElement(root, 3),
		findElement(root, 4));

	freeTree(root);
	return 0;
}