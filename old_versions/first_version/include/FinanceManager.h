// ============================================================================
// FinanceManager.h            (Shared - Coordinator)
// The central class. It owns every module, shows the menus, reads validated
// input, calls the right module and saves the affected file after each change.
// It is the ONLY place where modules are combined, which keeps them independent.
// ============================================================================
#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include "TransactionManager.h"
#include "IncomeManager.h"
#include "BudgetManager.h"
#include "FileManager.h"
#include "Reports.h"
#include <string>

class FinanceManager {
private:
    TransactionManager transactionManager;  // Student 1
    IncomeManager incomeManager;            // Student 2
    BudgetManager budgetManager;            // Student 2
    FileManager fileManager;                // Student 4
    ReportGenerator reportGenerator;        // Student 4

    // ---- Persistence ----
    void loadAllData();
    void saveTransactions();
    void saveIncome();
    void saveBudgets();

    // ---- Menus ----
    void showMainMenu() const;
    std::string chooseCategory(const std::string& type) const;
    std::string chooseAnyCategory() const;

    // ---- Menu handlers (one per main menu option) ----
    void handleIncomeMenu();            // 1
    void handleSetSalary();
    void handleAddExtraIncome();
    void handleViewIncome();
    void handleAddTransaction();        // 2
    void handleViewAllTransactions();   // 3
    void handleBudgetMenu();            // 4
    void handleSetBudget();
    void handleUpdateBudget();
    void handleViewBudgets();
    void handleFinancialAnalysis();     // 5
    void handleMonthlyReport();         // 6
    void handleCompareMonths();         // 7
    void handleSearch();                // 8
    void handleSort();                  // 9
    void handleDeleteTransaction();     // 10
    void handleTransactionHistory();    // 11

public:
    FinanceManager();
    void run();  // main program loop
};

#endif
