// =====================================================================
// FinanceManager.h  -  connects all modules and shows the menus
// =====================================================================
#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include "TransactionManager.h"
#include "BudgetManager.h"
#include "FileManager.h"

class FinanceManager {
private:
    TransactionManager transactions;   // Student 1
    BudgetManager budgets;             // Student 2
    FileManager files;                 // Student 4  (Analysis = Student 3)

    void save();
    void showDashboard() const;
    std::string chooseCategory(const std::vector<std::string>& list) const;

    // one function per menu option
    void incomeMenu();             // 1
    void addTransaction();         // 2
    void viewAllTransactions();    // 3
    void budgetMenu();             // 4
    void financialAnalysis();      // 5
    void monthlyReport();          // 6
    void compareMonths();          // 7
    void searchTransactions();     // 8
    void sortTransactions();       // 9
    void deleteTransaction();      // 10
    void transactionHistory();     // 11

public:
    void run();
};

#endif
