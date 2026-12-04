// ============================================================================
// BudgetManager.cpp           (Student 2 - Budget Management)
// ============================================================================
#include "BudgetManager.h"
#include "InputValidator.h"
#include "ConsoleUI.h"

#include <iostream>
#include <iomanip>
#include <cmath>

std::string budgetStatusToString(BudgetStatus status) {
    switch (status) {
        case BudgetStatus::WithinBudget: return "Within Budget";
        case BudgetStatus::NearLimit:    return "Near Limit";
        case BudgetStatus::Exceeded:     return "Exceeded Budget";
        default:                         return "No Budget Set";
    }
}

int BudgetManager::findBudget(int year, int month, const std::string& category) const {
    for (size_t i = 0; i < budgets.size(); i++) {
        if (budgets[i].year == year && budgets[i].month == month
            && budgets[i].category == category) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool BudgetManager::setCategoryBudget(int year, int month, const std::string& category,
                                      double amount, std::string& message) {
    if (year < InputValidator::MIN_YEAR || year > InputValidator::MAX_YEAR || month < 1 || month > 12) {
        message = "Invalid month or year.";
        return false;
    }
    if (!isValidExpenseCategory(category)) {
        message = "Budgets can only be set for expense categories.";
        return false;
    }
    double rounded = InputValidator::roundToCents(amount);
    if (!InputValidator::isValidAmount(rounded)) {
        message = "Budget amount must be greater than zero.";
        return false;
    }
    // Prevent duplicates: only one budget per category per month.
    if (findBudget(year, month, category) != -1) {
        message = "A budget for " + category + " in " + makeYearMonth(year, month) + " already exists.";
        return false;
    }

    Budget b;
    b.year = year;
    b.month = month;
    b.category = category;
    b.amount = rounded;
    budgets.push_back(b);
    message = category + " budget for " + makeYearMonth(year, month) + " set to "
              + ConsoleUI::formatMoney(rounded) + ".";
    return true;
}

bool BudgetManager::updateCategoryBudget(int year, int month, const std::string& category,
                                         double newAmount, std::string& message) {
    int index = findBudget(year, month, category);
    if (index == -1) {
        message = "No " + category + " budget exists for " + makeYearMonth(year, month) + ".";
        return false;
    }
    double rounded = InputValidator::roundToCents(newAmount);
    if (!InputValidator::isValidAmount(rounded)) {
        message = "Budget amount must be greater than zero.";
        return false;
    }
    double oldAmount = budgets[index].amount;
    budgets[index].amount = rounded;
    message = category + " budget for " + makeYearMonth(year, month) + " changed from "
              + ConsoleUI::formatMoney(oldAmount) + " to " + ConsoleUI::formatMoney(rounded) + ".";
    return true;
}

double BudgetManager::calculateCategoryExpenses(const std::vector<Transaction>& transactions,
                                                const std::string& category, int year, int month) const {
    std::string yearMonth = makeYearMonth(year, month);
    double total = 0.0;
    for (const Transaction& t : transactions) {
        // All three conditions must hold: it is an EXPENSE, of this category, in this month.
        // ("Other" exists in both lists, so checking the type is essential.)
        if (t.type == TYPE_EXPENSE && t.category == category && isInMonth(t, yearMonth)) {
            total += t.amount;
        }
    }
    return InputValidator::roundToCents(total);
}

double BudgetManager::calculateRemainingBudget(const std::vector<Transaction>& transactions,
                                               int year, int month, const std::string& category) const {
    int index = findBudget(year, month, category);
    if (index == -1) {
        return 0.0;
    }
    double spent = calculateCategoryExpenses(transactions, category, year, month);
    return InputValidator::roundToCents(budgets[index].amount - spent);
}

bool BudgetManager::calculateBudgetUsage(const std::vector<Transaction>& transactions,
                                         int year, int month, const std::string& category,
                                         double& usagePercent) const {
    usagePercent = 0.0;
    int index = findBudget(year, month, category);
    // Division-by-zero guard: no budget, or a zero/negative budget, means no percentage.
    if (index == -1 || budgets[index].amount <= 0.0) {
        return false;
    }
    double spent = calculateCategoryExpenses(transactions, category, year, month);
    usagePercent = (spent / budgets[index].amount) * 100.0;
    return true;
}
    
// ---------------------------------------------------------------------------
// checkBudgetLimit - decision logic
//   no budget            -> NoBudget
//   spent > budget       -> Exceeded      (compared in cents to avoid rounding errors)
//   usage >= 80%         -> NearLimit
//   otherwise            -> WithinBudget
// ---------------------------------------------------------------------------
BudgetStatus BudgetManager::checkBudgetLimit(const std::vector<Transaction>& transactions,
                                             int year, int month, const std::string& category) const {
    double usage = 0.0;
    if (!calculateBudgetUsage(transactions, year, month, category, usage)) {
        return BudgetStatus::NoBudget;
    }
    double budgetAmount = budgets[findBudget(year, month, category)].amount;
    double spent = calculateCategoryExpenses(transactions, category, year, month);

    if (std::llround(spent * 100.0) > std::llround(budgetAmount * 100.0)) {
        return BudgetStatus::Exceeded;
    }
    if (usage >= NEAR_LIMIT_PERCENT) {
        return BudgetStatus::NearLimit;
    }
    return BudgetStatus::WithinBudget;
}

void BudgetManager::displayBudgets(const std::vector<Transaction>& transactions, int year, int month) const {
    std::string yearMonth = makeYearMonth(year, month);
    std::cout << "Budget status for " << ConsoleUI::monthName(month) << " " << year << "\n\n";
    std::cout << std::left << std::setw(16) << "Category"
              << std::right << std::setw(15) << "Budget"
              << std::setw(15) << "Spent"
              << std::setw(16) << "Remaining"
              << std::setw(10) << "Usage"
              << "   " << std::left << "Status" << "\n";
    ConsoleUI::printLine('-');

    int rowsShown = 0;
    double totalBudget = 0.0;
    double totalSpent = 0.0;
    std::vector<std::string> warnings;

    for (int i = 0; i < EXPENSE_CATEGORY_COUNT; i++) {
        const std::string& category = EXPENSE_CATEGORIES[i];
        double spent = calculateCategoryExpenses(transactions, category, year, month);
        bool hasBudget = findBudget(year, month, category) != -1;
        if (!hasBudget && spent == 0.0) {
            continue;  // nothing to show for this category
        }
        rowsShown++;
        totalSpent += spent;

        BudgetStatus status = checkBudgetLimit(transactions, year, month, category);
        std::cout << std::left << std::setw(16) << category;
        if (hasBudget) {
            double budgetAmount = getBudgetAmount(year, month, category);
            double usage = 0.0;
            calculateBudgetUsage(transactions, year, month, category, usage);
            totalBudget += budgetAmount;
            std::cout << std::right << std::setw(15) << ConsoleUI::formatAmount(budgetAmount)
                      << std::setw(15) << ConsoleUI::formatAmount(spent)
                      << std::setw(16) << ConsoleUI::formatAmount(calculateRemainingBudget(transactions, year, month, category))
                      << std::setw(10) << ConsoleUI::formatPercent(usage);
        } else {
            std::cout << std::right << std::setw(15) << "-"
                      << std::setw(15) << ConsoleUI::formatAmount(spent)
                      << std::setw(16) << "-"
                      << std::setw(10) << "-";
        }
        std::cout << "   " << std::left << budgetStatusToString(status) << "\n";

        if (status == BudgetStatus::Exceeded) {
            warnings.push_back(category + " budget EXCEEDED by "
                               + ConsoleUI::formatMoney(-calculateRemainingBudget(transactions, year, month, category)) + ".");
        } else if (status == BudgetStatus::NearLimit) {
            warnings.push_back(category + " budget is almost used up (only "
                               + ConsoleUI::formatMoney(calculateRemainingBudget(transactions, year, month, category)) + " left).");
        }
    }

    if (rowsShown == 0) {
        ConsoleUI::printInfo("No budgets and no expenses recorded for " + yearMonth + ".");
        return;
    }
    ConsoleUI::printLine('-');
    std::cout << std::left << std::setw(16) << "TOTAL"
              << std::right << std::setw(15) << ConsoleUI::formatAmount(totalBudget)
              << std::setw(15) << ConsoleUI::formatAmount(totalSpent) << "\n\n";

    if (warnings.empty()) {
        ConsoleUI::printSuccess("No budget warnings for this month.");
    }
    for (const std::string& w : warnings) {
        ConsoleUI::printWarning(w);
    }
}

bool BudgetManager::hasBudgetsForMonth(int year, int month) const {
    for (const Budget& b : budgets) {
        if (b.year == year && b.month == month) {
            return true;
        }
    }
    return false;
}

double BudgetManager::getBudgetAmount(int year, int month, const std::string& category) const {
    int index = findBudget(year, month, category);
    return index == -1 ? 0.0 : budgets[index].amount;
}

const std::vector<Budget>& BudgetManager::getAll() const {
    return budgets;
}

void BudgetManager::setData(const std::vector<Budget>& loaded) {
    budgets = loaded;
}
