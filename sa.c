#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "loader.h"

#define COOL_RATE 0.9999

struct item categories[NUM_CATEGORIES][MAX_ITEMS];
int category_count[NUM_CATEGORIES];
int budget = 300000;

int choice[NUM_CATEGORIES];
int best_choice[NUM_CATEGORIES];
double best_value = -1;

double EvaluateCost(int c[]) {
	int cat, sum = 0;
	for (cat = 0; cat < NUM_CATEGORIES; cat++)
		sum += categories[cat][c[cat]].cost;
	return sum;
}

double EvaluateValue(int c[]) {
	int cat;
	double sum = 0;
	for (cat = 0; cat < NUM_CATEGORIES; cat++)
		sum += categories[cat][c[cat]].value;
	return sum;
}

double Score(int c[]) {
	if (EvaluateCost(c) > budget) return -1;
	return EvaluateValue(c);
}

void InitialSolution(void) {
	int cat;
	srand((unsigned int)time(NULL));
	for (cat = 0; cat < NUM_CATEGORIES; cat++)
		choice[cat] = rand() % category_count[cat];
}

void SimulatedAnnealing(void) {
	double temp;
	for (temp = 1000.0; temp > 0.01; temp *= COOL_RATE) {
		int cat = rand() % NUM_CATEGORIES;
		int old_item = choice[cat];
		int new_item = rand() % category_count[cat];

		double old_score = Score(choice);
		choice[cat] = new_item;
		double new_score = Score(choice);

		double rnd = (double)rand() / RAND_MAX;
		double prob = exp((new_score - old_score) / temp);

		if (new_score >= old_score || prob > rnd) {
			if (new_score > best_value) {
				best_value = new_score;
				memcpy(best_choice, choice, sizeof(choice));
			}
		} else {
			choice[cat] = old_item;
		}
	}
}

int main(void) {
	clock_t start, end;
	int i;

	LoadAllCategories(categories, category_count);
	InitialSolution();

	start = clock();
	SimulatedAnnealing();
	end = clock();

	printf("Time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
	printf("Best value: %f\n", best_value);
	for (i = 0; i < NUM_CATEGORIES; i++)
		printf("Category %d: %s\n", i, categories[i][best_choice[i]].name);

	return 0;
}
