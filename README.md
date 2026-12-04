# SmartBudget – Personal Finance & Budget Analyzer (C++17, Windows)

## ▶ How to run (no installation needed)

1. On this GitHub page click the green **Code** button → **Download ZIP**.
2. Right-click the ZIP → **Extract All** (do not run it from inside the ZIP).
3. Open the extracted folder and double-click **`SmartBudget.exe`**.
4. If Windows shows *"Windows protected your PC"*: click **More info** → **Run anyway**
   (this appears for any downloaded program that is not signed).

The program creates its own `Data` folder next to the `.exe` the first time it runs.
Older versions (console, for comparison) are in `old_versions/` – you don't need them.

A Windows desktop app to track income, expenses and monthly budgets, with analysis,
reports, month comparison, search and sort. Currency: EGP.
Written in standard C++17 plus the Windows API (`windows.h`), which comes with every
Windows compiler. No external libraries need to be downloaded.

## The window

```
+------------------+-----------------------------------------------------------+
| SmartBudget      | Dashboard                          Latest month: 2026-11  |
|                  | [Income] [Expenses] [Balance] [Savings rate]   <- cards   |
| INCOME & EXPENSES| Warning: Food budget exceeded                              |
|  Set Monthly ... | Expense of 800.00 EGP added (ID 4).      <- last action   |
|  Add Expense     |                                                            |
|  Add Income      | All Transactions             7 transaction(s) ...          |
| TRANSACTIONS     | +--------------------------------------------------------+ |
|  View All        | | ID | Date | Type | Category | Amount | Description      | |
|  Search / Sort   | |    table of transactions  OR  colored text page        | |
|  Delete/History  | |    (analysis, report, budget status, history, ...)      | |
| BUDGET / REPORTS | +--------------------------------------------------------+ |
|  Exit            |                                                            |
+------------------+-----------------------------------------------------------+
```
Every button opens a small form. Wrong input shows an error message and the form
opens again, with what you typed still in it.

## Files

```
SmartBudget/
├── main.cpp                     starts the program (WinMain)
├── include/  + src/
│   ├── Models.h                 Transaction and Budget structs, category lists
│   ├── TransactionManager.*     Student 1 - add, delete, search, history
│   ├── BudgetManager.*          Student 2 - budgets, usage %, limits
│   ├── Analysis.*               Student 3 - calculations, comparison, bubble sort
│   ├── FileManager.*            Student 4 - save/load files, monthly report
│   ├── FinanceManager.*         the main window: sidebar, dashboard, pages
│   ├── Form.*                   the small input windows (forms, Yes/No, errors)
│   └── UI.*                     money/percent formatting, input checks, colors
├── SmartBudget.rc, app.manifest gives the window the modern Windows 10/11 look
├── build.bat                    builds the program with one double-click
└── Data/                        created automatically
    ├── transactions.txt         NEXT_ID|8   then   id|type|category|amount|description|date
    ├── budgets.txt              year|month|category|amount
    └── reports/                 exported reports
```

## Build and run

**g++ / MinGW:** double-click `build.bat`, or run these two commands inside the `SmartBudget` folder:
```
windres SmartBudget.rc -O coff -o SmartBudget.res
g++ -std=c++17 -O2 -Iinclude main.cpp src/*.cpp SmartBudget.res -o SmartBudget.exe -mwindows -static -lcomctl32
```
The message `.rsrc merge failure: multiple non-default manifests` is only a note and can be ignored.
With GCC 8 (Code::Blocks 20.03), add `-lstdc++fs` at the end.

**Visual Studio:** Empty C++ project → add `main.cpp`, all `src/*.cpp`, `include/*.h` and
`SmartBudget.rc` → Properties:
- C/C++ → General → *Additional Include Directories* = `$(ProjectDir)include`
- C/C++ → Language → *C++17*
- Linker → System → *SubSystem* = **Windows**
- Linker → Input → *Additional Dependencies*: add `comctl32.lib`
- Linker → Manifest File → *Generate Manifest* = **No** (our `app.manifest` is used instead)

**Code::Blocks:** new *GUI* project (or Console project with type set to "GUI application") →
add all files → Build options: tick C++17, Search directories → add `include`,
Linker settings → add `comctl32` → set the execution working dir to the project folder.

Run the program from the `SmartBudget` folder so it finds the `Data` folder.
Needs Windows 7 or newer (designed for Windows 10/11).
