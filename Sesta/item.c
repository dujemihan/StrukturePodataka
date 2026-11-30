#include <stdio.h>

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

	if (sscanf_s(input, "%s, %d, %lf", name, 128, &amount, &price) != 3)
	{
		return ret;
	}

	ret.valid = true;
	ret.name = name;
	ret.amount = amount;
	ret.price = price;

	return ret;
}