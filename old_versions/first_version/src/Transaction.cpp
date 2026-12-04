// ============================================================================
// Transaction.cpp
// Category lists and helper functions for the Transaction structure.
// ============================================================================
#include "Transaction.h"

const std::string EXPENSE_CATEGORIES[EXPENSE_CATEGORY_COUNT] = {
    "Food", "Transportation", "Education", "Shopping", "Bills",
    "Entertainment", "Healthcare", "Housing", "Other"
};

const std::string INCOME_CATEGORIES[INCOME_CATEGORY_COUNT] = {
    "Salary", "Freelance", "Business", "Investments", "Other"
};

std::string getYearMonth(const Transaction& t) {
    // Dates are validated as "YYYY-MM-DD", so the first 7 characters are "YYYY-MM".
    if (t.date.size() < 7) {
        return "";
    }
    return t.date.substr(0, 7);
}

bool isInMonth(const Transaction& t, const std::string& yearMonth) {
    return getYearMonth(t) == yearMonth;
}

std::string makeYearMonth(int year, int month) {
    std::string result = std::to_string(year) + "-";
    if (month < 10) {
        result += "0";
    }
    result += std::to_string(month);
    return result;
}

bool isValidExpenseCategory(const std::string& category) {
    return getExpenseCategoryIndex(category) != -1;
}

bool isValidIncomeCategory(const std::string& category) {
    for (int i = 0; i < INCOME_CATEGORY_COUNT; i++) {
        if (INCOME_CATEGORIES[i] == category) {
            return true;
        }
    }
    return false;
}

bool isValidCategoryForType(const std::string& type, const std::string& category) {
    if (type == TYPE_EXPENSE) {
        return isValidExpenseCategory(category);
    }
    if (type == TYPE_INCOME) {
        return isValidIncomeCategory(category);
    }
    return false;  // unknown type
}

int getExpenseCategoryIndex(const std::string& category) {
    for (int i = 0; i < EXPENSE_CATEGORY_COUNT; i++) {
        if (EXPENSE_CATEGORIES[i] == category) {
            return i;
        }
    }
    return -1;
}
