# SmartBudget – Testing Checklist

Build: `g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp -o SmartBudget`
compiled with **0 errors and 0 warnings** on GCC 16.2 (MinGW-w64).
"Verified" means the test was run with scripted input and the output matched the expected result.
Start from an empty `Data` folder (delete it) so the IDs match.

## A. Normal operation

| # | Test | Steps / input | Expected result | Verified |
|---|---|---|---|---|
| 1 | Set salary | 1 → 1 → `2026-11-01`, `15000`, `November salary` | "Monthly salary for 2026-11 set to 15,000.00 EGP (Transaction ID 1)" | ✔ |
| 2 | Extra income | 1 → 2 → Freelance, `2000`, `Logo design`, `2026-11-10` | Added as ID 2 | ✔ |
| 3 | Total monthly income | 1 → 3 → `2026-11` | Salary row, 2 income rows, total **17,000.00 EGP** | ✔ |
| 4 | Set budgets | 4 → 1 → `2026-11` Food `3000`; Transportation `1500`; Shopping `1000` | 3 success messages | ✔ |
| 5 | Add expense (near limit) | 2 → Expense → Food, `2026-11-03`, `2500` | ID 3 + warning "Food budget … near its limit. Remaining: 500.00" (83%) | ✔ |
| 6 | Exceed budget | 2 → Food `2026-11-20` `600` | Warning "Food budget … EXCEEDED by 100.00 EGP" | ✔ |
| 7 | Multiple transactions | Shopping 1200 (Nov), Transportation 300 (Oct), Food 1000 (Oct) | IDs 5, 6, 7; Shopping exceeded by 200 | ✔ |
| 8 | Duplicate salary blocked | 2 → Income → Salary → `2026-11-25` | Error "A salary already exists for 2026-11. Use option 1…" | ✔ |
| 9 | View all | 3 | 7 rows; totals Income 17,000 / Expenses 5,600 | ✔ |
| 10 | Analysis | 5 → `2026-11` | Income 17,000; Expenses 4,300; Balance 12,700; Savings rate **74.71%**; Highest Food 3,100; Lowest Shopping 1,200; Food 72.09% / Shopping 27.91% | ✔ |
| 11 | Report + export | 6 → `2026-11` → `Y` | Report shown; Food 103.33% Exceeded, Shopping 120% Exceeded, Transportation Within; file `Data/reports/report_2026_11.txt` created | ✔ |
| 12 | Compare months | 7 → `2026-10`, `2026-11` | Oct 1,300 / Nov 4,300; difference 3,000; **+230.77%**; "Spending got worse"; per-category table | ✔ |
| 13 | Search by ID (exists) | 8 → 1 → `3` | 1 result: Groceries 2,500 | ✔ |
| 14 | Search by category | 8 → 2 → Food | 3 results (IDs 3, 4, 7) | ✔ |
| 15 | Search by amount range | 8 → 4 → 2 → `500` – `1500` | IDs 4, 5, 7 | ✔ |
| 16 | Sort amount descending | 9 → 2 | 15,000 → 2,500 → 2,000 → 1,200 → 1,000 → 600 → 300 | ✔ |
| 17 | Sort by date | 9 → 3 | 2026-10-05 first … 2026-11-20 last | ✔ |
| 18 | Delete existing | 10 → `2` → `Y` | "Transaction 2 deleted"; later totals exclude it | ✔ |
| 19 | History + running balance | 11 → `2026-11` | 15,000 → 12,500 → 11,300 → 10,700; closing 10,700 | ✔ |
| 20 | Update salary | 1 → 1 → `2026-11-01` → `Y` → `16000` | "updated to 16,000.00 EGP"; transaction 1 changes too (no second salary) | ✔ |
| 21 | Update budget | 4 → 2 → `2026-11` → Food → `3500` | "changed from 3,000.00 EGP to 3,500.00 EGP" | ✔ |
| 22 | Delete salary | 10 → `1` → `Y` | Info "its income record will also be removed"; income.txt emptied | ✔ |

## B. Persistence

| # | Test | Expected result | Verified |
|---|---|---|---|
| 23 | Restart the program | "Loaded 6 transactions, 3 budgets, 1 income records"; all data present | ✔ |
| 24 | IDs not reused after delete | After deleting ID 2, a new transaction gets ID 8 (`NEXT_ID` kept in file) | ✔ |
| 25 | Deletion saved | Deleted ID is gone from `transactions.txt` | ✔ |
| 26 | Budget update saved | `budgets.txt` shows the new amount after restart | ✔ |

## C. Invalid input (the program must never crash)

| # | Input | Where | Expected result | Verified |
|---|---|---|---|---|
| 27 | `abc` | main menu | "Invalid input. Please enter a whole number." | ✔ |
| 28 | `0`, `13` | main menu | "Number out of range … between 1 and 12" | ✔ |
| 29 | `5x` | main menu | "Please enter a single whole number only." | ✔ |
| 30 | `-50` | amount | "Amount cannot be negative." | ✔ |
| 31 | `0`, `0.001` | amount | "Amount must be greater than zero." | ✔ |
| 32 | `abc` | amount | "Invalid amount. Please enter a number" | ✔ |
| 33 | `1e9` | amount | "Amount is too large (maximum is 10,000,000 EGP)." | ✔ |
| 34 | `2026-02-30`, `2026-13-01`, `26-11-01` | date | "Invalid date…" | ✔ |
| 35 | `2027-02-29` / `2028-02-29` | date | rejected / accepted (leap year) | ✔ |
| 36 | `2026-1`, `2026-00`, `1999-05` | month | "Invalid month. Use the format YYYY-MM…" | ✔ |
| 37 | empty / `Bad\|desc` | description | "cannot be empty" / "'\|' is not allowed" | ✔ |
| 38 | `10` (category) | category menu | "Number out of range … between 1 and 9" | ✔ |
| 39 | `99` | delete ID | "Transaction with ID 99 does not exist." | ✔ |
| 40 | `x` | delete ID | "Invalid input. Please enter a whole number." | ✔ |
| 41 | `N` at confirmation | delete | "Deletion cancelled." Nothing deleted | ✔ |
| 42 | `maybe` | Y/N prompt | "Please enter Y or N." | ✔ |
| 43 | same month twice | compare | "Please choose two DIFFERENT months." | ✔ |
| 44 | max < min | amount range search | "Maximum must be greater than or equal to minimum." | ✔ |

## D. Edge cases and zero values

| # | Situation | Expected result | Verified |
|---|---|---|---|
| 45 | Empty history: options 3, 8, 9, 10, 11 | "Transaction history is empty…" | ✔ |
| 46 | Analysis of an empty month | "No transactions recorded for 2026-12. Nothing to analyze." | ✔ |
| 47 | Month with expenses but no income | Savings rate "N/A (no income recorded)"; warnings "No income" + "Expenses exceed income" | ✔ |
| 48 | Expenses > income | Negative balance, savings 0, warning "Expenses exceed income by …" | ✔ |
| 49 | Compare with a month of 0 expenses (previous = 0) | % change "N/A (no expenses in previous month)", no division by zero | ✔ |
| 50 | Compare 2026-11 → 2026-12 (current = 0) | "DECREASED by 4,300.00 EGP (100.00%). Spending improved!" | ✔ |
| 51 | Update budget for a month with none | "No budgets exist for 2026-12. Set one first." | ✔ |
| 52 | Report for an empty month | "No transactions or budgets exist … Nothing to report." | ✔ |
| 53 | Category with spending but no budget | Status "No Budget Set" in budget table | ✔ |

## E. Files

| # | Situation | Expected result | Verified |
|---|---|---|---|
| 54 | `Data` folder missing | Created automatically with all 3 files and `reports/`; "Loaded 0 …" | ✔ |
| 55 | `income.txt` deleted | Recreated; salary record rebuilt from transactions ("1 income record(s) were repaired") | ✔ |
| 56 | Corrupted lines (text garbage, `abc` amount, wrong category for type, duplicate ID, negative amount, `2026-02-31`, too few fields, month 13 in budgets) | "8 corrupted or invalid line(s) … ignored"; valid lines still load; files rewritten clean | ✔ |
| 57 | Input ends unexpectedly (Ctrl+Z) | "Input stream closed. All data is saved. Exiting SmartBudget." No infinite loop | ✔ |
