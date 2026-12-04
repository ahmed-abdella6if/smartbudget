# SmartBudget – Personal Finance & Budget Analyzer
### Project Documentation · Programming Applications using C++ · C++17

---

## 1. Project Overview
SmartBudget is a console application for managing personal finances. The user records monthly
income and expenses, sorts them into categories, sets a spending budget for each category, and
gets analysis, monthly reports and month-to-month comparisons. All data is stored in text files,
so nothing is lost when the program closes. The currency is the Egyptian Pound (EGP).

## 2. Problem Statement
Many people don't know where their money goes. They can't say how much they spend on food or
transport, whether they went over their planned budget, or how much they actually save each
month. Without this information it is hard to make good spending decisions.

## 3. Project Objectives
1. Record income and expenses accurately, with category, date and description.
2. Let the user plan spending with monthly budgets per category, and warn them before and after a budget is exceeded.
3. Turn raw transactions into useful figures: totals, balance, savings rate, category shares, highest and lowest category.
4. Show trends by comparing two months.
5. Produce a monthly report that can be exported.
6. Store data permanently and safely, and never crash on invalid input.

## 4. Main Features
| Menu | Feature |
|---|---|
| 1 | Monthly salary (one per month, can be updated) + extra income sources + total monthly income |
| 2 | Add income/expense transaction with validated category, amount, description and date |
| 3 | View all transactions with totals |
| 4 | Set / update / view monthly category budgets with usage %, remaining budget and status |
| 5 | Financial analysis of a month (10 indicators + warnings) |
| 6 | Monthly report, displayed and exportable to `Data/reports/report_YYYY_MM.txt` |
| 7 | Compare the expenses of two months (difference, % change, per-category table) |
| 8 | Search by ID, category, type, amount (exact or range), date, month |
| 9 | Sort by amount ascending/descending, date, category (manual algorithms) |
| 10 | Delete a transaction by ID, with confirmation |
| 11 | Monthly history in date order with a running balance |
| 12 | Exit |

## 5. Technical Architecture

```
                          main.cpp
                             |
                      FinanceManager            (menus, coordination, saving)
     +-----------+-----------+-----------+-----------+
     |           |           |           |           |
TransactionMgr IncomeMgr  BudgetMgr   FileManager  ReportGenerator
 (Student 1)  (Student 2) (Student 2) (Student 4)  (Student 4)
     |                                               |
     +---- const vector<Transaction>& ----> Analysis + Sorting (Student 3)
Shared helpers: InputValidator (S1), ConsoleUI
```

- **Each manager owns its own data** in a `private` vector. Other modules only get a
  `const` reference through `getAll()`, so they can read the data but not change it.
- **Analysis and Sorting don't store anything.** They receive data and return results, which makes
  them easy to test and explain.
- **FinanceManager is the only class that connects modules.** For example, deleting a transaction calls
  `TransactionManager::deleteTransaction` and then `IncomeManager::removeByTransactionId`, then saves both files.
- **Single source of truth:** every amount of money is a `Transaction`. The monthly salary is also
  a transaction (category *Salary*). The `IncomeRecord` only remembers which transaction is the
  salary of a month. This means income can never be counted twice.

### File structure
```
SmartBudget/
  main.cpp
  include/  Transaction.h Budget.h IncomeRecord.h InputValidator.h ConsoleUI.h
            TransactionManager.h IncomeManager.h BudgetManager.h Analysis.h Sorting.h
            FileManager.h Reports.h FinanceManager.h
  src/      (one .cpp per header, except Budget.h and IncomeRecord.h which only hold structs)
  Data/     transactions.txt budgets.txt income.txt reports/
  docs/     this documentation
```

## 6. Data Structures Used
| Structure | Where | Purpose |
|---|---|---|
| `struct Transaction` | Transaction.h | id, type, category, amount, description, date |
| `struct Budget` | Budget.h | year, month, category, amount |
| `struct IncomeRecord` | IncomeRecord.h | monthly salary + linked transaction ID |
| `struct CategoryAmount` | Analysis.h | category, amount, percentage (analysis result) |
| `struct LoadResult` | FileManager.h | loaded / skipped counters for one file |
| `enum class BudgetStatus` | Budget.h | NoBudget, WithinBudget, NearLimit, Exceeded |
| `std::vector<T>` | all managers | dynamic lists of records |
| Fixed arrays | Transaction.cpp, Analysis.cpp | category lists, per-category totals (`double totals[9]`) |
| `std::set` | FileManager.cpp | detect duplicate IDs/keys while loading, in O(log n) |
| Classes with private members | TransactionManager, IncomeManager, BudgetManager, FileManager, ReportGenerator, FinanceManager | encapsulation |

## 7. Algorithms Used
| Algorithm | Function | Complexity | Why this algorithm |
|---|---|---|---|
| **Binary search** | `TransactionManager::searchByID` | O(log n) | The vector is always sorted by ID (new IDs are larger and are appended) |
| **Linear search** | `searchByCategory/Type/Amount/Date/Month`, `findBudget`, `findRecord` | O(n) | The data is not sorted by these fields |
| **Selection sort** | `Sorting::selectionSortByAmount`, `selectionSortByCategory` | O(n²) comparisons, ≤ n−1 swaps | Simple, and uses few swaps |
| **Insertion sort** | `Sorting::insertionSortByDate`, `TransactionManager::sortByIdAfterLoading` | O(n²) worst, O(n) nearly sorted | Stable (same-date items keep their order), and fast on nearly sorted data |
| **Max / min search** | `findHighestSpendingCategory`, `findLowestSpendingCategory` | O(9) | Scan the 9 category totals and keep the best |
| **Single-pass accumulation** | `Analysis::calculateCategoryBreakdown` | O(n) | Totals for all categories in one loop |
| **Running total** | `TransactionManager::displayHistory` | O(n) after sorting | Balance after each transaction |
| **Calendar validation** | `InputValidator::isValidDate`, `isLeapYear` | O(1) | Real dates only (2027-02-29 is rejected, 2028-02-29 is accepted) |
| **Data repair** | `IncomeManager::synchronizeWithTransactions` | O(n·m) | Keeps `income.txt` consistent with `transactions.txt` |

### Formulas implemented
```
Total Income            = sum of Income transactions in the month
Total Expenses          = sum of Expense transactions in the month
Remaining Balance       = Total Income - Total Expenses
Savings                 = Remaining Balance if > 0, otherwise 0
Savings Rate            = (Remaining Balance / Total Income) * 100        -> N/A if income = 0
Category Percentage     = (Category Expenses / Total Expenses) * 100       -> 0 if expenses = 0
Remaining Budget        = Budget Amount - Actual Expenses
Budget Usage Percentage = (Actual Expenses / Budget Amount) * 100          -> N/A if no budget
Difference              = Current Month Expenses - Previous Month Expenses
Percentage Change       = (Difference / Previous Month Expenses) * 100     -> N/A if previous = 0
```
Every division is guarded so that a zero denominator never reaches it.

## 8. File Handling Approach
- **Format:** plain text, one record per line, fields separated by `|`. `|` was chosen because
  descriptions may contain spaces and commas. Input validation does not allow `|` in descriptions.
  Lines starting with `#` are comments.
  ```
  transactions.txt   NEXT_ID|9
                     3|Expense|Food|2500.00|Groceries, Carrefour|2026-11-03
  budgets.txt        2026|11|Food|3000.00
  income.txt         2026|11|16000.00|1|2026-11-01|November salary
  ```
- **Start-up:** `ensureDataFiles()` creates `Data/`, `Data/reports/` and any missing file. It never
  overwrites existing data. Then all three files are loaded.
- **Validation while loading:** each line is split, every field is parsed (`std::stoi` / `std::stod`
  inside `try/catch`) and checked: valid type and category, amount > 0, real date, no duplicate ID.
  Bad lines are skipped and counted, and the user sees a warning. One bad line never stops the rest
  of the file from loading.
- **Saving:** after every change the affected file is rewritten in full. This is how deletions and
  updates reach the disk. Writing uses a **safe save**: the data goes to `file.tmp` first, then
  `file.tmp` replaces the real file. If the program crashes while writing, the old file is still intact.
- **IDs are never reused:** the `NEXT_ID` line stores the next free ID. After loading,
  `nextId = max(NEXT_ID, largest ID + 1)`, so even a damaged `NEXT_ID` can't cause duplicates.
- **Cross-file consistency:** `synchronizeWithTransactions()` repairs `income.txt` against
  `transactions.txt`. It removes broken links and rebuilds missing salary records.

## 9. Input Validation
All input goes through `InputValidator`. Each function loops until the input is valid.

| Problem | How it is handled |
|---|---|
| Letters where a number is expected | `cin >> n` fails → `cin.clear()` + `cin.ignore(max, '\n')` → error → ask again |
| `12abc`, `5 7` | The rest of the line is read and must be empty |
| Menu/category out of range | `readInt(min, max)` |
| Negative / zero / tiny (0.001) / huge amounts | `readAmount`: rejects < 0, 0 after rounding to cents, and > 10,000,000 |
| Invalid dates (`2026-02-30`, `26-11-01`, `2026-13-01`) | `isValidDate`: format, month 1–12, days in month, leap years, years 2000–2100 |
| Invalid month (`2026-1`, `2026-00`) | `isValidYearMonth` |
| Empty description, `\|` in description, too long | `readText` |
| Nonexistent ID / deleting a missing ID | Binary search returns −1 → error message |
| Empty history | Each feature checks first: "Transaction history is empty" |
| Duplicate salary / duplicate budget | Detected, and the user is offered an update instead |
| Same month compared with itself | Rejected; the user is asked for a different month |
| Missing / corrupted files | Recreated / skipped with warnings |
| End of input (Ctrl+Z, end of a piped file) | Clean exit (data is already saved), no infinite loop |

## 10. Team Member Responsibilities

| Student | Module | Files | Substantial functions (real logic) |
|---|---|---|---|
| **Student 1** `[Name]` `[ID]` | Transaction Management + Input Validation | TransactionManager.*, InputValidator.* | `addTransaction`, `deleteTransaction`, `searchByID` (binary search), `searchByAmount` (range, cents), `displayHistory` (running balance), `generateTransactionID`, `isValidDate` / `isLeapYear`, `readInt` / `readAmount` (cin.fail handling) |
| **Student 2** `[Name]` `[ID]` | Income + Budget Management | IncomeManager.*, BudgetManager.* | `setMonthlyIncome` (create-or-update, keeps the two files in sync), `synchronizeWithTransactions`, `setCategoryBudget`, `updateCategoryBudget`, `calculateCategoryExpenses`, `calculateBudgetUsage`, `checkBudgetLimit` |
| **Student 3** `[Name]` `[ID]` | Financial Analysis + Sorting | Analysis.*, Sorting.* | `calculateCategoryBreakdown`, `calculateSavingsRate`, `findHighest/LowestSpendingCategory`, `compareMonthlyExpenses`, `calculateExpenseChangePercentage`, `selectionSortByAmount`, `insertionSortByDate` |
| **Student 4** `[Name]` `[ID]` | Data Persistence + Reports | FileManager.*, Reports.* | `loadTransactionsFromFile` (parsing + validation + duplicate detection), `writeFileSafely`, `splitLine`, `save/load` budgets & income, `generateMonthlyReport`, `exportReportToFile` |
| **All** | Integration | FinanceManager.*, ConsoleUI.*, main.cpp | Each student connects their own menu option in `FinanceManager` |

---

## 11. Function Guide (Step 4: explained simply)

Format for each function: **What it does** · **Inputs** · **Returns** · **How it works** · **Why it is needed** · **C++ concepts**

### Student 1
**`int TransactionManager::searchByID(int id) const`**
- *What:* finds a transaction's position from its ID.
- *Inputs:* the ID. *Returns:* the index in the vector, or −1 if not found.
- *How:* binary search. It keeps `low` and `high` bounds and checks the middle element. If the
  middle ID is smaller, it searches the right half; otherwise the left half. It repeats until
  found or `low > high`.
- *Why:* used by delete, update and search. It is fast because the list is always sorted by ID.
- *Concepts:* loops, conditions, vectors, `const` member function, O(log n).

**`int TransactionManager::addTransaction(type, category, amount, description, date, errorMessage)`**
- *What:* validates and stores a new transaction. *Returns:* the new ID, or −1 (the reason goes in `errorMessage`, passed by reference).
- *How:* checks the type, the category for that type, amount > 0 after rounding, a real date and a
  valid description. Then it gets an ID from `generateTransactionID()` and `push_back`s the struct.
- *Why:* the only way transactions enter the system, so all data is guaranteed valid.
- *Concepts:* structs, pass-by-reference, validation, vectors.

**`bool TransactionManager::deleteTransaction(int id)`**
- *How:* binary search for the index, then `vector::erase`. Erasing keeps the order, so the list stays sorted by ID.
- *Returns:* `false` if the ID doesn't exist.

**`void TransactionManager::displayHistory(const std::string& yearMonth) const`**
- *How:* filters the month, sorts it by date (insertion sort), then adds income and subtracts
  expenses to print a running balance after each line.
- *Why:* shows how the money changed during the month.

**`bool InputValidator::isValidDate(const std::string& date)`**
- *How:* checks that the length is 10, there are `-` at positions 4 and 7, all other characters
  are digits, the year is 2000–2100 and the month is 1–12. Then it checks the day is
  1..`daysInMonth(year, month)`, where `daysInMonth` uses `isLeapYear`: (y%4==0 && y%100!=0) || y%400==0.
- *Concepts:* string processing, arrays (`days[12]`), boolean logic.

**`int InputValidator::readInt(prompt, min, max)`**
- *How:* `cin >> value`. If that fails, `cin.clear()` resets the stream and `cin.ignore()` throws
  away the bad characters. Then it checks nothing extra was typed, checks the range, and loops until valid.
- *Why:* prevents the classic infinite loop and crash on letters.

### Student 2
**`bool IncomeManager::setMonthlyIncome(tm, amount, date, description, wasUpdate, message)`**
- *What:* sets or updates the salary for the month of `date`.
- *How:* `findRecord(year, month)`. If a record exists, it updates that record and its linked
  transaction together. If not, it creates an Income/Salary transaction through `TransactionManager`
  and stores an `IncomeRecord` with the new transaction ID.
- *Why:* allows only one salary per month and keeps the two files consistent.
- *Concepts:* object references between classes, struct linking by ID.

**`int IncomeManager::synchronizeWithTransactions(const vector<Transaction>&)`**
- *How:* four repair passes: remove broken links, copy the correct values from transactions,
  remove duplicate months, and create records for salaries that have none. *Returns:* the number of repairs.

**`double BudgetManager::calculateCategoryExpenses(transactions, category, year, month) const`**
- *How:* adds the amounts where type == Expense **and** category matches **and** month matches.
  Checking the type matters because "Other" exists in both the income and expense lists.

**`bool BudgetManager::calculateBudgetUsage(..., double& usagePercent) const`**
- *How:* `usage = spent / budget * 100`. Returns `false` when there is no budget, which avoids division by zero.

**`BudgetStatus BudgetManager::checkBudgetLimit(...) const`**
- *How:* no budget → NoBudget; spent > budget (compared in cents) → Exceeded; usage ≥ 80% → NearLimit; otherwise WithinBudget.
- *Concepts:* `enum class`, decision logic, floating-point safety.

**`bool BudgetManager::setCategoryBudget(...)`**: validates the month, category and amount, then rejects duplicates with `findBudget`.

### Student 3
**`vector<CategoryAmount> Analysis::calculateCategoryBreakdown(transactions, yearMonth)`**
- *How:* an array `double totals[9]`. For each expense in the month, it finds the category index
  and adds the amount there. Then `percentage = total / allExpenses * 100`, which is 0 when there are no expenses.
- *Why:* used for highest/lowest category, percentages, reports and comparison. Done in one pass, O(n).

**`bool Analysis::findHighestSpendingCategory(...)` / `findLowestSpendingCategory(...)`**
- *How:* max/min search over the breakdown. Only categories with spending > 0 count, otherwise the
  lowest would always be an unused category. Returns `false` if the month has no expenses.

**`bool Analysis::calculateSavingsRate(transactions, yearMonth, double& rate)`**
- *How:* `rate = (income − expenses) / income * 100`. Returns `false` if income = 0. A negative rate means overspending.

**`void Analysis::compareMonthlyExpenses(transactions, m1, m2)`**
- *How:* the earlier month becomes "previous" (the "YYYY-MM" strings compare in time order). It
  computes the difference and % change (N/A if previous = 0), gives a verdict, and prints a per-category difference table.

**`void Sorting::selectionSortByAmount(vector<Transaction>& list, bool ascending)`**
- *How:* for each position i, it finds the smallest (or largest) element in [i, n) and swaps it
  into position i. Ties are ordered by ID. O(n²) comparisons.

**`void Sorting::insertionSortByDate(vector<Transaction>& list)`**
- *How:* takes each element and shifts larger dates one place right until its spot is found. It
  is stable, and ISO dates compare correctly as strings.

### Student 4
**`LoadResult FileManager::loadTransactionsFromFile(vector<Transaction>&, int& nextId) const`**
- *How:* `ifstream` + `getline`. It skips comments and blank lines, reads `NEXT_ID`, then
  `splitLine(line, '|')`. A line needs exactly 6 fields. It parses them with `stoi`/`stod` in
  `try/catch`, validates every field, and rejects duplicate IDs using `std::set`.
- *Returns:* counts of loaded and skipped lines. A missing file means empty data, not a crash.

**`bool FileManager::writeFileSafely(path, content) const`**
- *How:* writes `path.tmp` with `ofstream` and checks the stream state, then
  `std::filesystem::rename` puts it over the real file.
- *Why:* a crash during saving can never leave a half-written data file.

**`static vector<string> FileManager::splitLine(const string& line, char delimiter)`**
- *How:* goes through the line character by character. Each delimiter ends a field, and empty
  fields are kept so they can be detected as errors.

**`string ReportGenerator::generateMonthlyReport(transactions, budgetManager, year, month) const`**
- *How:* writes every section (summary, category breakdown, budget status, warnings) into one
  `std::ostringstream` using Analysis and BudgetManager functions.
- *Why:* the same string is shown on screen and exported, so the two always match.

**`bool ReportGenerator::exportReportToFile(report, dir, year, month, outPath) const`**
- *How:* builds `report_YYYY_MM.txt`, creates the folder if needed, writes with `ofstream` and checks the stream.
