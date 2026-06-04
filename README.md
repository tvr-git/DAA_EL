# PortfolioDP

A portfolio investment optimizer that uses **0/1 Knapsack dynamic programming** with **dual constraints** (budget + risk cap), paired with a modern web dashboard for visualization and comparison against a **greedy fractional knapsack** baseline.

## Project Description

PortfolioDP reads a universe of stocks from CSV, runs a C-based DP engine to select the optimal discrete portfolio (maximize weighted expected return subject to budget and risk limits), compares against a greedy fractional strategy, and exports results to `output.json` for an interactive HTML dashboard.

## Quick Start

### 1. Compile the C backend

```bash
gcc main.c knapsack.c greedy.c stocks.c output.c -o portfolio -lm
```

### 2. Run the optimizer

```bash
./portfolio
```

Optional arguments: `./portfolio <budget> <risk_cap> [stocks.csv] [output.json]`

Example:

```bash
./portfolio 600 30
```

This generates `output.json` with DP results, greedy comparison, the full DP table, and stock metadata.

### 3. View the web dashboard (Flask — recommended)

Live sliders call the C optimizer via Flask:

```bash
pip install -r requirements.txt
python3 app.py
```

Open [http://localhost:8000](http://localhost:8000) in your browser.

The `/optimize?budget=X&risk=Y` endpoint re-runs `./portfolio` and returns fresh JSON. Move the budget and risk sliders to re-optimize in real time.

## File Structure

```
DAA_EL/
├── main.c           # Driver: reads CSV, runs DP + greedy, writes JSON
├── knapsack.c/h     # 0/1 DP with budget + risk constraints
├── greedy.c/h       # Fractional knapsack (return/cost greedy)
├── stocks.c/h       # Stock struct and CSV parser
├── output.c/h       # JSON writer
├── stocks.csv       # Sample universe (10 stocks)
├── portfolio        # Compiled binary (after gcc)
├── output.json      # Generated results for the frontend
├── index.html       # Single-file dashboard (CSS + JS inline)
├── app.py           # Flask API: /optimize runs ./portfolio
├── requirements.txt # flask, flask-cors
└── README.md
```

## Algorithm Explanation

### Problem

Each stock has:

- **Cost** — dollars to invest (integer)
- **Expected return** — annual % return
- **Risk score** — integer 1–10

Given a **budget** \(B\) and **risk cap** \(R\), select a subset of stocks (0/1) to **maximize total portfolio return** without exceeding either constraint.

Objective value uses weighted return:  
\(\text{return\%} = \frac{\sum_i cost_i \cdot return_i}{\sum_i cost_i}\)

### 0/1 Knapsack DP (dual constraint)

State: `dp[i][b][r]` = maximum dollar-weighted return value using the first `i` stocks with total cost ≤ `b` and total risk ≤ `r`.

Recurrence:

```
dp[i][b][r] = max(
  dp[i-1][b][r],                                    // skip stock i
  dp[i-1][b-cost[i]][r-risk[i]] + value(i)         // take stock i
)
```

Time complexity: **O(n · B · R)** where n = stocks, B = budget, R = risk cap.

The exported **2D DP table** (`dp_table`) shows `dp[i][w]` at the full risk cap for heatmap visualization (rows = stocks considered, columns = budget).

### Greedy Fractional Comparison

Stocks are sorted by **return per dollar** (`expected_return / cost`). The algorithm greedily adds whole or fractional positions until budget or risk is exhausted.

- Time complexity: **O(n log n)** for sorting
- Does **not** guarantee optimality for 0/1 selection
- Often picks high-ratio stocks with fractional shares — unrealistic for indivisible lots but useful as a fast baseline

**DP wins** because it respects the 0/1 constraint and jointly optimizes both knapsack dimensions.

## Sample Output

After running `./portfolio` with default budget **$500** and risk cap **25**:

| Metric        | DP (0/1)     | Greedy       |
|---------------|--------------|--------------|
| Return        | ~20.2%       | ~19.7%       |
| Typical picks | TSLA, NVDA   | TSLA, NVDA + partial MSFT |

The dashboard shows:

- Glowing stock cards with risk meters
- Side-by-side DP vs Greedy results with animated counters
- Pie chart (allocation), scatter (risk vs return), bar chart (comparison)
- Interactive DP heatmap with optimal-path highlighting
- Algorithm explainer cards with complexity badges

## Tech Stack

- **Backend:** C (gcc, `-lm`) + Flask API for live re-optimization
- **Frontend:** Single `index.html` — HTML, CSS, vanilla JS
- **Charts:** [Chart.js](https://www.chartjs.org/) via cdnjs
- **Font:** [Inter](https://fonts.google.com/specimen/Inter) (Google Fonts)

## License

Educational / DAA Lab Project.
