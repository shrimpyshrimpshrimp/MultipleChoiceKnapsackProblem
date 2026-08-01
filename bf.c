#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "loader.h"

struct item categories[NUM_CATEGORIES][MAX_ITEMS];
int category_count[NUM_CATEGORIES];

int current_choice[NUM_CATEGORIES];
int best_choice[NUM_CATEGORIES];

int budget = 300000;
double best_value = 0.0;

void BruteForce(int cat, int cost_sum, double value_sum) {
	if (cat == NUM_CATEGORIES) {
		if (cost_sum <= budget && value_sum > best_value) {
			best_value = value_sum;
			memcpy(best_choice, current_choice, sizeof(current_choice));
		}
		return;
	}
	int i;
	for (i = 0; i < category_count[cat]; i++) {
		current_choice[cat] = i;
		BruteForce(cat + 1, cost_sum + categories[cat][i].cost, value_sum + categories[cat][i].value);
	}
}

int main(void) {
	clock_t start, end;
	double elapsed;

	LoadAllCategories(categories, category_count);

	start = clock();
	BruteForce(0, 0, 0.0);
	end = clock();
	elapsed = (double)(end - start) / CLOCKS_PER_SEC;

	printf("Time: %f seconds\n", elapsed);
	printf("Best value: %f\n", best_value);

	int i;
	for (i = 0; i < NUM_CATEGORIES; i++)
		printf("Category %d: %s\n", i, categories[i][best_choice[i]].name);

	return 0;
}