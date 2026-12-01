#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "list.h"
#include "item.h"
#include "receipt.h"

#define PERROR(e) perror(__FUNCTION__ ": " e)

static int compareArticle(item const* a1, item const* a2, size_t size)
{
	return strcmp(a1->name, a2->name);
}

int readReceiptFromFile(char const* const filename, receipt** ret)
{
	FILE* fp;

	errno_t err = fopen_s(&fp, filename, "r");
	if (err)
	{
		PERROR("Failed to read receipt");
		return err;
	}

	char buffer[512];

	if (fgets(buffer, 512, fp) == NULL) {
		printf("Racun nije u valjanom formatu");
		return INVALID_RECEIPT_FORMAT;
	}

	struct tm date = { 0 };
	if (sscanf_s(buffer, "%d-%d-%d", &date.tm_year, &date.tm_mon, &date.tm_mday) != 3) {
		fprintf(stderr, "Datum nije u valjanom formatu\n");
		return INVALID_RECEIPT_FORMAT;
	}

	*ret = calloc(1, sizeof(**ret));
	(*ret)->date = date;
	(*ret)->articles = newList();

	while (fgets(buffer, 512, fp) != NULL) {
		item item = parseItem(buffer);
		if (!item.valid) {
			fprintf(stderr, "Nevaljan artikl: %s\n", buffer);
			continue;
		}

		insertElementAsc((*ret)->articles, &item, sizeof(item), compareArticle);
	}

	return 0;
}