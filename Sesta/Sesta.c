#include <stdio.h>
#include <string.h>

#include "list.h"
#include "item.h"

#define PERROR(e) perror(__FUNCTION__ ": " e)

typedef int (*compare)(const void*, const void*, size_t);
static int compareArticle(item const* a1, item const* a2, size_t size)
{
    return strcmp(a1->name, a2->name);
}

static void printItem(item* item)
{
    printf("%s, %d kom, %.2lf\n", item->name, item->amount, item->price);
}

int main()
{
    node* items = newList();

    item itemA = {
        .name = "Posebna",
        .amount = 1,
        .price = 2.99
    };
    item itemB = {
        .name = "Gauda",
        .amount = 3,
        .price = 9.99
    };
    item itemC = {
        .name = "ABC sir",
        .amount = 1,
        .price = 0.79
    };

    compare comparator = compareArticle;
    insertElementAsc(items, &itemA, sizeof(itemA), comparator);
    insertElementAsc(items, &itemB, sizeof(itemB), comparator);
    insertElementAsc(items, &itemC, sizeof(itemC), comparator);

    traverseList(items, printItem);
}
