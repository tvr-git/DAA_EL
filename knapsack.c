#include "knapsack.h"
#include <stdlib.h>
#include <string.h>

static float stock_value(const Stock *s)
{
    return (float)s->cost * s->expected_return / 100.0f;
}

static float weighted_return_pct(int total_cost, float value_sum)
{
    if (total_cost <= 0)
        return 0.0f;
    return value_sum / (float)total_cost * 100.0f;
}

static size_t idx3(int i, int b, int rk, int budget, int max_risk_dim)
{
    return (size_t)i * (size_t)(budget + 1) * (size_t)(max_risk_dim + 1)
         + (size_t)b * (size_t)(max_risk_dim + 1) + (size_t)rk;
}

void knapsack_dp(const Stock stocks[], int n, int budget, int risk_cap,
                 KnapsackResult *result, DPTable *dp_table)
{
    int max_risk_dim = risk_cap;
    if (max_risk_dim >= MAX_RISK_SUM)
        max_risk_dim = MAX_RISK_SUM - 1;

    size_t cells = (size_t)(n + 1) * (size_t)(budget + 1) * (size_t)(max_risk_dim + 1);
    float *dp = (float *)calloc(cells, sizeof(float));
    int *take = (int *)calloc(cells, sizeof(int));
    if (!dp || !take) {
        free(dp);
        free(take);
        result->count = 0;
        result->total_cost = 0;
        result->total_risk = 0;
        result->total_return = 0.0f;
        return;
    }

    for (int i = 1; i <= n; i++) {
        const Stock *st = &stocks[i - 1];
        int c = st->cost;
        int r = st->risk_score;
        float v = stock_value(st);

        for (int b = 0; b <= budget; b++) {
            for (int rk = 0; rk <= max_risk_dim; rk++) {
                size_t cur = idx3(i, b, rk, budget, max_risk_dim);
                size_t prev = idx3(i - 1, b, rk, budget, max_risk_dim);
                dp[cur] = dp[prev];
                take[cur] = 0;

                if (c <= b && r <= rk) {
                    size_t from = idx3(i - 1, b - c, rk - r, budget, max_risk_dim);
                    float cand = dp[from] + v;
                    if (cand > dp[cur]) {
                        dp[cur] = cand;
                        take[cur] = 1;
                    }
                }
            }
        }
    }

    if (dp_table) {
        dp_table->rows = n + 1;
        dp_table->cols = budget + 1;
        for (int i = 0; i <= n; i++) {
            for (int w = 0; w <= budget; w++) {
                size_t cell = idx3(i, w, max_risk_dim, budget, max_risk_dim);
                dp_table->table[i][w] = dp[cell];
            }
        }
    }

    result->count = 0;
    result->total_cost = 0;
    result->total_risk = 0;
    float value_sum = 0.0f;

    int b = budget;
    int rk = max_risk_dim;
    for (int i = n; i >= 1; i--) {
        size_t cell = idx3(i, b, rk, budget, max_risk_dim);
        if (take[cell]) {
            result->indices[result->count++] = i - 1;
            const Stock *st = &stocks[i - 1];
            result->total_cost += st->cost;
            result->total_risk += st->risk_score;
            value_sum += stock_value(st);
            b -= st->cost;
            rk -= st->risk_score;
        }
    }

    result->total_return = weighted_return_pct(result->total_cost, value_sum);

    free(dp);
    free(take);
}
