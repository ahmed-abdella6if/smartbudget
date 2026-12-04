// ============================================================================
// Analysis.h                  (Student 3 - Financial Analysis)
// Stateless calculation functions. They receive the transaction list as a
// read-only reference and a month key "YYYY-MM", and return results.
//
// Formulas:
//   Total Income        = sum of income transactions of the month
//   Total Expenses      = sum of expense transactions of the month
//   Remaining Balance   = Total Income - Total Expenses
//   Savings Rate        = (Remaining Balance / Total Income) * 100
//   Category Percentage = (Category Expenses / Total Expenses) * 100
//   Difference          = Current Month Expenses - Previous Month Expenses
//   Percentage Change   = (Difference / Previous Month Expenses) * 100
// ============================================================================
#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "Transaction.h"
#include <vector>
#include <string>

// Spending of one expense category in a month.
struct CategoryAmount {
    std::string category;
    double amount;      // total spent
    double percentage;  // share of total expenses (0 when there are no expenses)
};

namespace Analysis {

    double calculateTotalIncome(const std::vector<Transaction>& transactions, const std::string& yearMonth);
    double calculateTotalExpenses(const std::vector<Transaction>& transactions, const std::string& yearMonth);

    // Income - Expenses (can be negative).
    double calculateBalance(const std::vector<Transaction>& transactions, const std::string& yearMonth);

    // Money actually saved: the balance if positive, otherwise 0.
    double calculateSavings(const std::vector<Transaction>& transactions, const std::string& yearMonth);

    // Returns false when income is 0 (rate undefined). Rate may be negative.
    bool calculateSavingsRate(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                              double& rate);

    // Number of transactions in the month (type "" means both types).
    int countTransactions(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                          const std::string& type = "");

    // Spending for all 9 expense categories in ONE pass over the data.
    std::vector<CategoryAmount> calculateCategoryBreakdown(const std::vector<Transaction>& transactions,
                                                           const std::string& yearMonth);

    // Return false when the month has no expenses.
    bool findHighestSpendingCategory(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                     std::string& category, double& amount);
    bool findLowestSpendingCategory(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                    std::string& category, double& amount);

    // Average amount of the month's expense / income transactions. False if none.
    bool calculateAverageExpense(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                 double& average);
    bool calculateAverageIncome(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                double& average);

    double calculateExpenseDifference(double previousExpenses, double currentExpenses);
    // Returns false when previous expenses are 0 (percentage undefined).
    bool calculateExpenseChangePercentage(double previousExpenses, double currentExpenses, double& percent);

    // Prints the complete analysis of one month.
    void analyzeFinances(const std::vector<Transaction>& transactions, const std::string& yearMonth);

    // Prints a comparison between two months (the earlier one is "previous").
    void compareMonthlyExpenses(const std::vector<Transaction>& transactions,
                                const std::string& firstMonth, const std::string& secondMonth);
}

#endif
