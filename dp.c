#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "loader.h"

struct item categories[NUM_CATEGORIES][MAX_ITEMS];
int category_count[NUM_CATEGORIES];

int best_choice[NUM_CATEGORIES];

int budget = 300000;
double best_value = 0.0;

void DP() {
    double (*table)[budget + 1] = malloc((NUM_CATEGORIES + 1) * sizeof(*table));
    int (*history_item)[budget + 1] = malloc((NUM_CATEGORIES + 1) * sizeof(*history_item));
    int (*history_prev_cost)[budget + 1] = malloc((NUM_CATEGORIES + 1) * sizeof(*history_prev_cost));

    if (!table || !history_item || !history_prev_cost) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for (int i = 0; i <= NUM_CATEGORIES; i++) {
        for (int w = 0; w <= budget; w++) {
            table[i][w] = -1.0;
        }
    }
    table[0][0] = 0.0;

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        for (int w = 0; w <= budget; w++) {
            if (table[i][w] < 0.0) continue;

            for (int k = 0; k < category_count[i]; k++) {
                int next_cost = w + categories[i][k].cost;
                double next_value = table[i][w] + categories[i][k].value;

                if (next_cost <= budget && next_value > table[i + 1][next_cost]) {
                    table[i + 1][next_cost] = next_value;
                    history_item[i + 1][next_cost] = k;
                    history_prev_cost[i + 1][next_cost] = w;
                }
            }
        }
    }

    int best_cost = 0;
    best_value = -1.0; 
    
    for (int w = 0; w <= budget; w++) {
        if (table[NUM_CATEGORIES][w] > best_value) {
            best_value = table[NUM_CATEGORIES][w];
            best_cost = w;
        }
    }

    for (int i = NUM_CATEGORIES; i > 0; i--) {
        best_choice[i - 1] = history_item[i][best_cost];
        best_cost = history_prev_cost[i][best_cost]; 
    }

    free(table);
    free(history_item);
    free(history_prev_cost);
}

int main(void) {
    clock_t start, end;
    double elapsed;

    LoadAllCategories(categories, category_count);

    start = clock();
    DP();
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time: %f seconds\n", elapsed);
    printf("Best value: %f\n", best_value);

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("Category %d: %s\n", i, categories[i][best_choice[i]].name);
    }

    return 0;
}
