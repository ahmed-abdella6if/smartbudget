# SmartBudget – Presentation Outline (4 students, ~11 slides)

## Slide 1 – Title
SmartBudget – Personal Finance & Budget Analyzer · C++17 Windows desktop app
Team: `[Student 1]`, `[Student 2]`, `[Student 3]`, `[Student 4]` · `[Instructor]` · `[Date]`

## Slide 2 – Problem & Goal
People don't know where their money goes or whether they overspend. SmartBudget records
income and expenses, checks budgets, analyzes spending and saves everything to files.

## Slide 3 – Architecture & Interface
- Diagram: `main → FinanceManager (window) → TransactionManager | BudgetManager | Analysis | FileManager`
- Show a screenshot of the main window: sidebar with the buttons, dashboard cards (income,
  expenses, balance, savings rate), budget warnings, and the colored transactions table.
- One sentence on how it works: Windows sends *messages* (click, resize, paint) and
  `handleMessage` answers each one with a `switch`.

---

## Slides 4–5 – Student 1: Transaction Management
**Name:** `[Student 1 Name]` · **ID:** `[Student 1 ID]`
**Functions:** `addTransaction`, `deleteTransaction`, `searchByID`, `searchByCategory/Type/Amount/Date`, `setMonthlyIncome`, `displayHistory`
**Contribution:** every transaction gets a unique ID that is never reused; fast binary search
by ID; only one salary per month; monthly history with a running balance.

Flowchart – `searchByID` (Binary Search):
```
        [Start: id]
            |
    low = 0, high = size-1
            |
   +--> <low <= high?> --No--> [return -1]
   |        | Yes
   |   middle = (low+high)/2
   |   <list[middle].id == id?> --Yes--> [return middle]
   |        | No
   |   <list[middle].id < id?>
   |     Yes: low = middle+1     No: high = middle-1
   +--------+
```

## Slides 6–7 – Student 2: Budget Management
**Name:** `[Student 2 Name]` · **ID:** `[Student 2 ID]`
**Functions:** `setCategoryBudget`, `updateCategoryBudget`, `calculateCategoryExpenses`, `calculateRemainingBudget`, `calculateBudgetUsage`, `checkBudgetLimit`, `displayBudgets`
**Contribution:** a budget per category per month; usage % with protection against
division by zero; status and a colored usage bar (green / yellow / red).

Flowchart – `checkBudgetLimit`:
```
[Start: month, category]
        |
  <budget exists?> --No--> [return "No Budget"]
        | Yes
  usage = spent / budget * 100
  <usage > 100?> --Yes--> [return "Exceeded"]
        | No
  <usage >= 80?> --Yes--> [return "Near Limit"]
        | No
  [return "Within Budget"]
```

## Slides 8–9 – Student 3: Financial Analysis & Sorting
**Name:** `[Student 3 Name]` · **ID:** `[Student 3 ID]`
**Functions:** `calculateTotalIncome/Expenses`, `calculateSavings`, `calculateSavingsRate`, `calculateAverageExpense`, `calculateCategoryTotals`, `findHighest/LowestSpendingCategory`, `analyzeFinances`, `compareMonthlyExpenses`, `sortTransactions`
**Contribution:** all the financial math (every formula protected against division by zero),
month comparison, and a hand-written bubble sort with 4 sort orders.

Flowchart – `sortTransactions` (Bubble Sort):
```
for pass = 0 .. n-2:
    swapped = false
    for i = 0 .. n-2-pass:
        if shouldSwap(list[i], list[i+1]):
            swap them; swapped = true
    if not swapped: stop      (already sorted)
```
Flowchart – `compareMonthlyExpenses`:
```
prev = expenses(previous month); cur = expenses(current month)
diff = cur - prev
<prev == 0?> Yes -> change = "N/A"     No -> change = diff / prev * 100
<diff > 0?> "increased"   <diff < 0?> "decreased (improved)"   else "no change"
```

## Slides 10–11 – Student 4: Files & Reports
**Name:** `[Student 4 Name]` · **ID:** `[Student 4 ID]`
**Functions:** `saveTransactionsToFile`, `loadTransactionsFromFile`, `saveBudgetsToFile`, `loadBudgetsFromFile`, `generateMonthlyReport`, `exportReportToFile`
**Contribution:** a simple `|`-separated file format; missing files are created; damaged
lines are skipped instead of crashing; the monthly report can be saved as a text file.

Flowchart – `loadTransactionsFromFile`:
```
[Start] -> <file opened?> --No--> [return: no data]
              | Yes
   +--> <read a line?> --No--> [return number of bad lines]
   |          | Yes
   |    <empty or # comment?> --Yes--> (next line)
   |    split on '|'
   |    <"NEXT_ID|n"?> --Yes--> nextId = n
   |    <6 fields, numbers OK, category OK, date OK, ID increasing?>
   |        Yes -> add to list        No -> badLines++
   +----------+
```

## Final slide – Demo & Conclusion
Demo (about 3 minutes):
1. Set Monthly Income → Set Budget (Food) → Add Expense until the warning box appears;
   watch the dashboard cards change.
2. Type `abc`, `-5` and `2026-02-30` in a form to show the error messages.
3. Financial Analysis → Monthly Report (save the file) → Compare Months.
4. Search for `food`, Sort by amount, select a row and press Delete.
5. Close the window, open the program again, and show that the data is still there.

Testing: 39 tests passed. What we learned: classes, vectors, searching/sorting, file handling, validation.
