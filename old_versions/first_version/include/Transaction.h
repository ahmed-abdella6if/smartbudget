// ============================================================================
// Transaction.h
// Core data structure for a single financial transaction (income or expense),
// plus the official category lists and small helper functions.
// Shared by all modules.
// ============================================================================
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

// One income or expense record.
struct Transaction {
    int id;                    // unique, never reused (see TransactionManager)
    std::string type;          // "Income" or "Expense"
    std::string category;      // must belong to the list of its type
    double amount;             // always > 0, rounded to 2 decimals
    std::string description;   // 1..40 characters, no '|' character
    std::string date;          // "YYYY-MM-DD"
};

// ---- Transaction types ----
const std::string TYPE_INCOME = "Income";
const std::string TYPE_EXPENSE = "Expense";

// ---- Category lists (defined in Transaction.cpp) ----
const int EXPENSE_CATEGORY_COUNT = 9;
const int INCOME_CATEGORY_COUNT = 5;
extern const std::string EXPENSE_CATEGORIES[EXPENSE_CATEGORY_COUNT];
extern const std::string INCOME_CATEGORIES[INCOME_CATEGORY_COUNT];

// Category used for the monthly salary (managed by IncomeManager).
const std::string SALARY_CATEGORY = "Salary";

// ---- Helper functions ----

// Returns the "YYYY-MM" part of the transaction date.
std::string getYearMonth(const Transaction& t);

// True if the transaction belongs to the given "YYYY-MM" month.
bool isInMonth(const Transaction& t, const std::string& yearMonth);

// Builds a "YYYY-MM" key from numbers, e.g. (2026, 3) -> "2026-03".
std::string makeYearMonth(int year, int month);

// Category validation (exact, case-sensitive match against the lists).
bool isValidExpenseCategory(const std::string& category);
bool isValidIncomeCategory(const std::string& category);
bool isValidCategoryForType(const std::string& type, const std::string& category);

// Returns the position of an expense category in EXPENSE_CATEGORIES, or -1.
int getExpenseCategoryIndex(const std::string& category);

#endif
