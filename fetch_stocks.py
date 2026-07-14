"""
fetch_stocks.py — Live stock data fetcher for PortfolioDP
Fetches real prices, returns, and volatility from Yahoo Finance
and writes an updated stocks.csv for the C optimizer to use.

Usage:
    python3 fetch_stocks.py              # updates stocks.csv in same directory
    python3 fetch_stocks.py --dry-run    # prints table without writing
"""

import csv
import os
import sys
import json
from datetime import datetime

try:
    import yfinance as yf
except ImportError:
    print("ERROR: yfinance not installed. Run: pip install yfinance")
    sys.exit(1)

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
CSV_PATH = os.path.join(BASE_DIR, "stocks.csv")
META_PATH = os.path.join(BASE_DIR, "live_meta.json")

# Fixed stock universe — sectors and names stay the same
UNIVERSE = [
    {"name": "Apple Inc",          "ticker": "AAPL", "sector": "Tech"},
    {"name": "Microsoft Corp",     "ticker": "MSFT", "sector": "Tech"},
    {"name": "NVIDIA Corp",        "ticker": "NVDA", "sector": "Tech"},
    {"name": "Johnson & Johnson",  "ticker": "JNJ",  "sector": "Healthcare"},
    {"name": "UnitedHealth Group", "ticker": "UNH",  "sector": "Healthcare"},
    {"name": "JPMorgan Chase",     "ticker": "JPM",  "sector": "Finance"},
    {"name": "Goldman Sachs",      "ticker": "GS",   "sector": "Finance"},
    {"name": "Exxon Mobil",        "ticker": "XOM",  "sector": "Energy"},
    {"name": "Chevron Corp",       "ticker": "CVX",  "sector": "Energy"},
    {"name": "Tesla Inc",          "ticker": "TSLA", "sector": "Tech"},
]

# Fallback values if fetch fails for a ticker
FALLBACK = {
    "AAPL": {"cost": 180, "expected_return": 12.5, "risk_score": 4},
    "MSFT": {"cost": 165, "expected_return": 11.8, "risk_score": 3},
    "NVDA": {"cost": 220, "expected_return": 18.2, "risk_score": 8},
    "JNJ":  {"cost": 145, "expected_return":  7.5, "risk_score": 2},
    "UNH":  {"cost": 195, "expected_return":  9.2, "risk_score": 4},
    "JPM":  {"cost": 125, "expected_return":  8.8, "risk_score": 5},
    "GS":   {"cost": 175, "expected_return": 10.5, "risk_score": 7},
    "XOM":  {"cost": 110, "expected_return":  6.5, "risk_score": 6},
    "CVX":  {"cost": 130, "expected_return":  7.2, "risk_score": 5},
    "TSLA": {"cost": 250, "expected_return": 22.0, "risk_score": 9},
}


def volatility_to_risk(vol_pct):
    """
    Convert annualised daily-return std-dev (%) to a 1–10 risk score.
    Typical ranges:
        vol < 1.0  → very low  → 1-2
        1.0–1.5   → low       → 3-4
        1.5–2.0   → medium    → 5-6
        2.0–2.8   → high      → 7-8
        > 2.8     → very high → 9-10
    """
    if vol_pct < 1.0:
        return max(1, round(vol_pct * 2))
    elif vol_pct < 1.5:
        return 3
    elif vol_pct < 2.0:
        return round(3 + (vol_pct - 1.0) / 0.5 * 2)   # 4-5
    elif vol_pct < 2.8:
        return round(5 + (vol_pct - 1.5) / 1.3 * 3)   # 6-8
    else:
        return min(10, round(8 + (vol_pct - 2.8) * 2)) # 9-10


def fetch_one(ticker):
    """Fetch cost, 30-day return %, and risk score for one ticker."""
    try:
        t = yf.Ticker(ticker)
        hist = t.history(period="30d")

        if hist.empty or len(hist) < 5:
            print(f"  [{ticker}] insufficient history — using fallback")
            return None

        close = hist["Close"]
        current_price = float(close.iloc[-1])
        start_price   = float(close.iloc[0])

        # 30-day return %
        ret_30d = ((current_price - start_price) / start_price) * 100

        # Annualised daily volatility → risk score
        daily_rets = close.pct_change().dropna()
        vol_daily  = float(daily_rets.std()) * 100       # % per day
        vol_annual = vol_daily * (252 ** 0.5)            # annualised
        risk       = volatility_to_risk(vol_daily)

        # Cost = rounded current price (keep it reasonable for $500 budget)
        # Scale prices so the budget slider still works well
        cost = int(round(current_price / 10) * 10)      # nearest $10

        print(f"  [{ticker}] price=${current_price:.2f}  30d-return={ret_30d:+.1f}%  "
              f"vol_daily={vol_daily:.2f}%  risk={risk}/10  cost=${cost}")

        return {
            "cost":            cost,
            "expected_return": round(ret_30d, 2),
            "risk_score":      risk,
        }

    except Exception as e:
        print(f"  [{ticker}] fetch error: {e} — using fallback")
        return None


def fetch_all(dry_run=False):
    rows = []
    succeeded = []
    failed = []

    print(f"\nFetching live data for {len(UNIVERSE)} tickers...\n")

    for stock in UNIVERSE:
        ticker = stock["ticker"]
        live = fetch_one(ticker)

        if live is None:
            fb = FALLBACK[ticker]
            row = {**stock, **fb, "live": False}
            failed.append(ticker)
        else:
            row = {**stock, **live, "live": True}
            succeeded.append(ticker)

        rows.append(row)

    print(f"\n✓ Live data: {succeeded}")
    if failed:
        print(f"⚠ Fallback:  {failed}")

    if not dry_run:
        with open(CSV_PATH, "w", newline="", encoding="utf-8") as f:
            writer = csv.DictWriter(
                f,
                fieldnames=["name", "ticker", "cost", "expected_return", "risk_score", "sector"],
                extrasaction="ignore"
            )
            writer.writeheader()
            writer.writerows(rows)
        print(f"\n✅ stocks.csv updated at {CSV_PATH}")

        # Save metadata for the dashboard
        meta = {
            "last_updated":   datetime.now().strftime("%d %b %Y, %I:%M %p"),
            "live_tickers":   succeeded,
            "fallback_tickers": failed,
            "is_live":        len(succeeded) > 0,
        }
        with open(META_PATH, "w", encoding="utf-8") as f:
            json.dump(meta, f, indent=2)
    else:
        print("\n[dry-run] No files written.")

    return rows, meta if not dry_run else {}


if __name__ == "__main__":
    dry = "--dry-run" in sys.argv
    fetch_all(dry_run=dry)
