# SmartBudget – Personal Finance & Budget Analyzer

A C++17 console application for managing monthly income, expenses and budgets, with
analysis, monthly reports, month-to-month comparison, searching, sorting and persistent
text-file storage. Currency: **EGP**.

## Project structure

```
SmartBudget/
├── main.cpp                 starts FinanceManager
├── include/                 headers (.h)
├── src/                     implementations (.cpp)
└── Data/                    created automatically on first run
    ├── transactions.txt
    ├── budgets.txt
    ├── income.txt
    └── reports/             exported monthly reports
```

| Owner     | Files                                                   |
|-----------|---------------------------------------------------------|
| Student 1 | `TransactionManager.*`, `InputValidator.*`              |
| Student 2 | `IncomeManager.*`, `BudgetManager.*`                    |
| Student 3 | `Analysis.*`, `Sorting.*`                               |
| Student 4 | `FileManager.*`, `Reports.*`                            |
| Shared    | `FinanceManager.*`, `ConsoleUI.*`, `Transaction.*`, `Budget.h`, `IncomeRecord.h`, `main.cpp` |

## Building

No external libraries are needed. The only requirement is a **C++17** compiler.

### g++ / MinGW (command line, run inside the `SmartBudget` folder)

```
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/*.cpp -o SmartBudget
SmartBudget
```

> **GCC 8 (e.g. Code::Blocks 20.03 bundled MinGW 8.1):** `std::filesystem` needs an extra
> library. Add `-lstdc++fs` at the **end** of the command. GCC 9 and newer do not need it.

### Visual Studio 2019 / 2022

1. Create an **Empty Project** (C++ Console).
2. Add `main.cpp` and every file in `src/` as source files, and every file in `include/` as header files.
3. Project → Properties → **C/C++ → General → Additional Include Directories**: add `$(ProjectDir)include`
   (adjust if your files are in a sub-folder).
4. Project → Properties → **C/C++ → Language → C++ Language Standard**: *ISO C++17*.
5. Build and run (Ctrl+F5). The `Data` folder is created in the project folder (the working directory).

### Code::Blocks

1. File → New → Project → *Console application* (C++), then remove the generated `main.cpp`.
2. Project → *Add files recursively…* → select the `SmartBudget` folder.
3. Project → Build options → *Compiler settings → Compiler Flags*: tick **C++17** (`-std=c++17`).
4. *Search directories → Compiler*: add `include`.
5. If your MinGW is GCC 8: *Linker settings → Other linker options*: `-lstdc++fs`.
6. Project → Properties → Build targets → set **Execution working dir** to the project folder.

### VS Code

Install the C/C++ extension and a compiler (MinGW-w64 or MSVC), open the `SmartBudget`
folder in a terminal and use the g++ command above.

## Data files

The program reads the `Data` folder **relative to the working directory**. Always run it
from the `SmartBudget` folder (or set the IDE working directory to it), otherwise a new,
empty `Data` folder is created somewhere else.

Formats (pipe `|` separated, `#` lines are comments):

```
transactions.txt   NEXT_ID|8
                   1|Income|Salary|15000.00|November salary|2026-11-01
budgets.txt        2026|11|Food|3000.00
income.txt         2026|11|15000.00|1|2026-11-01|November salary
```

Corrupted lines are skipped (and reported) at start-up; the rest of the data still loads.
