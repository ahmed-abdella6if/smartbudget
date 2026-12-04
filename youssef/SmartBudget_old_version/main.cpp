// ============================================================================
// SmartBudget - Personal Finance & Budget Analyzer
// Programming Applications using C++ - University Project (C++17)
//
// main.cpp only starts the application. All logic lives in the modules:
//   Student 1: TransactionManager, InputValidator
//   Student 2: IncomeManager, BudgetManager
//   Student 3: Analysis, Sorting
//   Student 4: FileManager, ReportGenerator
//   Shared   : FinanceManager (coordinator), ConsoleUI
// ============================================================================
#include "FinanceManager.h"

int main() {
    FinanceManager app;
    app.run();
    return 0;
}
