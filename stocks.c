#include "stocks.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim_newline(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

int stock_count_from_file(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
        return -1;

    char line[512];
    int count = 0;
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp))
        count++;

    fclose(fp);
    return count;
}

int load_stocks(const char *filename, Stock stocks[], int max_count)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
        return -1;

    char line[512];
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    int n = 0;
    while (n < max_count && fgets(line, sizeof(line), fp)) {
        trim_newline(line);
        if (line[0] == '\0')
            continue;

        Stock *s = &stocks[n];
        char name[MAX_NAME_LEN];
        char ticker[MAX_TICKER_LEN];
        char sector[MAX_SECTOR_LEN];
        int cost;
        float expected_return;
        int risk_score;

        if (sscanf(line, " %63[^,],%7[^,],%d,%f,%d,%31s",
                   name, ticker, &cost, &expected_return, &risk_score, sector) != 6)
            continue;

        strncpy(s->name, name, MAX_NAME_LEN - 1);
        s->name[MAX_NAME_LEN - 1] = '\0';
        strncpy(s->ticker, ticker, MAX_TICKER_LEN - 1);
        s->ticker[MAX_TICKER_LEN - 1] = '\0';
        strncpy(s->sector, sector, MAX_SECTOR_LEN - 1);
        s->sector[MAX_SECTOR_LEN - 1] = '\0';
        s->cost = cost;
        s->expected_return = expected_return;
        s->risk_score = risk_score;
        n++;
    }

    fclose(fp);
    return n;
}
