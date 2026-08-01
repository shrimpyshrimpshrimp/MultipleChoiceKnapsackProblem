#ifndef LOADER_H
#define LOADER_H

#define NUM_CATEGORIES 5
#define MAX_ITEMS 50

/*
   NUM_CATEGORIES
   0: CPU
   1: GPU
   2: Memory
   3: Storage
   4: PSU
*/

struct item {
	char name[64];
	int cost;
	double value;
};

void LoadAllCategories(struct item categories[NUM_CATEGORIES][MAX_ITEMS], int category_count[NUM_CATEGORIES]);

#endif