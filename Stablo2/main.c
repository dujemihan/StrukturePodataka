#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "tree.h"

void printNumber(int num, FILE* stream);
int doAllPrints(tree* root);
int randInt(int min, int max);
tree* insert(void);

int main()
{
	FILE* fp;
	int err;

	srand(time(0));

	tree* root = insert();
	doAllPrints(root);
	err = fopen_s(&fp, "original.txt", "w");
	if (err) {
		perror("fopen");
		freeTree(root);
		return -err;
	}
	traverseInOrder(root, fp, printNumber);
	fclose(fp);

	replace(root);
	doAllPrints(root);
	err = fopen_s(&fp, "replaced.txt", "w");
	if (err) {
		perror("fopen");
		freeTree(root);
		return -err;
	}
	traverseInOrder(root, fp, printNumber);
	fclose(fp);

	freeTree(root);
	return 0;
}

static void printNumber(int num, FILE* stream)
{
	fprintf(stream, "%d\t", num);
}

static int doAllPrints(tree* root)
{
	traverseInOrder(root, stdout, printNumber);
	fputc('\n', stdout);
	traversePreOrder(root, stdout, printNumber);
	fputc('\n', stdout);
	traversePostOrder(root, stdout, printNumber);
	fputc('\n', stdout);
	traverseLevelOrder(root, stdout, printNumber);
	fputs("------------------------------------\n", stdout);

	return 0;
}

static int randInt(int min, int max)
{
	return rand() % (max - min + 1) + min;
}

static tree* insert(void)
{
	tree* root = insertElement(NULL, randInt(10, 90));

	for (int i = 0; i < 10; i++) {
		root = insertElement(root, randInt(10, 90));
	}

	return root;
}
