#ifndef STOCKS_H
#define STOCKS_H

#define MAX_STOCKS 20
#define MAX_NAME_LEN 64
#define MAX_TICKER_LEN 8
#define MAX_SECTOR_LEN 32

typedef struct {
    char name[MAX_NAME_LEN];
    char ticker[MAX_TICKER_LEN];
    int cost;
    float expected_return;
    int risk_score;
    char sector[MAX_SECTOR_LEN];
} Stock;

int load_stocks(const char *filename, Stock stocks[], int max_count);
int stock_count_from_file(const char *filename);

#endif
