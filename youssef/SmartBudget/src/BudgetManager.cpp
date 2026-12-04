// =====================================================================
// BudgetManager.cpp  -  STUDENT 2: Budget Management
// =====================================================================
#include "BudgetManager.h"
#include "UI.h"

#include <iostream>
#include <iomanip>

// Linear search for the budget of a category in a month
int BudgetManager::findBudget(const std::string& month, const std::string& category) const {
    for (int i = 0; i < (int)budgets.size(); i++) {
        if (budgets[i].month == month && budgets[i].category == category) {
            return i;
        }
    }
    return -1;
}

// Creates a new budget. Returns false if one already exists (no duplicates).
bool BudgetManager::setCategoryBudget(const std::string& month, const std::string& category, double amount) {
    if (findBudget(month, category) != -1) {
        return false;
    }
    Budget b;
    b.month = month;
    b.category = category;
    b.amount = amount;
    budgets.push_back(b);
    return true;
}

// Changes an existing budget. Returns false if it does not exist.
bool BudgetManager::updateCategoryBudget(const std::string& month, const std::string& category, double amount) {
    int index = findBudget(month, category);
    if (index == -1) {
        return false;
    }
    budgets[index].amount = amount;
    return true;
}

double BudgetManager::getBudget(const std::string& month, const std::string& category) const {
    int index = findBudget(month, category);
    if (index == -1) return 0;
    return budgets[index].amount;
}

// Adds up the EXPENSES of one category in one month.
// We check the type too, because "Other" is both an income and an expense category.
double BudgetManager::calculateCategoryExpenses(const std::vector<Transaction>& transactions,
                                                const std::string& month, const std::string& category) const {
    double total = 0;
    for (const Transaction& t : transactions) {
        if (t.type == "Expense" && t.category == category && t.date.substr(0, 7) == month) {
            total += t.amount;
        }
    }
    return total;
}

double BudgetManager::calculateRemainingBudget(const std::vector<Transaction>& transactions,
                                               const std::string& month, const std::string& category) const {
    return getBudget(month, category) - calculateCategoryExpenses(transactions, month, category);
}

// Usage % = spent / budget * 100.  If there is no budget we return 0
// instead of dividing by zero.
double BudgetManager::calculateBudgetUsage(const std::vector<Transaction>& transactions,
                                           const std::string& month, const std::string& category) const {
    double budget = getBudget(month, category);
    if (budget <= 0) {
        return 0;
    }
    return calculateCategoryExpenses(transactions, month, category) / budget * 100;
}

// Decides the budget status:
//   no budget     -> "No Budget"
//   usage > 100%  -> "Exceeded"
//   usage >= 80%  -> "Near Limit"
//   otherwise     -> "Within Budget"
std::string BudgetManager::checkBudgetLimit(const std::vector<Transaction>& transactions,
                                            const std::string& month, const std::string& category) const {
    if (findBudget(month, category) == -1) {
        return "No Budget";
    }
    double usage = calculateBudgetUsage(transactions, month, category);
    if (usage > 100.001) return "Exceeded";      // .001 ignores tiny rounding errors
    if (usage >= 80) return "Near Limit";
    return "Within Budget";
}

void BudgetManager::displayBudgets(const std::vector<Transaction>& transactions, const std::string& month) const {
    bool found = false;

    std::cout << UI::BOLD << std::left << std::setw(16) << "Category" << std::right
              << std::setw(11) << "Budget" << std::setw(11) << "Spent" << std::setw(12) << "Remaining"
              << "  " << std::left << std::setw(23) << "Usage" << "Status" << UI::RESET << "\n";
    UI::line();

    for (const Budget& b : budgets) {
        if (b.month != month) continue;
        found = true;

        double spent = calculateCategoryExpenses(transactions, month, b.category);
        double usage = calculateBudgetUsage(transactions, month, b.category);
        std::string status = checkBudgetLimit(transactions, month, b.category);

        std::string color = UI::GREEN;
        if (status == "Exceeded") color = UI::RED;
        else if (status == "Near Limit") color = UI::YELLOW;

        std::cout << std::left << std::setw(16) << b.category << std::right << std::fixed << std::setprecision(2)
                  << std::setw(11) << b.amount << std::setw(11) << spent
                  << std::setw(12) << calculateRemainingBudget(transactions, month, b.category)
                  << "  " << UI::usageBar(usage) << " " << color << status << UI::RESET << "\n";
    }

    if (!found) {
        UI::info("No budgets set for " + month + ".");
    }
}
