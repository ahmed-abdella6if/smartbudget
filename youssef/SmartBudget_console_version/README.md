# SmartBudget – Personal Finance & Budget Analyzer (C++17)

A colorful console app to track income, expenses and monthly budgets, with analysis,
reports, month comparison, search and sort. Currency: EGP. No external libraries.

## Files

```
SmartBudget/
├── main.cpp                     starts the program
├── include/  + src/
│   ├── Models.h                 Transaction and Budget structs, category lists
│   ├── UI.h / UI.cpp            colors, boxes, safe input (validation)
│   ├── TransactionManager.*     Student 1 - add, delete, search, history
│   ├── BudgetManager.*          Student 2 - budgets, usage %, limits
│   ├── Analysis.*               Student 3 - calculations, comparison, bubble sort
│   ├── FileManager.*            Student 4 - save/load files, monthly report
│   └── FinanceManager.*         menus + dashboard (connects everything)
└── Data/                        created automatically
    ├── transactions.txt         NEXT_ID|8   then   id|type|category|amount|description|date
    ├── budgets.txt              year|month|category|amount
    └── reports/                 exported reports
```

## Build and run

**g++ / MinGW** (inside the `SmartBudget` folder):
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o SmartBudget
SmartBudget
```
With GCC 8 (Code::Blocks 20.03) add `-lstdc++fs` at the end.

**Visual Studio:** Empty C++ project → add `main.cpp`, all `src/*.cpp` and `include/*.h` →
Properties → C/C++ → General → *Additional Include Directories* = `$(ProjectDir)include` →
C/C++ → Language → *C++17* → Ctrl+F5.

**Code::Blocks:** new Console project → add all files → Build options: tick C++17,
Search directories → add `include` → set the execution working dir to the project folder.

Run the program from the `SmartBudget` folder so it finds the `Data` folder.
Colors need Windows 10 or newer (any Linux/macOS terminal works too).
