#include <stdio.h>
#include <string.h>

#include "list.h"
#include "item.h"
#include "receipt.h"

#define PERROR(e) perror(__FUNCTION__ ": " e)

static int compareDates(receipt const* r1, receipt const* r2, size_t size)
{
	if (r1->date.tm_year != r2->date.tm_year)
		return r1->date.tm_year - r2->date.tm_year;
	if (r1->date.tm_mon != r2->date.tm_mon)
		return r1->date.tm_mon - r2->date.tm_mon;
	return r1->date.tm_mday - r2->date.tm_mday;
}

static void printItem(item* item)
{
    printf("%s, %d kom, %.2lf\n", item->name, item->amount, item->price);
}

static void printReceipt(receipt* receipt)
{
	printf("Date: %d-%02d-%02d\n", receipt->date.tm_year, receipt->date.tm_mon, receipt->date.tm_mday);
	traverseList(receipt->articles, printItem);
}

int main()
{
	FILE* fp = fopen("receipts.txt", "r");
	if (!fp) {
		PERROR("Couldn't open receipts list");
		return -NO_RECEIPT_LIST;
	}

	node* receipts = newList();
	while (!feof(fp)) {
		char buffer[512];
		if (!fgets(buffer, 512, fp))
			break;
		buffer[strcspn(buffer, "\n")] = '\0';
		receipt* r;
		int err = readReceiptFromFile(buffer, &r);
		if (err) {
			fprintf(stderr, "Error reading receipt %s: %d\n", buffer, err);
		} else {
			insertElementAsc(receipts, r, sizeof(*r), compareDates);
		}
	}

	traverseList(receipts, printReceipt);
}
