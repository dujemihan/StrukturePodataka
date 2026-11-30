#ifndef LIST_HPP
#define LIST_HPP

typedef struct node node;

node* newNode(void* const data, size_t size);
node* newList();
int insertElementAsc(node* head, void* const data, size_t size,
	int (compare)(void const*, void const*, size_t));
int traverseList(node* head, void (*action)(void*));

#endif