#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stocks.h"
#include "knapsack.h"
#include "greedy.h"
#include "output.h"

int main(int argc, char *argv[])
{
    const char *csv_path = "stocks.csv";
    const char *out_path = "output.json";
    int budget = 500;
    int risk_cap = 25;

    if (argc >= 2)
        budget = atoi(argv[1]);
    if (argc >= 3)
        risk_cap = atoi(argv[2]);
    if (argc >= 4)
        csv_path = argv[3];
    if (argc >= 5)
        out_path = argv[4];

    if (budget < 0)
        budget = 0;
    if (budget > MAX_BUDGET)
        budget = MAX_BUDGET;
    if (risk_cap < 0)
        risk_cap = 0;
    if (risk_cap >= MAX_RISK_SUM)
        risk_cap = MAX_RISK_SUM - 1;

    Stock stocks[MAX_STOCKS];
    int n = load_stocks(csv_path, stocks, MAX_STOCKS);
    if (n < 0) {
        fprintf(stderr, "Error: could not read %s\n", csv_path);
        return 1;
    }
    if (n == 0) {
        fprintf(stderr, "Error: no stocks loaded from %s\n", csv_path);
        return 1;
    }

    KnapsackResult dp_result;
    DPTable dp_table;
    knapsack_dp(stocks, n, budget, risk_cap, &dp_result, &dp_table);

    GreedyResult greedy_result;
    greedy_fractional(stocks, n, budget, risk_cap, &greedy_result);

    int dp_selected[MAX_STOCKS] = {0};
    int greedy_flags[MAX_STOCKS] = {0};
    for (int i = 0; i < dp_result.count; i++)
        dp_selected[dp_result.indices[i]] = 1;
    for (int i = 0; i < greedy_result.count; i++)
        greedy_flags[greedy_result.picks[i].index] = 1;

    if (write_output_json(out_path, stocks, n, budget, risk_cap,
                          &dp_result, &dp_table, &greedy_result,
                          dp_selected, greedy_flags) != 0) {
        fprintf(stderr, "Error: could not write %s\n", out_path);
        return 1;
    }

    printf("PortfolioDP optimization complete.\n");
    printf("  Stocks: %d | Budget: $%d | Risk cap: %d\n", n, budget, risk_cap);
    printf("  DP return: %.2f%% | Greedy return: %.2f%%\n",
           dp_result.total_return, greedy_result.total_return);
    printf("  Output: %s\n", out_path);

    return 0;
}
