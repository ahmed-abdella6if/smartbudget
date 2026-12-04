# SmartBudget – PowerPoint Presentation Outline
Team of 4 · about 12 slides · 12–15 minutes + live demo

---

## Slide 1 – Title
- **SmartBudget – Personal Finance & Budget Analyzer**
- Programming Applications using C++ · C++17 Console Application
- Team: `[Student 1 Name]`, `[Student 2 Name]`, `[Student 3 Name]`, `[Student 4 Name]`
- Instructor: `[Instructor Name]` · `[Date]`

## Slide 2 – Problem & Objectives (presented by all / Student 1)
- Problem: people don't know where their money goes, whether they exceed budgets, or how much they save.
- Objectives: record transactions → plan budgets → analyze → compare months → report → store safely.
- Constraints: standard C++17 only, no database, no GUI, must never crash on invalid input.

## Slide 3 – Architecture (all)
- Use the architecture diagram from the documentation (FinanceManager in the centre, 4 modules around it).
- Key idea: each module owns its data (`private` vectors); only `FinanceManager` connects modules.
- Single source of truth: the salary is also a transaction, so income is never counted twice.
- File structure: `include/` (13 headers), `src/` (11 .cpp), `Data/` (3 text files + reports).

---

## Slides 4–5 – Student 1: Transaction Management & Input Validation
**Student:** `[Student 1 Name]` · **ID:** `[Student 1 ID]`

**Functions implemented**
- `addTransaction()`, `generateTransactionID()`, `deleteTransaction()`
- `searchByID()` (binary search), `searchByCategory/Type/Amount/Date/Month()` (linear search)
- `displayTransactions()`, `displayHistory()` (running balance)
- `InputValidator`: `readInt()`, `readAmount()`, `readDate()`, `isValidDate()`, `isLeapYear()`

**Contribution**
- Every transaction is validated before it is stored. IDs are unique and never reused.
- Binary search works because the vector is always sorted by ID: O(log n).
- Input handling uses `cin.fail()`, `clear()` and `ignore()`, and rejects input like "12abc", so it never loops forever or crashes.

**Flowchart – `searchByID()` (Binary Search)**
```
          [Start: id]
              |
      low = 0, high = n-1
              |
     +--> < low <= high ? > --No--> [Return -1 (not found)]
     |        | Yes
     |  middle = low + (high-low)/2
     |        |
     |  < list[middle].id == id ? > --Yes--> [Return middle]
     |        | No
     |  < list[middle].id < id ? >
     |     | Yes            | No
     |  low = middle+1   high = middle-1
     +-----+----------------+
```

**Flowchart – `addTransaction()`**
```
[Start] -> <type valid?> -No-> [error, return -1]
              | Yes
           <category valid for type?> -No-> [error, return -1]
              | Yes
           <amount > 0 and <= 10M?> -No-> [error, return -1]
              | Yes
           <date valid (YYYY-MM-DD, real day)?> -No-> [error, return -1]
              | Yes
           <description 1-40 chars, no '|'?> -No-> [error, return -1]
              | Yes
           id = nextId++ ; build struct ; push_back
              |
           [Return id]
```

---

## Slides 6–7 – Student 2: Income & Budget Management
**Student:** `[Student 2 Name]` · **ID:** `[Student 2 ID]`

**Functions implemented**
- `setMonthlyIncome()` (create or update, one per month), `addIncome()`, `calculateTotalIncome()`, `displayIncomeRecords()`
- `synchronizeWithTransactions()` (repairs data after loading)
- `setCategoryBudget()`, `updateCategoryBudget()`, `calculateCategoryExpenses()`
- `calculateRemainingBudget()`, `calculateBudgetUsage()`, `checkBudgetLimit()`, `displayBudgets()`

**Contribution**
- Budgets are stored per category **per month and year**, and duplicates are prevented.
- Formulas: Remaining = Budget − Spent; Usage = Spent / Budget × 100, guarded against division by zero.
- Status logic: Within (< 80%) · Near Limit (80–100%) · Exceeded (> 100%) · No Budget.
- Only one salary per month, linked to its transaction by ID, so the two files always agree.

**Flowchart – `checkBudgetLimit()`**
```
[Start: year, month, category]
        |
  <budget exists and > 0 ?> --No--> [Return NoBudget]
        | Yes
  spent = calculateCategoryExpenses()   (Expense type + category + month)
  usage = spent / budget * 100
        |
  <spent > budget ?> --Yes--> [Return Exceeded]
        | No
  <usage >= 80% ?> --Yes--> [Return NearLimit]
        | No
  [Return WithinBudget]
```

**Flowchart – `setMonthlyIncome()`**
```
[Start: amount, date] -> year, month from date
        |
  <record for this month exists?>
     | Yes                                  | No
  update linked transaction            addTransaction(Income, Salary)
  + update record                      store IncomeRecord(transactionId)
     |                                      |
  [Return true, "updated"]             [Return true, "set"]
```

---

## Slides 8–9 – Student 3: Financial Analysis & Sorting
**Student:** `[Student 3 Name]` · **ID:** `[Student 3 ID]`

**Functions implemented**
- `calculateTotalIncome()`, `calculateTotalExpenses()`, `calculateBalance()`, `calculateSavings()`, `calculateSavingsRate()`
- `calculateCategoryBreakdown()`, `findHighestSpendingCategory()`, `findLowestSpendingCategory()`
- `calculateAverageExpense()`, `analyzeFinances()`
- `compareMonthlyExpenses()`, `calculateExpenseDifference()`, `calculateExpenseChangePercentage()`
- `Sorting`: `selectionSortByAmount()`, `insertionSortByDate()`, `selectionSortByCategory()`

**Contribution**
- All calculations are filtered by month **and** type, so income is never counted as an expense.
- Every percentage is guarded against division by zero (returns "N/A").
- Two hand-written sorting algorithms (selection and insertion); `std::sort` is not used.

**Flowchart – `compareMonthlyExpenses()`**
```
[Start: month1, month2]
        |
  previous = earlier month, current = later month
  prevExp = totalExpenses(previous); curExp = totalExpenses(current)
  diff = curExp - prevExp
        |
  <prevExp > 0 ?> --No--> percent = "N/A"
        | Yes
  percent = diff / prevExp * 100
        |
  <diff > 0 ?> -Yes-> "INCREASED"   <diff < 0 ?> -Yes-> "DECREASED (improved)"   else "No change"
        |
  print per-category difference table -> [End]
```

**Flowchart – `selectionSortByAmount()`**
```
for i = 0 .. n-2:
    chosen = i
    for j = i+1 .. n-1:
        if list[j] better than list[chosen]   (smaller if ascending, larger if descending; tie -> smaller ID)
            chosen = j
    if chosen != i: swap(list[i], list[chosen])
```

---

## Slides 10–11 – Student 4: Data Persistence & Reports
**Student:** `[Student 4 Name]` · **ID:** `[Student 4 ID]`

**Functions implemented**
- `ensureDataFiles()`, `saveTransactionsToFile()`, `loadTransactionsFromFile()`
- `saveBudgetsToFile()`, `loadBudgetsFromFile()`, `saveIncomeToFile()`, `loadIncomeFromFile()`
- `writeFileSafely()`, `splitLine()`, `parseInt()`, `parseDouble()`
- `generateMonthlyReport()`, `displayReport()`, `exportReportToFile()`

**Contribution**
- Pipe-delimited text format, documented in the README; descriptions may contain spaces and commas.
- Missing files are created automatically. Corrupted lines are skipped and counted, so the program never crashes on bad files.
- Safe saving through a temporary file means data can't be lost during a write. `NEXT_ID` is stored so IDs are never reused.
- The report is built once in an `ostringstream`, then shown on screen and exported, so both are identical.

**Flowchart – `loadTransactionsFromFile()`**
```
[Start] -> <file opens?> --No--> [Return empty list (not an error)]
              | Yes
   +--> <getline succeeds?> --No--> [Return loaded/skipped counts]
   |          | Yes
   |    trim; <empty or '#' line?> --Yes--> (next line)
   |          | No
   |    fields = splitLine(line, '|')
   |    <"NEXT_ID|n" ?> --Yes--> nextId = n --> (next line)
   |          | No
   |    <6 fields AND numbers parse AND type/category/amount/date valid AND id not seen?>
   |          | No --> skipped++ --> (next line)
   |          | Yes
   |    push_back, mark id as seen, loaded++
   +----------+
```

---

## Slide 12 – Live Demo, Testing & Conclusion (all)
**Demo script (about 3 minutes):**
1. Set salary 15,000 for 2026-11 → set Food budget 3,000.
2. Add Food 2,500 (near-limit warning) → Food 600 (exceeded warning).
3. Enter `abc`, `-50` and `2026-02-30`, and show the error messages (no crash).
4. Option 5 analysis → option 6 report → export to file → open the `.txt`.
5. Option 7 compare Oct vs Nov.
6. Exit, restart, option 3: all data is still there.

**Testing:** 57 test cases (normal, persistence, invalid input, zero values, corrupted/missing files), all passing.
**What we learned:** OOP design, algorithms, file I/O, defensive programming, teamwork with modules.
**Possible future work:** recurring transactions, CSV export, multiple users.
