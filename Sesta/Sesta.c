#include <stdio.h>
#include <string.h>

#include "list.h"
#include "item.h"
#include "receipt.h"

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
    receipt* receipt = NULL;
    int ret = readReceiptFromFile("racun1.txt", &receipt);
    if (ret)
        return -ret;

    traverseList(receipt->articles, printItem);
}
