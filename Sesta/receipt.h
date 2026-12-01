#pragma once

#include <time.h>

#include "list.h"

#define INVALID_RECEIPT_FORMAT (-1)
#define NO_RECEIPT_LIST	(-2)

typedef struct receipt {
	struct tm date;
	node* articles;
} receipt;

int readReceiptFromFile(char const* const filename, receipt** ret);