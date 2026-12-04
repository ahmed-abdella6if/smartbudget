# SmartBudget – Project Documentation
Programming Applications using C++ · C++17 console application

## 1. Overview
SmartBudget helps a person manage their money. The user records income and expenses,
sets a spending budget for each category, and sees an analysis, a monthly report and a
comparison between two months. Data is saved in text files. Currency: EGP.

## 2. Problem Statement
Many people don't know where their money goes, whether they spend more than planned,
or how much they save each month.

## 3. Objectives
- Record income and expenses with category, amount, date and description.
- Set monthly budgets and warn the user when a budget is almost used or exceeded.
- Calculate totals, balance, savings rate and category percentages.
- Compare two months and produce a monthly report.
- Save all data permanently and never crash on wrong input.

## 4. Main Features (main menu)
1 Set Monthly Income · 2 Add Transaction · 3 View All · 4 Monthly Budget · 5 Financial Analysis ·
6 Monthly Report (+ save to file) · 7 Compare Months · 8 Search · 9 Sort · 10 Delete ·
11 Transaction History (running balance) · 12 Exit

The main screen shows a **dashboard** with the latest month's income, expenses, balance,
savings rate and budget warnings. Colors are used everywhere: green = income / OK,
red = expense / error, yellow = warning.

## 5. Architecture
```
                     main.cpp
                        |
                  FinanceManager  (menus + dashboard, saves after every change)
        +---------------+---------------+---------------+
        |               |               |               |
 TransactionManager  BudgetManager   Analysis       FileManager
    Student 1         Student 2      Student 3       Student 4
        \_______________ all use Models.h and UI.h _______/
```
- `Models.h`: the `Transaction` and `Budget` structs and the category lists.
- `UI`: colors, boxed titles and the safe input functions.
- Every money amount is a `Transaction`. The monthly salary is an Income transaction with
  category *Salary*, so total income is always "sum of income transactions" and nothing is
  counted twice.

## 6. Data Structures
| Structure | Purpose |
|---|---|
| `struct Transaction` | id, type, category, amount, description, date |
| `struct Budget` | month (YYYY-MM), category, amount |
| `std::vector<Transaction>`, `std::vector<Budget>` | lists of records, kept as private members of the manager classes |
| `std::vector<double>` | total spent per category (Analysis) |
| `int daysInMonth[12]` | date validation |
| Classes: `TransactionManager`, `BudgetManager`, `FileManager`, `FinanceManager` | encapsulation: private data, public functions |

## 7. Algorithms
| Algorithm | Function | Complexity |
|---|---|---|
| Binary search | `TransactionManager::searchByID` | O(log n) (the list is always sorted by ID) |
| Linear search | `searchByCategory/Type/Amount/Date`, `findSalary`, `findBudget` | O(n) |
| Bubble sort (stops early when already sorted) | `Analysis::sortTransactions` | O(n²) |
| Maximum / minimum search | `findHighestSpendingCategory`, `findLowestSpendingCategory` | O(n) |
| Running total | `TransactionManager::displayHistory` | O(n) |
| Leap-year date check | `UI::isValidDate` | O(1) |

Formulas (every division is protected against zero):
```
Remaining Balance   = Total Income - Total Expenses
Savings Rate        = Remaining Balance / Total Income * 100          (N/A if income = 0)
Category Percentage = Category Expenses / Total Expenses * 100
Remaining Budget    = Budget - Actual Expenses
Budget Usage        = Actual Expenses / Budget * 100                  (0 if no budget)
Difference          = Current Month - Previous Month
Percentage Change   = Difference / Previous Month * 100               (N/A if previous = 0)
```

## 8. File Handling
- `Data/transactions.txt`: first line `NEXT_ID|8` (the next free ID, so IDs are never
  reused), then one line per transaction: `3|Expense|Food|2500.00|Groceries, Carrefour|2026-11-03`
- `Data/budgets.txt`: `2026|11|Food|3000.00`
- `Data/reports/report_2026-11.txt`: exported reports.
- `|` separates the fields because descriptions can contain spaces and commas. The program
  doesn't allow `|` inside a description.
- At startup the files are loaded with `ifstream` + `getline`. A damaged line (wrong number
  of fields, text instead of a number, wrong category, invalid date, duplicate ID) is skipped
  and counted, and the user is warned. Missing files and folders are created.
- After every change the whole file is rewritten with `ofstream`, so deletions and updates
  are saved immediately.

## 9. Input Validation
All input goes through `UI::read...()` functions. They repeat the question until the answer is valid.

| Wrong input | Result |
|---|---|
| letters instead of a number | `cin.fail()` → `cin.clear()` + `cin.ignore()` → "Please enter a number." |
| `12abc` | "Please enter only one number." |
| menu number out of range | "Please choose a number from 1 to 12." |
| negative or zero amount | "Amount must be greater than zero." |
| `2026-02-30`, `2027-02-29`, `26-1-5` | "Invalid date. Use YYYY-MM-DD" |
| `2026-13` | "Invalid month. Use YYYY-MM" |
| empty description or `\|` | error message |
| ID that does not exist | "Transaction 99 does not exist." |
| second salary for the same month | "Use option 1 to change it." |
| same month compared twice | "Please choose two different months." |

## 10. Team Responsibilities
| Student | File | Main functions |
|---|---|---|
| Student 1 `[Name]` `[ID]` | TransactionManager | `addTransaction`, `deleteTransaction`, `searchByID` (binary search), `searchByCategory/Type/Amount/Date`, `setMonthlyIncome`, `displayHistory` |
| Student 2 `[Name]` `[ID]` | BudgetManager | `setCategoryBudget`, `updateCategoryBudget`, `calculateCategoryExpenses`, `calculateRemainingBudget`, `calculateBudgetUsage`, `checkBudgetLimit`, `displayBudgets` |
| Student 3 `[Name]` `[ID]` | Analysis | `calculateTotalIncome/Expenses`, `calculateSavingsRate`, `calculateCategoryTotals`, `findHighest/LowestSpendingCategory`, `compareMonthlyExpenses`, `sortTransactions` (bubble sort) |
| Student 4 `[Name]` `[ID]` | FileManager | `saveTransactionsToFile`, `loadTransactionsFromFile`, `saveBudgetsToFile`, `loadBudgetsFromFile`, `generateMonthlyReport`, `exportReportToFile` |
| Together | FinanceManager, UI, main | menus, dashboard, safe input |

## 11. Important Functions Explained

**`searchByID(id)`** (Student 1). Input: an ID. Returns: its position, or -1.
How: binary search. Look at the middle element; if its ID is smaller, search the right half,
otherwise the left half, until it is found. It works because new IDs are always bigger, so the
list stays sorted by ID. Concepts: loops, vectors, O(log n).

**`setMonthlyIncome(month, amount)`** (Student 1). If the month already has a salary, its
amount is changed; otherwise a new Income/Salary transaction is added. Returns true if it
updated. This guarantees only one salary per month.

**`displayHistory(month)`** (Student 1). Gets the month's transactions, sorts them by date,
then adds income and subtracts expenses one by one, printing the balance after each.

**`checkBudgetLimit(transactions, month, category)`** (Student 2). Returns "No Budget",
"Exceeded" (usage > 100%), "Near Limit" (usage ≥ 80%) or "Within Budget". It uses
`calculateBudgetUsage`, which returns 0 when there is no budget, so there is no division by zero.

**`calculateCategoryExpenses(...)`** (Student 2). Adds up transactions that are an
**Expense**, in that category, in that month. The type check matters because "Other" is both
an income and an expense category.

**`calculateCategoryTotals(...)`** (Student 3). Makes a vector with one total per expense
category, then goes through the transactions once and adds each expense to its category.

**`findHighestSpendingCategory(totals)`** (Student 3). Keeps the index of the biggest total
seen so far. Returns -1 if nothing was spent. The lowest works the same way but ignores
categories with 0.

**`compareMonthlyExpenses(prev, current)`** (Student 3). Difference = current − previous;
percentage = difference / previous × 100, or N/A if previous is 0. Prints increased/decreased.

**`sortTransactions(list, type)`** (Student 3). Bubble sort: compares neighbours and swaps
them if they are in the wrong order. `shouldSwap` decides the order (amount up or down, date,
category). It stops early if a pass makes no swap. It sorts a copy, so the saved list stays in ID order.

**`loadTransactionsFromFile(list, nextId)`** (Student 4). Reads each line, splits it on `|`,
converts numbers with `stoi`/`stod` inside `try/catch`, and checks every field. Returns the number of damaged lines skipped.

**`generateMonthlyReport(...)`** (Student 4). Writes the report into an `ostringstream`
(works like `cout`) and returns it as a string. The same text is shown on screen and saved
to the file by `exportReportToFile`.
