# SmartBudget – Oral Defense Questions & Answers

## Everyone
**Why use classes instead of writing everything in main?**
Each class does one job and hides its data (`private`). Other parts can only use its public
functions. This makes the code easier to understand, test and split between 4 students.

**Difference between `struct` and `class` here?**
We use `struct` for simple data (`Transaction`, `Budget`) and `class` for objects with
private data and functions (`TransactionManager`, `BudgetManager`, …).

**Why pass vectors as `const std::vector<Transaction>&`?**
`&` avoids copying the whole list, and `const` means the function can't change it.

**How do you make sure income isn't counted as an expense?**
Every calculation checks `t.type == "Expense"` (or `"Income"`) as well as the month.

**How does the window work?**
We use the Windows API (`windows.h`), which comes with the compiler. Windows sends our
program *messages*: a button was clicked, the window was resized, it must be painted.
`handleMessage` has a `switch` with one case per message. A click calls `runAction`, which
calls the right function, for example `addTransaction("Expense")`.

**Why didn't you use a GUI library like Qt?**
The project must not need external libraries. The Windows API is already part of every
Windows compiler, so the program builds with just g++ or Visual Studio.

**How do the students' display functions appear in the window?**
They still print with `std::cout`. For a moment we point `cout` at an `ostringstream`
(`std::cout.rdbuf(...)`), so the text goes into a string instead. The window then shows that
string. The color codes inside it (e.g. `"\033[92m"` = green) are turned into real colors.

**How is the input checked without `cin`?**
The form gives us text. `UI::checkAmount` reads it with `std::istringstream`, which works
like `cin`: `in.fail()` means it was not a number, and leftover text (`12abc`) is refused.
Then it checks > 0 and the maximum. If anything is wrong, we show the error and open the
form again.

**How does the form wait for the user?**
`Form::ask` disables the main window and runs its own small message loop until OK or
Cancel is pressed. Then it copies the typed values back into the `Field` list.

## Student 1 – Transactions
**How does `searchByID` work? Complexity?**
Binary search. Look at the middle element: if its ID is smaller, search the right half,
otherwise the left half, until it is found or nothing is left. O(log n): 1,000 items need
at most about 10 steps.

**Why is the list sorted by ID?**
New IDs are always `nextId++`, so they are bigger than all others and are added at the end.
When loading, we only accept IDs in increasing order.

**How are IDs kept unique after deleting?**
`nextId` is saved in the file (`NEXT_ID|8`), so a deleted ID is never used again.

**Why linear search for category?**
The list is sorted by ID, not by category, so we must check every item: O(n).

**How do you stop two salaries in one month?**
`findSalary(month)` looks for an Income/Salary transaction in that month. `setMonthlyIncome`
updates it if found, and adding a second salary through "Add Income" is refused.

**How does the running balance work?**
Sort the month by date, start at 0, add each income and subtract each expense, and print the balance after each row.

## Student 2 – Budgets
**What are your formulas?**
Remaining = budget − spent. Usage = spent / budget × 100.

**How do you avoid division by zero?**
`calculateBudgetUsage` returns 0 when there is no budget (budget ≤ 0), so the division never happens. A budget can't be 0 anyway, because input must be > 0.

**How does `checkBudgetLimit` decide the status?**
No budget → "No Budget"; usage > 100% → "Exceeded"; usage ≥ 80% → "Near Limit"; otherwise "Within Budget".

**How are budgets kept separate per month?**
Each budget stores its month ("2026-11"). `findBudget(month, category)` must match both, and a duplicate is refused.

**Why check the type in `calculateCategoryExpenses`?**
"Other" exists in both the income and expense lists. Without the type check, "Other" income would count as spending.

## Student 3 – Analysis & Sorting
**How do you find the highest category?**
`calculateCategoryTotals` builds one total per category. Then we keep the index of the
biggest total seen so far. For the lowest we ignore categories with 0.

**What if income is 0?**
The savings rate would divide by zero, so `calculateSavingsRate` returns 0 and the screen shows "N/A (no income)".

**What if the previous month has 0 expenses in a comparison?**
The difference is still shown, but the percentage is "N/A" because we can't divide by 0.

**Explain bubble sort and its complexity.**
Compare each pair of neighbours and swap them if they are in the wrong order. After each pass
the largest item reaches the end. That takes up to n passes of n comparisons: O(n²). If a pass
makes no swap, the list is sorted and we stop early.

**How can one function sort 4 different ways?**
`shouldSwap(a, b, sortType)` decides the order: amount up, amount down, date or category.
The bubble sort loop stays the same.

**Why can dates be compared as text?**
In the format YYYY-MM-DD, the alphabetical order is the same as the time order.

**Does sorting change the saved data?**
No. We sort a copy, because the saved list must stay sorted by ID for binary search.

## Student 4 – Files & Reports
**What is your file format?**
One record per line, fields separated by `|`, for example `3|Expense|Food|2500.00|Groceries|2026-11-03`.
We use `|` because descriptions can contain spaces and commas, and the program doesn't allow `|` in descriptions.

**What if a file is missing?**
`ifstream` fails to open, so we start with an empty list. `createDataFolder()` and `save()` create the folder and files.

**What if a line is damaged?**
It is skipped and counted. `stoi`/`stod` throw an exception for text like "abc", and we catch
it with `try/catch`. We also check the number of fields, the category, the date and the ID order.

**How do deletes reach the file?**
After every change the whole file is rewritten from the vector, so a deleted record simply isn't written.

**`ifstream` vs `ofstream`?**
`ifstream` reads (loading), `ofstream` writes (saving, reports). `ofstream` replaces the old content.

**How is the report made?**
It is written into an `ostringstream`, which works like `cout` but builds a string. The same
string is printed on the screen and saved to `Data/reports/report_YYYY-MM.txt`.
