// ============================================================================
// BudgetManager.h             (Student 2 - Budget Management)
// Stores monthly category budgets and compares them with actual spending.
//
// Formulas:
//   Remaining Budget        = Budget Amount - Actual Expenses
//   Budget Usage Percentage = (Actual Expenses / Budget Amount) * 100
// ============================================================================
#ifndef BUDGETMANAGER_H
#define BUDGETMANAGER_H

#include "Budget.h"
#include "Transaction.h"
#include <vector>
#include <string>

class BudgetManager {
private:
    std::vector<Budget> budgets;

public:
    // Usage percentage at which a "near limit" warning is shown.
    static constexpr double NEAR_LIMIT_PERCENT = 80.0;

    // Linear search for a budget. Returns index or -1.
    int findBudget(int year, int month, const std::string& category) const;

    // Creates a new budget. Fails if one already exists (use update) or input is invalid.
    bool setCategoryBudget(int year, int month, const std::string& category,
                           double amount, std::string& message);

    // Changes an existing budget. Fails if it does not exist.
    bool updateCategoryBudget(int year, int month, const std::string& category,
                              double newAmount, std::string& message);

    // Sum of EXPENSE transactions of one category in one month (income is ignored).
    double calculateCategoryExpenses(const std::vector<Transaction>& transactions,
                                     const std::string& category, int year, int month) const;

    // Budget - actual spending. Negative means overspent. Returns 0 if no budget.
    double calculateRemainingBudget(const std::vector<Transaction>& transactions,
                                    int year, int month, const std::string& category) const;

    // (actual / budget) * 100. Returns false (and usage = 0) when there is no
    // valid budget, so we never divide by zero.
    bool calculateBudgetUsage(const std::vector<Transaction>& transactions,
                              int year, int month, const std::string& category,
                              double& usagePercent) const;

    // Decides the status of one category for one month.
    BudgetStatus checkBudgetLimit(const std::vector<Transaction>& transactions,
                                  int year, int month, const std::string& category) const;

    // Table of all categories that have a budget or spending in the month.
    void displayBudgets(const std::vector<Transaction>& transactions, int year, int month) const;

    // True if at least one budget exists for that month.
    bool hasBudgetsForMonth(int year, int month) const;

    // Budget amount for a category/month (0 if none).
    double getBudgetAmount(int year, int month, const std::string& category) const;

    const std::vector<Budget>& getAll() const;
    void setData(const std::vector<Budget>& loaded);
};

// Converts a status into readable text, e.g. Exceeded -> "Exceeded Budget".
std::string budgetStatusToString(BudgetStatus status);

#endif
