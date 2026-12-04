# SmartBudget – Testing Checklist

Compiled with `g++ -std=c++17 -Wall -Wextra -pedantic`: no errors, no warnings.
✔ = run by a test script that clicks the buttons, fills the forms and answers the
messages, and the result matched. Start with an empty `Data` folder.

## Normal use
| # | Test | Steps | Expected | ✔ |
|---|---|---|---|---|
| 1 | Data folder | start the program | `Data/transactions.txt`, `budgets.txt` created | ✔ |
| 2 | Set salary | Set Monthly Income → `2026-11`, `15000` | added as ID 1; "Salary set for 2026-11" | ✔ |
| 3 | Other income | Add Income → Freelance, `2000`, `Logo design`, `2026-11-10` | added as ID 2 | ✔ |
| 4 | Set budgets | Set Budget → `2026-11`, Food, `3000`; again Shopping `1000` | Budget Status page appears | ✔ |
| 5 | Update budget | Set Budget → `2026-11`, Food, `3200` | asks "already exists (3000.00 EGP). Update it to 3200.00 EGP?" → Yes | ✔ |
| 6 | Add expenses | Food 2500, Food 800, Shopping 1200 (Nov); Transportation 300, Food 1000 (Oct) | IDs 3–7, table has 7 rows; warning boxes "You exceeded your Food / Shopping budget" | ✔ |
| 7 | Duplicate salary | Add Income → Salary, date `2026-11-25` | "This month already has a salary…"; still 7 rows | ✔ |
| 8 | Update salary | Set Monthly Income → `2026-11`, `16000` | asks "already 15000.00 EGP. Change it to 16000.00 EGP?" → Yes; file updated | ✔ |
| 9 | Dashboard | look at the top | Income 18000, Expenses 4500, Balance 13500, Savings rate 75.00%, "Food budget exceeded / Shopping budget exceeded" | ✔ |
| 10 | Budget status | Budget Status → `2026-11` | Food 3200 / 3300 / −100 red bar Exceeded; Shopping 1000 / 1200 Exceeded | ✔ |
| 11 | Analysis | Financial Analysis → `2026-11` | Savings rate 75.00%, Highest Food 3300, Lowest Shopping 1200, Food 73.33% | ✔ |
| 12 | Report | Monthly Report → `2026-11` → Yes | report shown; file `Data/reports/report_2026-11.txt` | ✔ |
| 13 | Compare | Compare Months → `2026-11`, `2026-10` | Oct 1300 vs Nov 4500, +246.15%, "Expenses increased" | ✔ |
| 14 | History | History → `2026-11` | rows in date order with running balance | ✔ |
| 15 | Search ID | Search → ID, `3` | 1 row (Groceries 2500) | ✔ |
| 16 | Search category | Search → Expense category, `food` (small letters) | 3 rows | ✔ |
| 17 | Search amount | Search → Amount range, `1500`, `500` (reversed) | 3 rows | ✔ |
| 18 | Search type | Search → Type, `income` | 2 rows | ✔ |
| 19 | Search date | Search → Date, `2026-11-03` | 1 row | ✔ |
| 20 | Sort | Sort → Amount (high to low) | 16000, 2500, 2000, 1200, 1000, 800, 300 | ✔ |
| 21 | Delete | Delete → `2` → Yes | shows the details first; 6 rows; "Logo design" removed from the file | ✔ |

## Saving
| # | Test | Expected | ✔ |
|---|---|---|---|
| 22 | Restart | all transactions and budgets are still there | ✔ |
| 23 | ID not reused | after deleting ID 2, the next new transaction is ID 8 (`NEXT_ID`) | ✔ |
| 24 | Old data files | the existing `Data` folder from the console version loads correctly | ✔ |

## Wrong input (must not crash; the form opens again)
| # | Input | Expected | ✔ |
|---|---|---|---|
| 25 | amount `abc` | "Please enter a number, for example 250 or 99.50." | ✔ |
| 26 | amount `12abc` | "Please enter digits only." | ✔ |
| 27 | amount `-5`, `0` | "Amount must be greater than zero." | ✔ |
| 28 | amount `1e9` | "Amount is too large (maximum 10,000,000 EGP)." | ✔ |
| 29 | empty description | "The description cannot be empty." | ✔ |
| 30 | description `a\|b` | "The character \| is not allowed." | ✔ |
| 31 | date `2026-02-30`, `2027-02-29` | "Invalid date…" (`2028-02-29` accepted: leap year) | ✔ |
| 32 | month `2026-13` | "Invalid month. Use YYYY-MM…" | ✔ |
| 33 | same month twice in Compare | "Please choose two different months." | ✔ |
| 34 | delete `x` / `99` | "Please enter a number." / "Transaction 99 does not exist." | ✔ |
| 35 | budget `0` | "Amount must be greater than zero." | ✔ |
| 36 | report for an empty month | "No transactions in 2030-01." | ✔ |
| 37 | Cancel in any form | nothing changes, no window stays open | ✔ |

## Files
| # | Situation | Expected | ✔ |
|---|---|---|---|
| 38 | Damaged lines (garbage, `abc` amount, duplicate ID, wrong category) | warning "4 damaged line(s) … skipped"; good lines still load | ✔ |
| 39 | `Data` folder deleted | folder, files and `reports/` created again | ✔ |
