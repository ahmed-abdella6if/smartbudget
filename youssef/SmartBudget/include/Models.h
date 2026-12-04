// =====================================================================
// Models.h  -  the data structures used by the whole program
// =====================================================================
#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>

// One income or expense record
struct Transaction {
    int id;                   // unique number, never reused
    std::string type;         // "Income" or "Expense"
    std::string category;     // e.g. "Food", "Salary"
    double amount;            // always greater than 0
    std::string description;  // short text
    std::string date;         // "YYYY-MM-DD"
};

// Spending limit for one expense category in one month
struct Budget {
    std::string month;        // "YYYY-MM"
    std::string category;     // an expense category
    double amount;            // always greater than 0
};

const std::vector<std::string> EXPENSE_CATEGORIES = {
    "Food", "Transportation", "Education", "Shopping", "Bills",
    "Entertainment", "Healthcare", "Housing", "Other"
};

const std::vector<std::string> INCOME_CATEGORIES = {
    "Salary", "Freelance", "Business", "Investments", "Other"
};

#endif
