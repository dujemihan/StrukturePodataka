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
	double item_total;
	int item_amount;
	double total;
	int receipt_count;
};

static int compareDates(struct tm const* d1, struct tm const* d2)
{
	if (d1->tm_year != d2->tm_year)
		return d1->tm_year - d2->tm_year;
	if (d1->tm_mon != d2->tm_mon)
		return d1->tm_mon - d2->tm_mon;
	return d1->tm_mday - d2->tm_mday;
}

static int isDateInRange(struct tm const* start, struct tm const* end, struct tm const* date)
{
	return compareDates(start, date) <= 0 && compareDates(date, end) <= 0;
}

static int compareReceiptsByDate(receipt const* r1, receipt const* r2, size_t size)
{
	return compareDates(&r1->date, &r2->date);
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
	ctx->total += item->price * item->amount;
	if (strcmp(item->name, ctx->name) == 0) {
		ctx->item_total += item->price * item->amount;
		ctx->item_amount += item->amount;
	}
}

static void scanReceiptForItem(receipt* receipt, struct ctx* ctx)
{
	if (isDateInRange(&ctx->start, &ctx->end, &receipt->date)) {
		ctx->receipt_count++;
		traverseList(receipt->articles, ctx, scanItem);
	}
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
			insertElementAsc(receipts, r, sizeof(*r), compareReceiptsByDate);
		}
	}

	traverseList(receipts, NULL, printReceipt);

	struct ctx ctx = { 0 };
	printf("Enter article name: ");
	if (!fgets(buffer, 512, stdin)) {
		fprintf(stderr, "Error reading input\n");
		return -1;
	}
	printf("Enter start date (YYYY-MM-DD): ");
	fscanf_s(stdin, "%d-%d-%d", &ctx.start.tm_year, &ctx.start.tm_mon, &ctx.start.tm_mday);
	printf("Enter end date (YYYY-MM-DD): ");
	fscanf_s(stdin, "%d-%d-%d", &ctx.end.tm_year, &ctx.end.tm_mon, &ctx.end.tm_mday);

	buffer[strcspn(buffer, "\n")] = '\0';
	ctx.name = _strdup(buffer);
	traverseList(receipts, &ctx, scanReceiptForItem);
	printf("Total amount of %s: %d, Total price: %.2lf\n", ctx.name, ctx.item_amount, ctx.item_total);
	printf("Number of receipts: %d, average receipt total: %.2lf\n", ctx.receipt_count, ctx.receipt_count ? ctx.total / ctx.receipt_count : 0.0);
}
