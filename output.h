#ifndef OUTPUT_H
#define OUTPUT_H

#include "stocks.h"
#include "knapsack.h"
#include "greedy.h"

int write_output_json(const char *filename, const Stock stocks[], int n,
                      int budget, int risk_cap,
                      const KnapsackResult *dp_result, const DPTable *dp_table,
                      const GreedyResult *greedy_result,
                      const int dp_selected[], const int greedy_selected_flags[]);

#endif
