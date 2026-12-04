# SmartBudget – Testing Checklist

Compiled with `g++ -std=c++17 -Wall -Wextra -pedantic`: no errors, no warnings.
✔ = run with scripted input and the result matched. Start with an empty `Data` folder.

## Normal use
| # | Test | Input | Expected | ✔ |
|---|---|---|---|---|
| 1 | Set salary | 1 → 1 → `2026-11` → `15000` | "Salary set for 2026-11: 15000.00 EGP" (ID 1) | ✔ |
| 2 | Other income | 1 → 2 → Freelance, `2000`, `Logo design`, `2026-11-10` | added as ID 2 | ✔ |
| 3 | Monthly income | 1 → 3 → `2026-11` | 2 rows, total 17000.00 EGP | ✔ |
| 4 | Set budgets | 4 → 1 → `2026-11` → Food `3000`; Shopping `1000` | success messages | ✔ |
| 5 | Duplicate budget | 4 → 1 → `2026-11` → Food | "A budget already exists … Use option 2" | ✔ |
| 6 | Update budget | 4 → 2 → `2026-11` → Food → `3200` | "Food budget … is now 3200.00 EGP" | ✔ |
| 7 | Add expenses | Food 2500, Food 800, Shopping 1200 (Nov); Transport 300, Food 1000 (Oct) | IDs 3–7; warning "You exceeded your Food budget" | ✔ |
| 8 | Duplicate salary | 2 → Income → Salary → `2026-11-25` | "This month already has a salary" | ✔ |
| 9 | Update salary | 1 → 1 → `2026-11` → Y → `16000` | "Salary updated"; still only one salary | ✔ |
| 10 | Dashboard | main menu | Month 2026-11, Income 18000, Expenses 4500, Balance 13500, Savings rate 75.00%, budget warnings | ✔ |
| 11 | Budget status | 4 → 3 → `2026-11` | Food 3200/3300 −100 red bar Exceeded; Shopping 1000/1200 Exceeded | ✔ |
| 12 | Analysis | 5 → `2026-11` | Income 18000, Expenses 4500, Savings rate 75.00%, Highest Food 3300, Lowest Shopping 1200, Food 73.33% | ✔ |
| 13 | Report | 6 → `2026-11` → Y | report shown; file `Data/reports/report_2026-11.txt` | ✔ |
| 14 | Compare | 7 → `2026-11`, `2026-10` | Oct 1300 vs Nov 4500, difference 3200, +246.15%, "Expenses increased" | ✔ |
| 15 | Search ID | 8 → 1 → `3` | Groceries 2500 | ✔ |
| 16 | Search category | 8 → 2 → Expense → Food | IDs 3, 4, 7 | ✔ |
| 17 | Search amount | 8 → 4 → `1500`, `500` (reversed) | IDs 4, 5, 7 | ✔ |
| 18 | Sort | 9 → 2 | 16000, 2500, 2000, 1200, 1000, 800, 300 | ✔ |
| 19 | History | 11 → `2026-11` | rows in date order with running balance | ✔ |
| 20 | Delete | 10 → `2` → Y | "Transaction 2 deleted"; totals update | ✔ |

## Saving
| # | Test | Expected | ✔ |
|---|---|---|---|
| 21 | Restart | all transactions and budgets are still there | ✔ |
| 22 | ID not reused | after deleting ID 2, the next new transaction is ID 8 (`NEXT_ID`) | ✔ |
| 23 | Old data files | the existing `Data` folder from the earlier version loads correctly | ✔ |

## Wrong input (must not crash)
| # | Input | Expected | ✔ |
|---|---|---|---|
| 24 | `abc` in menu | "Please enter a number." | ✔ |
| 25 | `0`, `13` | "Please choose a number from 1 to 12." | ✔ |
| 26 | `5x` | "Please enter only one number." | ✔ |
| 27 | `-5`, `0` amount | "Amount must be greater than zero." | ✔ |
| 28 | `abc` amount | "Please enter a number…" | ✔ |
| 29 | `1e9` | "Amount is too large" | ✔ |
| 30 | `2026-02-30`, `2027-02-29` | "Invalid date…" (`2028-02-29` accepted: leap year) | ✔ |
| 31 | `2026-13` | "Invalid month…" | ✔ |
| 32 | empty / `a\|b` description | error message | ✔ |
| 33 | delete `x` / `99` | "Please enter a number." / "Transaction 99 does not exist." | ✔ |
| 34 | same month twice in compare | "Please choose two different months." | ✔ |
| 35 | empty month in analysis | "No transactions in 2026-12." | ✔ |

## Files
| # | Situation | Expected | ✔ |
|---|---|---|---|
| 36 | `Data` folder deleted | folder, `transactions.txt`, `budgets.txt`, `reports/` created | ✔ |
| 37 | Damaged lines (garbage, `abc` amount, duplicate ID, wrong category) | "4 damaged line(s) … skipped"; good lines still load | ✔ |
| 38 | Input ends (Ctrl+Z) | "Input closed. Data is saved. Goodbye!" | ✔ |
