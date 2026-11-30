#pragma once

#include <time.h>

#include "list.h"

typedef struct receipt {
	struct tm date;
	node* articles;
} receipt;

int readReceiptFromFile(char const* const filename, receipt** ret);