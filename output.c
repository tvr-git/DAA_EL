#include "output.h"
#include <stdio.h>
#include <string.h>

static void write_escaped_string(FILE *fp, const char *s)
{
    fputc('"', fp);
    for (; *s; s++) {
        if (*s == '"' || *s == '\\')
            fputc('\\', fp);
        fputc(*s, fp);
    }
    fputc('"', fp);
}

static void write_stock_object(FILE *fp, const Stock *st, int selected, float fraction)
{
    fprintf(fp, "{");
    write_escaped_string(fp, "name");
    fprintf(fp, ":");
    write_escaped_string(fp, st->name);
    fprintf(fp, ",");
    write_escaped_string(fp, "ticker");
    fprintf(fp, ":");
    write_escaped_string(fp, st->ticker);
    fprintf(fp, ",\"cost\":%d,\"expected_return\":%.2f,\"risk_score\":%d,",
            st->cost, st->expected_return, st->risk_score);
    write_escaped_string(fp, "sector");
    fprintf(fp, ":");
    write_escaped_string(fp, st->sector);
    fprintf(fp, ",\"selected\":%s", selected ? "true" : "false");
    if (fraction >= 0.0f && fraction < 1.0f)
        fprintf(fp, ",\"fraction\":%.4f", fraction);
    else if (fraction > 1.0f)
        fprintf(fp, ",\"fraction\":%.4f", fraction);
    fprintf(fp, "}");
}

int write_output_json(const char *filename, const Stock stocks[], int n,
                      int budget, int risk_cap,
                      const KnapsackResult *dp_result, const DPTable *dp_table,
                      const GreedyResult *greedy_result,
                      const int dp_selected[], const int greedy_selected_flags_unused[])
{
    (void)greedy_selected_flags_unused;

    FILE *fp = fopen(filename, "w");
    if (!fp)
        return -1;

    fprintf(fp, "{\n");
    fprintf(fp, "  \"budget\": %d,\n", budget);
    fprintf(fp, "  \"risk_cap\": %d,\n", risk_cap);

    fprintf(fp, "  \"dp_result\": {\n");
    fprintf(fp, "    \"selected_stocks\": [");
    for (int i = 0; i < dp_result->count; i++) {
        if (i > 0)
            fprintf(fp, ",");
        int idx = dp_result->indices[i];
        write_escaped_string(fp, stocks[idx].ticker);
    }
    fprintf(fp, "],\n");
    fprintf(fp, "    \"total_cost\": %d,\n", dp_result->total_cost);
    fprintf(fp, "    \"total_return\": %.4f,\n", dp_result->total_return);
    fprintf(fp, "    \"total_risk\": %d\n", dp_result->total_risk);
    fprintf(fp, "  },\n");

    fprintf(fp, "  \"greedy_result\": {\n");
    fprintf(fp, "    \"selected_stocks\": [");
    for (int i = 0; i < greedy_result->count; i++) {
        if (i > 0)
            fprintf(fp, ",");
        int idx = greedy_result->picks[i].index;
        fprintf(fp, "{");
        write_escaped_string(fp, "ticker");
        fprintf(fp, ":");
        write_escaped_string(fp, stocks[idx].ticker);
        fprintf(fp, ",\"fraction\":%.4f}", greedy_result->picks[i].fraction);
    }
    fprintf(fp, "],\n");
    fprintf(fp, "    \"total_cost\": %d,\n", greedy_result->total_cost);
    fprintf(fp, "    \"total_return\": %.4f,\n", greedy_result->total_return);
    fprintf(fp, "    \"total_risk\": %d\n", greedy_result->total_risk);
    fprintf(fp, "  },\n");

    fprintf(fp, "  \"dp_table\": {\n");
    fprintf(fp, "    \"rows\": %d,\n", dp_table->rows);
    fprintf(fp, "    \"cols\": %d,\n", dp_table->cols);
    fprintf(fp, "    \"data\": [\n");
    for (int i = 0; i < dp_table->rows; i++) {
        fprintf(fp, "      [");
        for (int w = 0; w < dp_table->cols; w++) {
            if (w > 0)
                fprintf(fp, ",");
            fprintf(fp, "%.2f", dp_table->table[i][w]);
        }
        fprintf(fp, "]%s\n", i < dp_table->rows - 1 ? "," : "");
    }
    fprintf(fp, "    ]\n");
    fprintf(fp, "  },\n");

    fprintf(fp, "  \"all_stocks\": [\n");
    for (int i = 0; i < n; i++) {
        float frac = -1.0f;
        for (int g = 0; g < greedy_result->count; g++) {
            if (greedy_result->picks[g].index == i) {
                frac = greedy_result->picks[g].fraction;
                break;
            }
        }
        fprintf(fp, "    ");
        write_stock_object(fp, &stocks[i], dp_selected[i], frac);
        fprintf(fp, "%s\n", i < n - 1 ? "," : "");
    }
    fprintf(fp, "  ],\n");

    float diff = dp_result->total_return - greedy_result->total_return;
    fprintf(fp, "  \"comparison\": {\n");
    fprintf(fp, "    \"dp_return\": %.4f,\n", dp_result->total_return);
    fprintf(fp, "    \"greedy_return\": %.4f,\n", greedy_result->total_return);
    fprintf(fp, "    \"difference\": %.4f\n", diff);
    fprintf(fp, "  }\n");
    fprintf(fp, "}\n");

    fclose(fp);
    return 0;
}
