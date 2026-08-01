#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "loader.h"

double Normalize(double x, double min, double max) {
	return (x - min) / (max - min);
}

void LoadSingleMetric(char *filename, struct item items[], int *count, double min, double max) {
	FILE *fp = fopen(filename, "r");
	char line[256], name[64];
	int id, price, i = 0;
	double score;
	fgets(line, sizeof(line), fp);
	while (fgets(line, sizeof(line), fp) != NULL) {
		sscanf(line, "%d,%[^,],%d,%lf", &id, name, &price, &score);
		strcpy(items[i].name, name);
		items[i].cost = price;
		items[i].value = Normalize(score, min, max);
		i++;
	}
	*count = i;
	fclose(fp);
}

void LoadDualMetric(char *filename, struct item items[], int *count, double min1, double max1, double min2, double max2) {
	FILE *fp = fopen(filename, "r");
	char line[256], name[64];
	int id, price, i = 0;
	double m1, m2;
	fgets(line, sizeof(line), fp);
	while (fgets(line, sizeof(line), fp) != NULL) {
		sscanf(line, "%d,%[^,],%d,%lf,%lf", &id, name, &price, &m1, &m2);
		strcpy(items[i].name, name);
		items[i].cost = price;
		items[i].value = (Normalize(m1, min1, max1) + Normalize(m2, min2, max2)) / 2;
		i++;
	}
	*count = i;
	fclose(fp);
}

void LoadAllCategories(struct item categories[NUM_CATEGORIES][MAX_ITEMS], int category_count[NUM_CATEGORIES]) {
	LoadSingleMetric("data/cpu.csv", categories[0], &category_count[0], 0, 70385);
	LoadSingleMetric("data/gpu.csv", categories[1], &category_count[1], 0, 68246);
	LoadDualMetric("data/memory.csv", categories[2], &category_count[2], 0, 192, 0, 8000);
	LoadDualMetric("data/storage.csv", categories[3], &category_count[3], 0, 8000, 0, 14000);
	LoadDualMetric("data/psu.csv", categories[4], &category_count[4], 0, 1600, 0, 94);
}
