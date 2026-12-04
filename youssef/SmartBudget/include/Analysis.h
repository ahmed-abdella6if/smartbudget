// =====================================================================
// Analysis.h  -  STUDENT 3: Financial Analysis and Sorting
//
//   Remaining Balance   = Total Income - Total Expenses
//   Savings Rate        = (Remaining Balance / Total Income) * 100
//   Category Percentage = (Category Expenses / Total Expenses) * 100
//   Difference          = Current Month - Previous Month
//   Percentage Change   = (Difference / Previous Month) * 100
// =====================================================================
#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "Models.h"
#include <vector>
#include <string>

namespace Analysis {
    double calculateTotalIncome(const std::vector<Transaction>& transactions, const std::string& month);
    double calculateTotalExpenses(const std::vector<Transaction>& transactions, const std::string& month);
    double calculateSavings(double income, double expenses);       // money saved (0 if overspent)
    double calculateSavingsRate(double income, double expenses);   // 0 if income is 0
    double calculateAverageExpense(const std::vector<Transaction>& transactions, const std::string& month);

    // Total spent in each expense category (same order as EXPENSE_CATEGORIES)
    std::vector<double> calculateCategoryTotals(const std::vector<Transaction>& transactions, const std::string& month);
    int findHighestSpendingCategory(const std::vector<double>& totals);  // index or -1
    int findLowestSpendingCategory(const std::vector<double>& totals);   // index or -1

    void analyzeFinances(const std::vector<Transaction>& transactions, const std::string& month);
    void compareMonthlyExpenses(const std::vector<Transaction>& transactions,
                                const std::string& previousMonth, const std::string& currentMonth);

    // Bubble Sort. sortType: 1 = amount ascending, 2 = amount descending, 3 = date, 4 = category
    void sortTransactions(std::vector<Transaction>& list, int sortType);
}

#endif
