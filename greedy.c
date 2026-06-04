#include "greedy.h"
#include <stdlib.h>

typedef struct {
    int index;
    float ratio;
} RatioItem;

static int compare_ratio(const void *a, const void *b)
{
    const RatioItem *ra = (const RatioItem *)a;
    const RatioItem *rb = (const RatioItem *)b;
    if (ra->ratio < rb->ratio)
        return 1;
    if (ra->ratio > rb->ratio)
        return -1;
    return 0;
}

static float stock_value(const Stock *s, float fraction)
{
    return (float)s->cost * fraction * s->expected_return / 100.0f;
}

void greedy_fractional(const Stock stocks[], int n, int budget, int risk_cap,
                       GreedyResult *result)
{
    RatioItem items[MAX_STOCKS];
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (stocks[i].cost > 0) {
            items[m].index = i;
            items[m].ratio = stocks[i].expected_return / (float)stocks[i].cost;
            m++;
        }
    }
    qsort(items, (size_t)m, sizeof(RatioItem), compare_ratio);

    result->count = 0;
    result->total_cost = 0;
    result->total_risk = 0;
    float value_sum = 0.0f;

    int rem_budget = budget;
    int rem_risk = risk_cap;

    for (int k = 0; k < m; k++) {
        if (rem_budget <= 0 || rem_risk <= 0)
            break;

        int idx = items[k].index;
        const Stock *st = &stocks[idx];

        float frac_budget = (float)rem_budget / (float)st->cost;
        float frac_risk = (float)rem_risk / (float)st->risk_score;
        float frac = frac_budget < frac_risk ? frac_budget : frac_risk;
        if (frac > 1.0f)
            frac = 1.0f;
        if (frac <= 0.0f)
            continue;

        GreedyPick *pick = &result->picks[result->count++];
        pick->index = idx;
        pick->fraction = frac;

        int used_cost = (int)(st->cost * frac + 0.0001f);
        int used_risk = (int)(st->risk_score * frac + 0.0001f);
        if (used_cost < 1 && frac > 0.0f)
            used_cost = 1;
        if (used_risk < 1 && frac > 0.0f)
            used_risk = 1;

        result->total_cost += used_cost;
        result->total_risk += used_risk;
        value_sum += stock_value(st, frac);
        rem_budget -= used_cost;
        rem_risk -= used_risk;
    }

    if (result->total_cost > 0)
        result->total_return = value_sum / (float)result->total_cost * 100.0f;
    else
        result->total_return = 0.0f;
}
