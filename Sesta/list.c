#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "item.h"

typedef struct node {
	void* data;
	size_t size;
	node* next;
} node;

node* newNode(void* const data, size_t size) {
	node* newNode = (node*)calloc(1, sizeof(node));

	if (!newNode)
		return NULL;

	newNode->size = size;

	if (size) {
		newNode->data = malloc(size);
		if (!newNode->data) {
			free(newNode);
			return NULL;
		}

		memcpy(newNode->data, data, size);
	}

	return newNode;
}

node* newList()
{
	return newNode(NULL, 0);
}

static int _insertElement(node* after, node* target)
{
	node* temp = after->next;
	after->next = target;
	target->next = temp;
	return 0;
}

int insertElementAsc(node* head, void* const data, size_t size,
	int (compare)(void const *, void const *, size_t))
{
	node* _new = newNode(data, size);

	if (!compare)
		compare = memcmp;

	while (head->next)
	{
		assert(size == head->next->size);

		if (compare(data, head->next->data, size) <= 0)
			break;

		head = head->next;
	}

	if (head->data && ((item*)head->data)->name)
		printf("Inserting %s after %s\n", ((item*)data)->name, ((item*)head->data)->name);
	_insertElement(head, _new);

	return 0;
}

int freeList(node* head)
{
	int n = 0;

	while (head) {
		node* next = head->next;
		free(head->data);
		free(head);
		head = next;
		n++;
	}

	return n;
}

int traverseList(node* head, void (*action)(void*))
{
	int n = 0;

	while (head->next) {
		action(head->next->data);
		head = head->next;
		n++;
	}

	return n;
}