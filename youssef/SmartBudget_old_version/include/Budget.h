// ============================================================================
// Budget.h
// Monthly spending limit for one expense category.
// A budget always belongs to a specific month and year.
// ============================================================================
#ifndef BUDGET_H
#define BUDGET_H

#include <string>

struct Budget {
    int year;              // 2000..2100
    int month;             // 1..12
    std::string category;  // one of EXPENSE_CATEGORIES
    double amount;         // always > 0
};

// Result of comparing actual spending with a budget.
enum class BudgetStatus {
    NoBudget,      // no budget set for this category/month
    WithinBudget,  // usage below 80%
    NearLimit,     // usage between 80% and 100% (inclusive)
    Exceeded       // spending is above the budget
};

#endif
