// =====================================================================
// FileManager.h  -  STUDENT 4: Data Files and Reports
//
// Data/transactions.txt   first line: NEXT_ID|8
//                         then:       id|type|category|amount|description|date
// Data/budgets.txt        year|month|category|amount
// Data/reports/           exported monthly reports
// Lines starting with # are comments.
// =====================================================================
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Models.h"
#include "BudgetManager.h"
#include <vector>
#include <string>

class FileManager {
public:
    void createDataFolder() const;

    void saveTransactionsToFile(const std::vector<Transaction>& transactions, int nextId) const;
    int loadTransactionsFromFile(std::vector<Transaction>& transactions, int& nextId) const;  // returns bad lines

    void saveBudgetsToFile(const std::vector<Budget>& budgets) const;
    int loadBudgetsFromFile(std::vector<Budget>& budgets) const;                              // returns bad lines

    std::string generateMonthlyReport(const std::vector<Transaction>& transactions,
                                      const BudgetManager& budgetManager, const std::string& month) const;
    bool exportReportToFile(const std::string& report, const std::string& month, std::string& fileName) const;
};

#endif
