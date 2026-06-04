#ifndef KNAPSACK_H
#define KNAPSACK_H

#include "stocks.h"

#define MAX_BUDGET 1000
#define MAX_RISK_SUM 200

typedef struct {
    int indices[MAX_STOCKS];
    int count;
    int total_cost;
    float total_return;
    int total_risk;
} KnapsackResult;

typedef struct {
    float table[MAX_STOCKS + 1][MAX_BUDGET + 1];
    int rows;
    int cols;
} DPTable;

void knapsack_dp(const Stock stocks[], int n, int budget, int risk_cap,
                 KnapsackResult *result, DPTable *dp_table);

#endif
