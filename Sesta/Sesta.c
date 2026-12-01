#include <stdio.h>
#include <string.h>

#include "list.h"
#include "item.h"
#include "receipt.h"

#define PERROR(e) perror(__FUNCTION__ ": " e)

struct ctx {
	struct tm start;
	struct tm end;
	char* name;
	double total;
	int amount;
};

static int compareDates(receipt const* r1, receipt const* r2, size_t size)
{
	if (r1->date.tm_year != r2->date.tm_year)
		return r1->date.tm_year - r2->date.tm_year;
	if (r1->date.tm_mon != r2->date.tm_mon)
		return r1->date.tm_mon - r2->date.tm_mon;
	return r1->date.tm_mday - r2->date.tm_mday;
}

static void printItem(item* item, void* context)
{
    printf("%s, %d kom, %.2lf\n", item->name, item->amount, item->price);
}

static void printReceipt(receipt* receipt, void* context)
{
	printf("Date: %d-%02d-%02d\n", receipt->date.tm_year, receipt->date.tm_mon, receipt->date.tm_mday);
	traverseList(receipt->articles, NULL, printItem);
}

static void scanItem(item* item, struct ctx* ctx)
{
	if (strcmp(item->name, ctx->name) == 0) {
		ctx->total += item->price * item->amount;
		ctx->amount += item->amount;
	}
}

static void scanReceiptForItem(receipt* receipt, struct ctx* ctx)
{
	traverseList(receipt->articles, ctx, scanItem);
}

int main()
{
	char buffer[512];
	FILE* fp = fopen("receipts.txt", "r");
	if (!fp) {
		PERROR("Couldn't open receipts list");
		return -NO_RECEIPT_LIST;
	}

	node* receipts = newList();
	while (!feof(fp)) {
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

	traverseList(receipts, NULL, printReceipt);

	struct ctx ctx = { 0 };
	printf("Enter article name: ");
	if (!fgets(buffer, 512, stdin)) {
		fprintf(stderr, "Error reading input\n");
		return -1;
	}

	buffer[strcspn(buffer, "\n")] = '\0';
	ctx.name = _strdup(buffer);
	traverseList(receipts, &ctx, scanReceiptForItem);
	printf("Total amount of %s: %d, Total price: %.2lf\n", ctx.name, ctx.amount, ctx.total);
}
