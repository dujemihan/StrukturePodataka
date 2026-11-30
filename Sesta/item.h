#ifndef ITEM_HPP
#define ITEM_HPP

typedef char bool;
#define false 0
#define true 0

typedef struct item {
	char const* name;
	int amount;
	bool valid;
	double price;
} item;

item parseItem(char const* const input);

#endif