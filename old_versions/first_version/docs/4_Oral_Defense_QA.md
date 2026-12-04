# SmartBudget – Individual Oral Defense: Questions & Model Answers

Tip for everyone: open your own `.cpp` file during the defense and point at the lines you are
explaining. Every answer below refers to real code in the project.

---

## General questions (any student)

**Q: Why is FinanceManager needed? Why not put everything in main?**
A: `main.cpp` only creates a `FinanceManager` and calls `run()`. FinanceManager shows the menus
and connects the modules. Keeping the logic in separate classes means each module can be
understood, tested and changed on its own. It is also how we split the work between four people.

**Q: What is the difference between a struct and a class in your project?**
A: In C++ the only technical difference is the default access (`struct` is public, `class` is
private). We use `struct` for plain data records (`Transaction`, `Budget`, `IncomeRecord`) and
`class` for objects that protect their data and have behaviour (`TransactionManager`,
`BudgetManager`, …). These classes have `private` vectors and `public` methods.

**Q: What is encapsulation? Show an example.**
A: Hiding data and allowing access only through methods. `TransactionManager::transactions` is
`private`. Other modules call `getAll()`, which returns a `const std::vector<Transaction>&`, so
they can read the data but can't modify it. The only way to add data is `addTransaction()`, and
that always validates.

**Q: Why pass vectors by `const&`?**
A: Passing by value would copy the whole vector on every call, which is slow. `&` avoids the
copy, and `const` guarantees the function can't change the data.

**Q: How do you make sure income is not counted as an expense?**
A: Every calculation checks `t.type` as well as the month (`isInMonth`). For example,
`calculateCategoryExpenses` requires type == Expense **and** the category **and** the month. This
matters because "Other" is in both category lists.

**Q: Why did you use `double` for money? Isn't it imprecise?**
A: `double` can't represent some decimals exactly (0.1 + 0.2 ≠ 0.3). We handle this by rounding
every amount to cents on input (`roundToCents`), printing with `setprecision(2)`, and comparing
money in whole cents with `llround(amount * 100)` (for example in `searchByAmount` and `checkBudgetLimit`).

---

## Student 1 – Transactions & Input Validation

**Q: Explain how `searchByID` works and its time complexity.**
A: It's a binary search. `low = 0`, `high = n-1`. In each step we compute `middle`. If
`list[middle].id` equals the ID we return `middle`. If it's smaller, the ID must be to the right,
so `low = middle + 1`; otherwise `high = middle - 1`. When `low > high` the ID isn't there and we
return −1. Each step halves the search range, so it's O(log n). For 1,000 transactions that's at most about 10 comparisons.

**Q: Binary search needs sorted data. How do you guarantee the vector is sorted by ID?**
A: New IDs come from `nextId++`, so every new ID is larger than all existing ones, and we
`push_back` it at the end. `erase()` during delete keeps the order. After loading from the file,
`sortByIdAfterLoading()` runs an insertion sort, in case the file was edited by hand.

**Q: Why `middle = low + (high - low) / 2` instead of `(low + high) / 2`?**
A: `low + high` could overflow `int` for very large values. This form gives the same result without overflow.

**Q: How do you guarantee unique IDs, even after deleting?**
A: IDs only grow, and `nextId` is saved in the file as `NEXT_ID`. After loading we also set
`nextId = max(NEXT_ID, largest ID + 1)`. A deleted ID is never given out again.

**Q: What happens if the user types letters when a number is expected?**
A: `cin >> value` fails and `cin` enters a fail state. Without fixing it, every later read fails
too, and the loop runs forever. In `readInt` we call `cin.clear()` to reset the state and
`cin.ignore(numeric_limits<streamsize>::max(), '\n')` to discard the bad characters, then ask again.

**Q: What about "12abc"?**
A: `cin >> value` reads 12 and stops. We then read the rest of the line with `getline` and reject
it if it isn't empty.

**Q: How do you validate a date like 2026-02-29?**
A: `isValidDate` checks the length is 10, there are dashes at positions 4 and 7, and the other
characters are digits. It checks the year is 2000–2100 and the month is 1–12, then that the day is
between 1 and `daysInMonth(year, month)`. February has 29 days only in a leap year:
`(y % 4 == 0 && y % 100 != 0) || y % 400 == 0`. 2026 is not a leap year, so 2026-02-29 is rejected.

**Q: Complexity of `searchByCategory`? Why not binary search?**
A: O(n), a linear search. The vector is sorted by ID, not by category, so binary search can't be used.

**Q: How does the running balance in `displayHistory` work?**
A: It takes the month's transactions, sorts them by date, and starts with `balance = 0`. For each
transaction it adds income or subtracts an expense, then prints the balance on that row.

---

## Student 2 – Income & Budgets

**Q: Why is the salary stored both as a transaction and as an IncomeRecord? Isn't that duplication?**
A: The amount is counted only once: in the transaction. The `IncomeRecord` only stores which
transaction is the salary of the month (`transactionId`), so we can enforce "one salary per
month" and update it in place. All totals are calculated from transactions, so there is no double counting.

**Q: Walk through `setMonthlyIncome`.**
A: It gets the year and month from the date and calls `findRecord`. If a record exists, it updates
the linked transaction through `TransactionManager::updateTransaction`, then the record. If no
record exists, it creates an Income/Salary transaction with `addTransaction`, gets its new ID, and
stores a new `IncomeRecord` with that ID.

**Q: What does `synchronizeWithTransactions` do and why?**
A: Someone may edit or delete `income.txt` by hand. After loading, this function treats
transactions as the truth. It removes records whose transaction is missing, copies the correct
amount and date into records that differ, removes duplicate months, and creates records for salary
transactions that have none. We tested deleting `income.txt`, and the record was rebuilt.

**Q: How do you prevent division by zero in budget usage?**
A: `calculateBudgetUsage` returns `false` when there is no budget or the budget is ≤ 0, and the
division is never executed. Budgets can't be created with amount ≤ 0 anyway, because `isValidAmount` rejects it.

**Q: Explain the status thresholds.**
A: Spent > budget → Exceeded. Otherwise usage ≥ 80% → Near Limit. Otherwise Within Budget. With no
budget the status is No Budget. "Exceeded" is decided by comparing whole cents, so 3,000.00 spent
against a 3,000.00 budget counts as Near Limit, not Exceeded.

**Q: How are budgets separated by month?**
A: Each `Budget` has `year` and `month`. `findBudget(year, month, category)` matches all three, so
Food for 2026-11 and Food for 2026-12 are separate records. Duplicates of the same three values are rejected.

**Q: Complexity of `calculateCategoryExpenses`?**
A: O(n). One pass over all transactions with three conditions.

---

## Student 3 – Analysis & Sorting

**Q: Explain `calculateCategoryBreakdown`.**
A: We keep an array `double totals[9]`, one slot per expense category. For each transaction that
is an expense in the month, `getExpenseCategoryIndex` gives its slot and we add the amount there.
At the end, each percentage is `total / allExpenses * 100`, or 0 if there are no expenses. It's one pass, O(n).

**Q: How do you find the lowest spending category? Why skip categories with 0?**
A: A minimum search over the 9 totals, comparing only categories with amount > 0. Otherwise the
"lowest" would almost always be a category the user never used, which tells them nothing.

**Q: What if income is zero when calculating the savings rate?**
A: `calculateSavingsRate` returns `false` and the program prints "N/A (no income recorded)".
Without that check we would divide by zero. If expenses are larger than income the rate is
negative, and we show a warning.

**Q: Previous month has 0 expenses. What does compare do?**
A: The difference is still calculated. `calculateExpenseChangePercentage` returns `false` because
the denominator is 0, so we print "N/A (no expenses in previous month)".

**Q: How do you know which month is "previous"?**
A: The months are strings in the form "YYYY-MM". Comparing these strings character by character
gives the same order as time ("2026-10" < "2026-11" < "2027-01"), so the smaller string is the previous month.

**Q: Explain selection sort and its complexity.**
A: For each position i we search the rest of the list for the smallest (or largest, for
descending) element and swap it into position i. The comparisons are (n−1) + (n−2) + … + 1 =
n(n−1)/2, which is O(n²). There are at most n−1 swaps.

**Q: Why insertion sort for dates?**
A: It is stable: transactions on the same date keep their original ID order. It's also very fast
(close to O(n)) on nearly sorted data, which is common because people usually enter transactions
in date order. Dates in "YYYY-MM-DD" format sort correctly as plain strings.

**Q: Does sorting change the stored data?**
A: No. `handleSort` sorts a **copy** of the vector, because `TransactionManager` must stay sorted by ID for binary search.

---

## Student 4 – Files & Reports

**Q: Describe your file format and why you chose `|`.**
A: One record per line, fields separated by `|`, for example
`3|Expense|Food|2500.00|Groceries, Carrefour|2026-11-03`. Descriptions may contain spaces and
commas, which would break space- or comma-separated formats. Input validation doesn't allow `|`
in descriptions, so the delimiter is always safe. Lines starting with `#` are comments.

**Q: What happens if a file is missing?**
A: `ensureDataFiles()` creates the `Data` and `Data/reports` folders and any missing file with a
header line. If a file still can't be opened, the loader returns an empty list instead of failing.

**Q: What happens with a corrupted line, e.g. `9|Expense|Food|abc|x|2026-11-01`?**
A: `splitLine` gives 6 fields. `parseDouble("abc")` fails because `std::stod` throws and we catch
it, so the line is counted as skipped and loading continues. At start-up the user sees "N corrupted
line(s) … ignored", and the files are rewritten without them.

**Q: Why `try/catch` around `stoi`/`stod`? Why check `used != text.size()`?**
A: `stoi` throws `invalid_argument` for non-numbers and `out_of_range` for huge numbers. Without
`catch` the program would crash. The `used` check rejects partial numbers like "12abc", which `stoi` would otherwise accept as 12.

**Q: How do you detect duplicate IDs while loading? Complexity?**
A: With a `std::set<int>` of IDs already seen. `count()` and `insert()` are O(log n), so the whole load is O(n log n).

**Q: How are deletions and updates written to the file?**
A: After every change the whole file is rewritten from the vector, so the file always matches
memory. Deleted records simply aren't written.

**Q: What is the "safe save" and why is it needed?**
A: `writeFileSafely` writes everything to `transactions.txt.tmp`, checks the stream had no error,
then renames the temp file over the real one. If the program crashes or the disk is full
during writing, the original file is untouched. Opening the real file with `ofstream` directly
would empty it immediately, so a crash at that moment would lose everything.

**Q: Difference between `ifstream`, `ofstream`, `fstream`?**
A: `ifstream` reads, `ofstream` writes (by default it truncates the file), and `fstream` can do
both. We use `ifstream` for loading and `ofstream` for saving and exporting.

**Q: How is the report generated, and why use `ostringstream`?**
A: `generateMonthlyReport` writes all sections into an `ostringstream` with `<<`, the same way we
write to `cout`, using results from the Analysis and BudgetManager functions. It returns one
string. `displayReport` prints it, and `exportReportToFile` writes the same string to
`report_YYYY_MM.txt`, so the screen and the file can never differ.
