# PortfolioDP — Complete Project Documentation
### For Evaluators, Viva, and Technical Presentation

---

## Table of Contents

1. [Executive Summary](#1-executive-summary)
2. [Problem Statement & Real-World Motivation](#2-problem-statement--real-world-motivation)
3. [System Architecture](#3-system-architecture)
4. [Technology Stack](#4-technology-stack)
5. [How to Run (Demo Script for Evaluators)](#5-how-to-run-demo-script-for-evaluators)
6. [Input Data: stocks.csv](#6-input-data-stockscsv)
7. [C Backend — File-by-File Explanation](#7-c-backend--file-by-file-explanation)
8. [Algorithms in Depth](#8-algorithms-in-depth)
9. [output.json — Complete Schema](#9-outputjson--complete-schema)
10. [Web Dashboard — Every Component Explained](#10-web-dashboard--every-component-explained)
11. [Data Flow: End to End](#11-data-flow-end-to-end)
12. [Sample Run Walkthrough](#12-sample-run-walkthrough)
13. [Complexity Analysis](#13-complexity-analysis)
14. [Why DP Beats Greedy (Talking Points)](#14-why-dp-beats-greedy-talking-points)
15. [Design Choices & Limitations](#15-design-choices--limitations)
16. [Frequently Asked Questions (Viva Prep)](#16-frequently-asked-questions-viva-prep)
17. [Flask API (`app.py`)](#17-flask-api-apppy)
18. [Dashboard Upgrades (v2 Features)](#18-dashboard-upgrades-v2-features)

---

## 1. Executive Summary

**PortfolioDP** is a **Design and Analysis of Algorithms (DAA)** lab project that solves a **portfolio investment optimization** problem using the classic **0/1 Knapsack** paradigm extended with **two constraints**:

| Constraint | Meaning |
|------------|---------|
| **Budget** | Total dollars invested ≤ user budget (e.g. $500) |
| **Risk cap** | Sum of risk scores of selected stocks ≤ limit (e.g. 25) |

**Goal:** Maximize **portfolio expected return** (weighted by investment amount).

The project has three layers:

1. **C computation engine** — Parses stocks, runs Dynamic Programming + Greedy, writes `output.json`
2. **Flask API (`app.py`)** — Exposes `/optimize` to re-run the C binary when sliders change
3. **Single-page web dashboard** — Visualizes results with charts, heatmaps, live animation, and educational content

**Key DAA learning outcome:** Demonstrate that **Dynamic Programming** gives the **optimal 0/1 solution** for the discrete knapsack (maximizing total dollar-weighted return value), while **Greedy fractional** is faster but solves a **different problem** — partial shares allowed — and is not guaranteed optimal for 0/1 selection.

---

## 2. Problem Statement & Real-World Motivation

### 2.1 The optimization problem

You have **n stocks**. Each stock *i* has:

| Field | Type | Meaning |
|-------|------|---------|
| `name` | string | Company name |
| `ticker` | string | Trading symbol (e.g. AAPL) |
| `cost` | int | Dollars needed to buy one unit/lot |
| `expected_return` | float | Expected annual return (%) |
| `risk_score` | int | Risk on scale 1–10 |
| `sector` | string | Industry (Tech, Healthcare, etc.) |

**Decision:** Choose a **subset** of stocks (each either fully selected or not — **0/1**).

**Constraints:**
- \(\sum \text{cost}_i \leq B\) (budget)
- \(\sum \text{risk}_i \leq R\) (risk cap)

**Objective (important nuance):** The DP engine **maximizes total dollar-weighted return value** (`Σ cost × return% / 100`). The **portfolio return %** shown in the UI is derived afterward as a weighted average — it is not the quantity being optimized directly.

### 2.2 Mapping to Knapsack

| Knapsack concept | Portfolio mapping |
|------------------|-------------------|
| Items | Stocks |
| Weight 1 | Cost ($) |
| Weight 2 | Risk score |
| Value | Dollar-weighted return contribution |
| 0/1 | Cannot buy fractional shares (DP) |
| Fractional | Greedy allows partial allocation |

This is a **multidimensional knapsack** (two resource constraints). Our DP uses a **3D table** internally; the dashboard shows a **2D slice** for teaching classic knapsack visualization.

### 2.3 Why this matters

Real fund managers face capital limits and risk mandates. A brute-force check of all \(2^n\) subsets is exponential. **DP** solves it in pseudo-polynomial time \(O(n \cdot B \cdot R)\). **Greedy** is a common heuristic but does not guarantee optimality for 0/1 problems.

---

## 3. System Architecture

```
┌─────────────┐     ┌──────────────────────────────────────┐
│ stocks.csv  │────▶│  C Program: ./portfolio              │
│ (input)     │     │  ├─ stocks.c   (parse CSV)           │
└─────────────┘     │  ├─ knapsack.c (DP optimizer)       │
                    │  ├─ greedy.c   (fractional baseline) │
                    │  ├─ output.c   (write JSON)          │
                    │  └─ main.c     (orchestration)       │
                    └──────────────────┬───────────────────┘
                                       │
                                       ▼
                              ┌─────────────────┐
                              │  output.json    │
                              └────────┬────────┘
                                       │
                    ┌──────────────────┴──────────────────┐
                    │  Flask: app.py (port 8000)          │
                    │  GET /optimize?budget=&risk=       │
                    │  GET /  → index.html               │
                    └──────────────────┬──────────────────┘
                                       │ fetch()
                                       ▼
                              ┌─────────────────┐
                              │  index.html     │
                              │  (dashboard)    │
                              └─────────────────┘
```

**Important:** The browser does **not** run the DP algorithm itself. Sliders call Flask, which runs `./portfolio` and returns fresh JSON. All visualization and animation happen in the browser.

---

## 4. Technology Stack

| Layer | Technology | Why |
|-------|------------|-----|
| Core algorithm | **C** | Course requirement; fast; direct memory control for DP tables |
| API server | **Flask + flask-cors** | Live re-optimization when sliders move |
| Build | `gcc ... -lm` | Standard compilation; `-lm` links math library |
| Data exchange | **JSON** | Universal format readable by JavaScript |
| Frontend | **Single HTML file** | No build tools; inline CSS + JS |
| Charts | **Chart.js 4.4.1** + **chartjs-plugin-datalabels** | Pie, scatter, bar; ticker labels on scatter |
| Font | **Inter** (Google Fonts) | Modern fintech aesthetic |
| Local server | **`python3 app.py`** on port **8000** | Serves dashboard + `/optimize` API |

---

## 5. How to Run (Demo Script for Evaluators)

```bash
# Step 1: Navigate to project
cd /path/to/DAA_EL

# Step 2: Compile C engine (once)
gcc main.c knapsack.c greedy.c stocks.c output.c -o portfolio -lm

# Step 3: Install Python dependencies (once)
pip install -r requirements.txt

# Step 4: Start Flask (serves dashboard + API)
python3 app.py

# Step 5: Open browser
# http://localhost:8000
```

**Optional CLI-only run:**
```bash
./portfolio 600 30    # writes output.json without Flask
```

**What to say while demoing:**  
*"Flask wraps the compiled C engine. When I move the budget or risk sliders, the browser calls `/optimize`, Flask runs `./portfolio`, and the dashboard re-renders charts, the summary, and the DP table animation with fresh data."*

---

## 6. Input Data: stocks.csv

### 6.1 Format

```csv
name,ticker,cost,expected_return,risk_score,sector
Apple Inc,AAPL,180,12.5,4,Tech
...
```

- Line 1: header (skipped by parser)
- Lines 2+: one stock per line, comma-separated

### 6.2 Sample universe (10 stocks)

| Ticker | Sector | Cost | Return % | Risk |
|--------|--------|------|----------|------|
| AAPL | Tech | $180 | 12.5 | 4 |
| MSFT | Tech | $165 | 11.8 | 3 |
| NVDA | Tech | $220 | 18.2 | 8 |
| JNJ | Healthcare | $145 | 7.5 | 2 |
| UNH | Healthcare | $195 | 9.2 | 4 |
| JPM | Finance | $125 | 8.8 | 5 |
| GS | Finance | $175 | 10.5 | 7 |
| XOM | Energy | $110 | 6.5 | 6 |
| CVX | Energy | $130 | 7.2 | 5 |
| TSLA | Tech | $250 | 22.0 | 9 |

**Design intent:** Mix of low-risk stable stocks (JNJ) and high-return high-risk growth (TSLA, NVDA) so DP must trade off return vs. constraints.

---

## 7. C Backend — File-by-File Explanation

### 7.1 `stocks.h` / `stocks.c` — Data model & I/O

**`Stock` struct:**
```c
typedef struct {
    char name[MAX_NAME_LEN];      // 64 chars
    char ticker[MAX_TICKER_LEN];  // 8 chars
    int cost;
    float expected_return;
    int risk_score;
    char sector[MAX_SECTOR_LEN];   // 32 chars
} Stock;
```

**Constants:** `MAX_STOCKS = 20` (supports up to 20 stocks per spec).

**Functions:**
- `load_stocks(filename, stocks[], max_count)` — Opens CSV, skips header, parses each line with `sscanf`, returns count or -1 on error
- `stock_count_from_file(filename)` — Counts data rows (utility)

**Parsing details:** Uses pattern `%[^,]` for comma-safe string fields; trims `\n` and `\r` from lines.

---

### 7.2 `knapsack.h` / `knapsack.c` — Dynamic Programming engine

**Structs:**
- `KnapsackResult` — Selected indices, count, total_cost, total_return (%), total_risk
- `DPTable` — 2D float array `[MAX_STOCKS+1][MAX_BUDGET+1]` plus rows/cols metadata for JSON export

**Objective function (internal value):**

For each stock, **dollar value** added to DP:
```
value(i) = cost_i × expected_return_i / 100
```

**Reported portfolio return (%):**
```
total_return = (sum of value(i) for selected) / total_cost × 100
```
This is the **capital-weighted average** expected return — standard portfolio metric.

**3D DP state:**
```
dp[i][b][r] = maximum total dollar-value achievable using stocks 1..i
               with total cost ≤ b and total risk ≤ r
```

**Recurrence (for i = 1..n):**
```
dp[i][b][r] = max(
    dp[i-1][b][r],                                    // skip stock i
    dp[i-1][b - cost_i][r - risk_i] + value(i)       // take stock i (if feasible)
)
```

**Backtracking:** A parallel `take[i][b][r]` array stores 1 if stock *i* was included in the optimal choice. After filling the table, walk from `(n, budget, risk_cap)` backward to recover selected stocks.

**2D export for visualization:**
```
dp_table[i][w] = dp[i][w][risk_cap]
```
This is the **best achievable value** when considering first *i* stocks, spending at most *w* dollars, with risk capped at the user's limit. Used for heatmaps and path highlighting on the dashboard.

**Memory:** 3D array allocated on **heap** via `calloc` (not stack) to avoid stack overflow — size ≈ `(n+1) × (budget+1) × (risk_cap+1)` floats.

**Limits:** `MAX_BUDGET = 1000`, `MAX_RISK_SUM = 200`.

---

### 7.3 `greedy.h` / `greedy.c` — Fractional knapsack baseline

**Purpose:** Provide a **fast comparison algorithm** that does *not* guarantee 0/1 optimality.

**Strategy:**
1. Compute **efficiency ratio** = `expected_return / cost` for each stock
2. Sort stocks descending by ratio (`qsort`)
3. Greedily allocate fraction of each stock until budget OR risk is exhausted:
   ```
   fraction = min(remaining_budget/cost, remaining_risk/risk_score, 1.0)
   ```

**Output:** `GreedyPick` array with `{ index, fraction }` per stock touched.

**Why fractional?** Classic greedy knapsack proof of optimality applies to **fractional** items. Allowing partial MSFT (18%) illustrates how greedy fills leftover budget — but real 0/1 investing cannot do that optimally without DP.

---

### 7.4 `output.h` / `output.c` — JSON serializer

Writes `output.json` with:
- Escaped strings for names/tickers (handles quotes in JSON)
- `dp_result`, `greedy_result`, `dp_table`, `all_stocks`, `comparison`
- `selected: true/false` on each stock for DP
- `fraction` on stocks where greedy took partial positions

---

### 7.5 `main.c` — Driver program

**Execution flow:**
1. Parse CLI: `./portfolio [budget] [risk_cap] [csv] [output.json]`
2. Clamp budget to `[0, 1000]`, risk to valid range
3. `load_stocks()` → array of `Stock`
4. `knapsack_dp()` → optimal 0/1 portfolio + DP table
5. `greedy_fractional()` → greedy portfolio
6. Build `dp_selected[]` flags
7. `write_output_json()` → file
8. Print summary to terminal

**Default parameters:** budget = 500, risk_cap = 25.

---

### 7.6 `app.py` — Flask API server

**Purpose:** Bridge the web dashboard and the C binary for **live slider re-optimization**.

**Key behavior:**
- `GET /` → serves `index.html`
- `GET /optimize?budget=X&risk=Y` → validates inputs, runs `os.system('./portfolio X Y')`, reads and returns `output.json`
- CORS enabled via `flask-cors`
- Runs on port **8000**

**Files in project root:**

```
DAA_EL/
├── main.c, knapsack.c/h, greedy.c/h, stocks.c/h, output.c/h
├── stocks.csv, portfolio (binary), output.json (generated)
├── index.html, app.py, requirements.txt
├── PROJECT_DOCUMENTATION.md, README.md
```

---

## 8. Algorithms in Depth

### 8.1 0/1 Knapsack (single constraint) — background

Classic problem: n items with weight `w_i` and value `v_i`, capacity `W`. Maximize value without exceeding weight. DP table:

```
dp[i][w] = best value using items 1..i with capacity w
```

Time: **O(n · W)**. Space can be reduced to O(W) with 1D rolling array.

### 8.2 Dual-constraint extension

Add second constraint (risk). State becomes **3D**: `dp[i][b][r]`.

Time: **O(n · B · R)**  
Space: **O(n · B · R)** (heap-allocated in this project)

### 8.3 Greedy fractional knapsack

Sort by `value/weight` (here: `return/cost`). Take as much as possible of best ratio item, then next, etc.

- **Optimal** for **fractional** single-constraint knapsack
- **Not optimal** for **0/1** or **two constraints**

### 8.4 Worked example (budget=500, risk=25)

**DP selects:** TSLA ($250, risk 9, 22% return) + NVDA ($220, risk 8, 18.2% return)  
- Total cost: **$470**  
- Total risk: **17**  
- Weighted return: **~20.22%**

**Greedy selects:** TSLA + NVDA (full) + MSFT (~18% fraction)  
- Uses full **$500** budget  
- Return: **~19.72%** (lower than DP)

**Insight for evaluators:** Greedy packs more dollars but into a slightly worse mix because fractional MSFT dilutes return. DP refuses partial MSFT and achieves higher return **%** under 0/1 rules in this scenario.

### 8.5 Worked example (budget=1000, risk=5) — when Greedy shows higher return %

**DP selects:** JNJ ($145, risk 2) + MSFT ($165, risk 3)  
- Total cost: **$310** | Total risk: **5** | Return: **~9.79%**

**Greedy selects:** ~56% TSLA  
- Total cost: **$138** | Total risk: **5** | Return: **~22.14%**

**Why Greedy’s return % looks higher:** Greedy buys a **fraction** of high-return TSLA to fill the risk cap. That tiny slice has a strong return percentage, but it deploys only **$138 of $1000**. DP picks **whole stocks** that maximize **total dollar value** under 0/1 rules — JNJ+MSFT beats other valid 0/1 combos even though a partial TSLA slice looks better on a pure **%** basis.

**Evaluator talking point:** *"The comparison.return field is `dp_return − greedy_return`. When negative, Greedy’s **percentage** is higher — but that does not mean Greedy wins the 0/1 knapsack. It means fractional vs discrete is an apples-to-oranges comparison on return % alone."*

---

## 9. output.json — Complete Schema

```json
{
  "budget": 500,
  "risk_cap": 25,

  "dp_result": {
    "selected_stocks": ["TSLA", "NVDA"],
    "total_cost": 470,
    "total_return": 20.2213,
    "total_risk": 17
  },

  "greedy_result": {
    "selected_stocks": [
      { "ticker": "TSLA", "fraction": 1.0 },
      { "ticker": "NVDA", "fraction": 1.0 },
      { "ticker": "MSFT", "fraction": 0.1818 }
    ],
    "total_cost": 500,
    "total_return": 19.7160,
    "total_risk": 18
  },

  "dp_table": {
    "rows": 11,
    "cols": 501,
    "data": [ [0,0,...], [0,0,...], ... ]
  },

  "all_stocks": [
    {
      "name": "Apple Inc",
      "ticker": "AAPL",
      "cost": 180,
      "expected_return": 12.50,
      "risk_score": 4,
      "sector": "Tech",
      "selected": false
    },
    ...
  ],

  "comparison": {
    "dp_return": 20.2213,
    "greedy_return": 19.7160,
    "difference": 0.5053
  }
}
```

| Field | Used by dashboard for |
|-------|----------------------|
| `budget`, `risk_cap` | Slider initial values |
| `dp_result` | Left results column, pie chart, scatter highlights |
| `greedy_result` | Right results column, bar chart |
| `dp_table` | Heatmaps, interactive DP table |
| `all_stocks` | Stock universe cards |
| `comparison` | Bar chart, summary card (`difference = dp_return − greedy_return`) |

**Note:** `dp_table.data` has **501 columns** when budget=500 (indices 0..500). File can be large; dashboard subsamples columns for display performance.

---

## 10. Web Dashboard — Every Component Explained

The dashboard is a **single `index.html`** with embedded CSS and JavaScript. On load and on every slider change it calls:

```javascript
fetch('http://localhost:8000/optimize?budget=500&risk=25')
  .then(r => r.json())
  .then(data => renderDashboard(data));
```

Slider changes are **debounced 800ms** before triggering a new `/optimize` request.

### 10.1 Global visual design

| Element | Purpose |
|---------|---------|
| **Dark background** `#0a0f1e` | Reduces eye strain; financial terminal aesthetic |
| **Glass morphism cards** | `backdrop-filter: blur`, semi-transparent panels |
| **Color palette** | Blue `#3b82f6` (primary), Emerald `#10b981` (success/DP), Amber `#f59e0b` (greedy/warning) |
| **Inter font** | Clean, professional typography |
| **Floating particles** | 40 animated dots + gradient mesh in `#particles` — visual polish, no functional role |
| **CSS animations** | `fadeUp` on results, `float` on particles, `pulse` on winner badge — CSS only per spec |

---

### 10.2 Hero header & live sliders

| UI element | Explanation |
|------------|-------------|
| **Title "PortfolioDP"** | Gradient text (blue → green → amber) — branding |
| **Subtitle** | *"0/1 Knapsack Investment Optimizer"* — states the algorithm class |
| **Budget slider** | Range $100–$1000. After 800ms debounce, calls `GET /optimize?budget=X&risk=Y` |
| **Risk cap slider** | Range 5–50. Same live re-optimization behavior |
| **Loading overlay** | Semi-transparent spinner covers dashboard while Flask runs `./portfolio` |
| **Error toast** | Red banner at bottom if Flask fails or binary missing |

**Evaluator talking point:** *"Sliders feel instant because of debouncing, but the heavy work stays in compiled C. Flask is a thin wrapper that returns JSON."*

---

### 10.3 Empty state warnings

When `dp_result.selected_stocks` is empty, an **amber warning card** appears above results:

| Condition | Message |
|-----------|---------|
| Budget &lt; cheapest stock cost | *"Budget too low — minimum $X needed for TICKER"* |
| Risk cap &lt; lowest-risk stock | *"Risk cap too strict — lowest risk stock is TICKER with score N"* |

These are **friendly warnings**, not errors. Filtering does not change optimization.

---

### 10.4 Stock Universe panel & sector filter

**Filter bar** above the card grid:

| Button | Behavior |
|--------|----------|
| All / Tech / Healthcare / Finance / Energy | Filters visible cards only (visual) |
| Active button | Blue filled glow |
| Count label | *"Showing 4 of 10 stocks"* |

Cards use **fade + scale** CSS transitions when filtered. **Sector filter does not affect** `/optimize` or DP results.

**Stock card elements:**

| Card element | Data source | Meaning |
|--------------|-------------|---------|
| **Ticker badge** | `ticker` | Blue pill, e.g. "NVDA" |
| **Company name** | `name` | Full legal name |
| **Cost** | `cost` | Investment required ($) |
| **Expected return** | `expected_return` | Annual return % |
| **Risk meter** | `risk_score` | Horizontal bar, width = score/10 |
| **Risk bar color** | Computed | Green (≤3), Amber (4–6), Red (≥7) |
| **Sector tag** | `sector` | Amber tag: Tech, Healthcare, etc. |
| **Green border glow** | `risk_score ≤ 4` | `low-risk` CSS class |
| **Red border glow** | `risk_score ≥ 7` | `high-risk` CSS class |
| **Emerald outline** | `selected === true` | Stock is in **DP optimal** portfolio |
| **Hover lift** | CSS transform | Card rises on hover — UX feedback |

**Evaluator talking point:** *"Cards give investors an at-a-glance view of the full universe. The green outline shows which stocks the DP algorithm chose as optimal."*

---

### 10.5 Optimization Results dashboard

**Two-column layout** (stacks vertically on mobile):

#### Left column — Dynamic Programming (0/1)

| Element | Meaning |
|---------|---------|
| **"Winner · Higher Return" badge** | On whichever column has the higher `total_return` % (`comparison.difference = dp − greedy`) |
| **"0/1 Optimal" badge** | Shown on DP when Greedy wins on return % — DP still solves the discrete knapsack optimally |
| **Greedy winner badge** | Amber pulsing badge when Greedy’s return % is higher |
| **Title** | "Dynamic Programming (0/1)" |
| **Pick list** | Tickers from `dp_result.selected_stocks` |
| **Total Invested** | `dp_result.total_cost` — animated counter |
| **Portfolio Return** | `dp_result.total_return` as weighted average % |
| **Total Risk** | Sum of risk scores of selected stocks |

#### Right column — Greedy (Fractional)

| Element | Meaning |
|---------|---------|
| **Title** | Amber-themed "Greedy (Fractional)" |
| **Pick list** | Tickers + fraction % if &lt; 100% (e.g. "TSLA (56%)") |
| **Total Invested** | `greedy_result.total_cost` — may be much less than budget |
| **Portfolio Return** | `greedy_result.total_return` on **fractional** allocation |
| **Total Risk** | `greedy_result.total_risk` |

#### Plain-English summary card (below results)

| Element | Meaning |
|---------|---------|
| **Brain icon + glass card** | Blue left border accent |
| **Dynamic text** | Three variants: DP wins on return %, Greedy wins on return % (with 0/1 explanation), or tie |
| **Regenerated** | On every slider-driven re-optimization; always matches winner badges |

---

### 10.6 Visual Analytics (Chart.js)

Four visualizations in a responsive grid:

#### A) Portfolio Pie Chart (`#pieChart`)

| Aspect | Detail |
|--------|--------|
| **Type** | Pie |
| **Data** | Only **DP-selected** stocks |
| **Slice size** | `cost` of each stock |
| **Labels** | Tickers |
| **Purpose** | Show **capital allocation** — how invested dollars split across winners |

**Say to evaluator:** *"TSLA and NVDA dominate the pie because DP allocated $250 and $220 respectively."*

#### B) Return vs Risk Scatter Plot (`#scatterChart`)

| Aspect | Detail |
|--------|--------|
| **X-axis** | Risk score (1–10) |
| **Y-axis** | Expected return % |
| **Gray points + labels** | All stocks — muted gray ticker text above point |
| **Green points + labels** | DP-selected — emerald, bold, larger labels |
| **Plugin** | `chartjs-plugin-datalabels` from CDN |
| **Purpose** | Show **risk-return tradeoff** with readable tickers without hovering |

**Say to evaluator:** *"Selected stocks appear in the high-return region but DP still respects the aggregate risk cap — it doesn't simply pick every high-risk name."*

#### C) DP Table Heatmap (`#heatmapCanvas`)

| Aspect | Detail |
|--------|--------|
| **Technology** | Raw HTML5 Canvas (not Chart.js) |
| **Dimensions** | Subsampled: 12 rows × 60 budget columns spanning **$0 to full budget** |
| **Cell color** | `heatColor(value, max)` — dark green (low) → bright green (high) |
| **Purpose** | Compact overview of how DP table values grow with budget |

#### D) Bar Chart — DP vs Greedy (`#barChart`)

| Aspect | Detail |
|--------|--------|
| **Bars** | DP return % (green) vs Greedy return % (amber) |
| **Data** | `comparison.dp_return`, `comparison.greedy_return` |
| **Purpose** | Side-by-side return **%** comparison — **taller bar is not always “better”** for 0/1 optimality; see §8.5 |

---

### 10.7 Watch Algorithm — DP step-by-step animation

**Media-style controls** above the interactive DP table:

| Control | Behavior |
|---------|----------|
| **▶ Play** | Fills table row-by-row, left-to-right |
| **⏸ Pause** | Stops mid-animation |
| **↺ Reset** | Clears cells and progress |
| **Speed slider** | Slow (80ms/cell) / Normal (40ms) / Fast (15ms) |
| **Step counter** | e.g. *"Processing stock 3/10: NVDA ($220, risk 8)"* |
| **Progress bar** | % of total cells revealed |

**Cell effects (CSS only):**
- **Bright blue glow** — currently processing cell (`.anim-current`)
- **Green flash** — value increased vs row above → stock “taken” (`.anim-taken`)
- **Amber outline** — full optimal path after animation completes (`.path`)

Animation resets automatically when sliders trigger a new optimization.

---

### 10.8 Dynamic Programming Table section

**Title:** *"Dynamic Programming Table — Watch the Algorithm Think"*

| Feature | Explanation |
|---------|-------------|
| **Scrollable container** | Full table can be 11×501 cells — horizontal/vertical scroll |
| **Row labels** | Row 0 = ∅ (no stocks); row i = ticker of stock i |
| **Column headers** | Budget values subsampled across **$0 … budget** (always includes final budget column + optimal-path columns) |
| **Cell value** | `dp_table[i][w]` — max dollar-value achievable |
| **Heatmap colors** | Same `heatColor()` as canvas heatmap |
| **Hover tooltip** | Shows `dp[i][w] = value` and stock name |
| **Amber path highlight** | `computeOptimalPath()` backtracks: if `table[i][w] > table[i-1][w]`, stock i-1 was taken; marks those cells with `.path` class |

**How path algorithm works (frontend):**
```javascript
// Start at bottom-right (all stocks, full budget)
// If value increased from row above at same budget → stock was included
// Subtract that stock's cost and move up one row
```

**Evaluator note:** Path uses the **2D projected table** (risk dimension fixed at cap). This matches classical knapsack teaching visuals.

---

### 10.9 Algorithm Comparison section

Two glass cards side by side:

| Card | Badge | Key message |
|------|-------|-------------|
| **Dynamic Programming** | `O(n · B · R)` | Explores feasible 0/1 combinations; **guarantees optimum** |
| **Greedy Fractional** | `O(n log n)` | Fast; allows partial shares; **suboptimal** for 0/1 |

Animated arrow (`→`) between cards emphasizes DP superiority for this problem class.

---

### 10.10 Footer

Text: *"Built with C + Flask + HTML/CSS/JS | DAA Lab Project"*

---

### 10.11 Loading & error states

| State | Trigger | Display |
|-------|---------|---------|
| **Initial loading** | Page load | "Loading optimization data…" |
| **Dashboard overlay** | Slider debounce → `/optimize` in flight | Spinner over dashboard |
| **Error toast** | Flask/binary failure | Red toast: error message + hint to run `python3 app.py` |
| **Success** | JSON loaded | Full dashboard visible |

---

## 11. Data Flow: End to End

```
1. User opens http://localhost:8000 (Flask serves index.html)
2. Browser calls GET /optimize?budget=500&risk=25
3. app.py validates inputs, runs: ./portfolio 500 25
4. main.c loads stocks.csv → knapsack.c + greedy.c → output.json
5. Flask reads output.json and returns JSON to browser
6. renderDashboard() updates all panels, charts, summary, sector filter, DP animation
7. User moves slider → 800ms debounce → repeat steps 2–6
```

---

## 12. Sample Run Walkthrough

**Command:** `./portfolio 500 25`

**Terminal output:**
```
PortfolioDP optimization complete.
  Stocks: 10 | Budget: $500 | Risk cap: 25
  DP return: 20.22% | Greedy return: 19.72%
  Output: output.json
```

**Interpretation:**

| Metric | DP | Greedy |
|--------|-----|--------|
| Stocks | TSLA, NVDA | TSLA, NVDA, 18% MSFT |
| Cost | $470 | $500 |
| Risk | 17 | 18 |
| Return | 20.22% | 19.72% |
| Difference | +0.51% | — |

**Why not three full stocks?** Budget and risk jointly limit combinations. TSLA+NVDA fits; adding AAPL would exceed budget. DP proves this pair is return-maximal among all valid 0/1 subsets.

---

## 13. Complexity Analysis

| Component | Time | Space |
|-----------|------|-------|
| CSV load | O(n) | O(n) |
| DP knapsack | O(n · B · R) | O(n · B · R) heap |
| Greedy | O(n log n) | O(n) |
| JSON write | O(n · B) for table | — |
| Dashboard render | O(n + rows×cols sampled) | Browser memory |

Where: n ≤ 20, B ≤ 1000, R ≤ risk_cap ≤ 200

**Pseudo-polynomial:** DP is polynomial in *numeric values* of B and R, but exponential in *bit length* of inputs — standard knapsack theory.

---

## 14. Why DP Beats Greedy (Talking Points)

1. **0/1 vs fractional:** Real stocks are bought in whole units/lots; DP models this correctly. Greedy may show a higher **return %** on a tiny fractional slice — that is not the same problem.
2. **Two constraints:** Greedy sorts by one ratio; balancing **both** budget and risk needs coordinated search — DP handles both in state dimensions.
3. **No local optimum trap:** Greedy picks best ratio first; may block a better **combination** of whole stocks later.
4. **Correct objective:** DP maximizes **total dollar-weighted return value** — the knapsack “value.” Return % is a derived display metric.
5. **When `comparison.difference` is positive:** DP’s return % exceeds Greedy’s (common at moderate budget/risk, e.g. 500/25).
6. **When `comparison.difference` is negative:** Greedy’s return % is higher (common at tight risk cap, e.g. 1000/5) — explain fractional vs 0/1, not “Greedy wins knapsack.”
7. **Trade-off:** DP is O(n·B·R); greedy is O(n log n) but sacrifices 0/1 optimality.

---

## 15. Design Choices & Limitations

| Choice | Rationale | Limitation |
|--------|-----------|--------------|
| C for core | Performance, DAA requirement | Requires compile step |
| Flask wrapper | Live sliders without porting DP to JS | Spawns `./portfolio` per request |
| Heap DP table | Avoid stack overflow | Large JSON payload |
| 2D table export | Teachable visualization | Loses risk dimension in heatmap |
| Single HTML | No build step | Large file (~900+ lines) |
| Return % in UI | Intuitive for investors | Can mislead vs Greedy when fractional deploys less capital |
| Integer cost/risk | Standard knapsack DP | No continuous dollar fractions in DP |

**Possible extensions:** Context-aware summary/winner badge, space-optimized DP, user-editable CSV upload.

---

## 16. Frequently Asked Questions (Viva Prep)

**Q: Is this a real stock picker?**  
A: It's an **educational model** using simplified metrics. Real portfolios use covariance, Sharpe ratio, regulations, and transaction costs.

**Q: Why maximize weighted return and not Sharpe ratio?**  
A: Course focus is **knapsack DP**. Return-as-value maps cleanly to classic knapsack "value."

**Q: Can DP handle 1000 stocks?**  
A: n=1000 with B=1000, R=50 is ~50M states per layer — possible but slow. Greedy would be preferred at scale.

**Q: Why two algorithms?**  
A: Demonstrates **optimality vs speed** — core DAA theme.

**Q: What is stored in dp_table cells?**  
A: Maximum **dollar-weighted return value** (not percentage) for first i stocks and budget w at full risk cap.

**Q: Why python HTTP server?**  
A: Browsers block `fetch()` on `file://` URLs. Use **`python3 app.py`** — Flask on port **8000** serves both the dashboard and `/optimize`.

**Q: What if output.json is missing?**  
A: Start Flask (`python3 app.py`). The `/optimize` endpoint generates it by running `./portfolio`.

**Q: Greedy shows higher return % — is the app broken?**  
A: No. Example: budget **1000**, risk **5** → DP picks JNJ+MSFT (9.79%), Greedy buys ~56% TSLA (22.14% on $138). Greedy solves **fractional** knapsack; DP solves **0/1**. Comparing return % alone is misleading when capital deployed differs.

**Q: What does `comparison.difference` mean?**  
A: `dp_return − greedy_return` in percentage points. Positive → DP higher **%**; negative → Greedy higher **%**. Neither alone proves knapsack optimality — context matters.

**Q: How is risk cap enforced?**  
A: Third dimension `r` in DP; transitions only allowed if `risk_i ≤ remaining risk`.

---

## 17. Flask API (`app.py`)

### Endpoints

| Route | Method | Description |
|-------|--------|-------------|
| `/` | GET | Serves `index.html` |
| `/optimize?budget=&risk=` | GET | Runs `./portfolio`, returns JSON |

### Input validation

| Parameter | Clamped range |
|-----------|---------------|
| `budget` | 100 – 1000 |
| `risk` | 5 – 50 |

### Error responses

Returns JSON `{ "error": "..." }` with HTTP 4xx/5xx if:
- Invalid integer parameters
- `portfolio` binary missing
- C program exits non-zero
- `output.json` not created or unreadable

### Dependencies

```
flask
flask-cors
```

Install: `pip install -r requirements.txt`  
Run: `python3 app.py` → **http://localhost:8000**

---

## 18. Dashboard Upgrades (v2 Features)

| # | Feature | Description |
|---|---------|-------------|
| 1 | **Live sliders** | Debounced Flask `/optimize` calls; spinner overlay; error toast |
| 2 | **DP animation** | Play/Pause/Reset, speed control, row sweep, blue/green/amber cell effects, progress bar |
| 3 | **Scatter labels** | `chartjs-plugin-datalabels` — tickers on all points |
| 4 | **Sector filter** | All/Tech/Healthcare/Finance/Energy — visual only, animated card filter |
| 5 | **Summary card** | Dynamic plain-English paragraph from JSON after each run |
| 6 | **Empty states** | Amber warnings when budget or risk cap excludes all stocks |

All six upgrades refresh together when sliders trigger a new optimization.

---

## Quick Reference Card (Print for Demo)

```
COMPILE:  gcc main.c knapsack.c greedy.c stocks.c output.c -o portfolio -lm
DEPS:     pip install -r requirements.txt
RUN:      python3 app.py  →  http://localhost:8000
API:      GET /optimize?budget=500&risk=25
CLI:      ./portfolio [budget] [risk_cap]   (optional, no Flask)

PROBLEM:  0/1 Knapsack, dual constraint (budget + risk)
OPTIMAL:  Dynamic Programming — O(n·B·R) — maximizes dollar value
BASELINE: Greedy fractional — O(n log n)
DEMO:     Sliders live | Watch Algorithm animation | Sector filter
```

---

*Document version: PortfolioDP DAA Lab v2 — Flask live API, dashboard upgrades, corrected DP vs Greedy comparison notes.*
