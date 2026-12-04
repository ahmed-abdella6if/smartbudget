// =====================================================================
// BudgetManager.h  -  STUDENT 2: Budget Management
// A budget = spending limit for one expense category in one month.
//
//   Remaining Budget = Budget - Actual Expenses
//   Budget Usage %   = (Actual Expenses / Budget) * 100
// =====================================================================
#ifndef BUDGETMANAGER_H
#define BUDGETMANAGER_H

#include "Models.h"
#include <vector>
#include <string>

class BudgetManager {
private:
    std::vector<Budget> budgets;

public:
    int findBudget(const std::string& month, const std::string& category) const;   // index or -1
    bool setCategoryBudget(const std::string& month, const std::string& category, double amount);
    bool updateCategoryBudget(const std::string& month, const std::string& category, double amount);
    double getBudget(const std::string& month, const std::string& category) const; // 0 if none

    double calculateCategoryExpenses(const std::vector<Transaction>& transactions,
                                     const std::string& month, const std::string& category) const;
    double calculateRemainingBudget(const std::vector<Transaction>& transactions,
                                    const std::string& month, const std::string& category) const;
    double calculateBudgetUsage(const std::vector<Transaction>& transactions,
                                const std::string& month, const std::string& category) const;

    // "No Budget", "Within Budget", "Near Limit" or "Exceeded"
    std::string checkBudgetLimit(const std::vector<Transaction>& transactions,
                                 const std::string& month, const std::string& category) const;

    void displayBudgets(const std::vector<Transaction>& transactions, const std::string& month) const;

    const std::vector<Budget>& getAll() const { return budgets; }
    void setData(const std::vector<Budget>& list) { budgets = list; }
};

#endif
