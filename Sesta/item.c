#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "list.h"
#include "item.h"

item parseItem(char const* const input)
{
	item ret = {
		.valid = false
	};
	char name[128];
	int amount;
	double price;

	if (sscanf_s(input, " %[^,],%d,%lf", name, 128, &amount, &price) != 3)
		return ret;

	ret.valid = true;
	ret.name = _strdup(name);
	ret.amount = amount;
	ret.price = price;

	return ret;
}