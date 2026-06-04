#ifndef GREEDY_H
#define GREEDY_H

#include "stocks.h"
#include "knapsack.h"

typedef struct {
    int index;
    float fraction;
} GreedyPick;

typedef struct {
    GreedyPick picks[MAX_STOCKS];
    int count;
    int total_cost;
    float total_return;
    int total_risk;
} GreedyResult;

void greedy_fractional(const Stock stocks[], int n, int budget, int risk_cap,
                       GreedyResult *result);

#endif
