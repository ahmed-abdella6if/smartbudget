// =====================================================================
// SmartBudget - Personal Finance & Budget Analyzer   (C++17, Windows)
//
//   Student 1: TransactionManager   (add, delete, search, history)
//   Student 2: BudgetManager        (budgets, usage, limits)
//   Student 3: Analysis             (calculations, comparison, sorting)
//   Student 4: FileManager          (save, load, reports)
//   Shared:    FinanceManager (main window), Form (input windows),
//              UI (formatting + input checks), Models
// =====================================================================
#include "FinanceManager.h"

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int) {
    FinanceManager app;
    return app.run(instance);
}
