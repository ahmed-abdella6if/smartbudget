// =====================================================================
// FileManager.cpp  -  STUDENT 4: Data Files and Reports
// =====================================================================
#include "FileManager.h"
#include "Analysis.h"
#include "UI.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>

const std::string TRANSACTIONS_FILE = "Data/transactions.txt";
const std::string BUDGETS_FILE = "Data/budgets.txt";
const std::string REPORTS_FOLDER = "Data/reports";

// Splits "a|b|c" into {"a", "b", "c"}
static std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|')) {
        fields.push_back(field);
    }
    return fields;
}

static bool isInList(const std::string& value, const std::vector<std::string>& list) {
    for (const std::string& item : list) {
        if (item == value) return true;
    }
    return false;
}

void FileManager::createDataFolder() const {
    std::error_code error;   // with an error_code it reports problems instead of crashing
    std::filesystem::create_directories(REPORTS_FOLDER, error);   // also creates Data/
}

// The whole file is rewritten after every change, so deleted or
// updated records are always written correctly.
void FileManager::saveTransactionsToFile(const std::vector<Transaction>& transactions, int nextId) const {
    std::ofstream file(TRANSACTIONS_FILE);
    file << "NEXT_ID|" << nextId << "\n";
    for (const Transaction& t : transactions) {
        file << t.id << "|" << t.type << "|" << t.category << "|" << std::fixed << std::setprecision(2)
             << t.amount << "|" << t.description << "|" << t.date << "\n";
    }
}

// Reads the file line by line. A wrong line is skipped (and counted)
// instead of crashing the program. Returns the number of skipped lines.
int FileManager::loadTransactionsFromFile(std::vector<Transaction>& transactions, int& nextId) const {
    transactions.clear();
    nextId = 1;
    int badLines = 0;

    std::ifstream file(TRANSACTIONS_FILE);
    if (!file) {
        return 0;          // file missing: start with no data
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;

        std::vector<std::string> f = splitLine(line);

        if (f.size() == 2 && f[0] == "NEXT_ID") {
            try { nextId = std::stoi(f[1]); } catch (...) { badLines++; }
            continue;
        }
        if (f.size() != 6) {
            badLines++;
            continue;
        }

        Transaction t;
        try {
            t.id = std::stoi(f[0]);
            t.amount = std::stod(f[3]);    // throws an exception if it is not a number
        } catch (...) {
            badLines++;
            continue;
        }
        t.type = f[1];
        t.category = f[2];
        t.description = f[4];
        t.date = f[5];

        bool validCategory = (t.type == "Income" && isInList(t.category, INCOME_CATEGORIES))
                          || (t.type == "Expense" && isInList(t.category, EXPENSE_CATEGORIES));
        // IDs must keep increasing: this rejects duplicates and keeps the list sorted for Binary Search
        bool idIncreasing = transactions.empty() || t.id > transactions.back().id;

        if (validCategory && t.amount > 0 && UI::isValidDate(t.date) && t.id > 0 && idIncreasing) {
            transactions.push_back(t);
        } else {
            badLines++;
        }
    }
    return badLines;
}

void FileManager::saveBudgetsToFile(const std::vector<Budget>& budgets) const {
    std::ofstream file(BUDGETS_FILE);
    for (const Budget& b : budgets) {
        // month "2026-11" is written as "2026|11"
        file << b.month.substr(0, 4) << "|" << std::stoi(b.month.substr(5, 2)) << "|"
             << b.category << "|" << std::fixed << std::setprecision(2) << b.amount << "\n";
    }
}

int FileManager::loadBudgetsFromFile(std::vector<Budget>& budgets) const {
    budgets.clear();
    int badLines = 0;

    std::ifstream file(BUDGETS_FILE);
    if (!file) {
        return 0;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;

        std::vector<std::string> f = splitLine(line);
        if (f.size() != 4) {
            badLines++;
            continue;
        }

        Budget b;
        int month = 0;
        try {
            month = std::stoi(f[1]);
            b.amount = std::stod(f[3]);
        } catch (...) {
            badLines++;
            continue;
        }
        b.month = f[0] + "-" + (month < 10 ? "0" : "") + std::to_string(month);
        b.category = f[2];

        bool duplicate = false;
        for (const Budget& other : budgets) {
            if (other.month == b.month && other.category == b.category) duplicate = true;
        }

        if (UI::isValidMonth(b.month) && isInList(b.category, EXPENSE_CATEGORIES) && b.amount > 0 && !duplicate) {
            budgets.push_back(b);
        } else {
            badLines++;
        }
    }
    return badLines;
}

// ---------------------------------------------------------------------
// The report is written into a string (ostringstream works like cout).
// The same text is shown on screen and saved to the file.
// ---------------------------------------------------------------------
std::string FileManager::generateMonthlyReport(const std::vector<Transaction>& transactions,
                                               const BudgetManager& budgetManager,
                                               const std::string& month) const {
    double income = Analysis::calculateTotalIncome(transactions, month);
    double expenses = Analysis::calculateTotalExpenses(transactions, month);

    int count = 0;
    for (const Transaction& t : transactions) {
        if (t.date.substr(0, 7) == month) count++;
    }

    std::ostringstream r;
    r << std::fixed << std::setprecision(2);
    r << "==================================================\n";
    r << "            SMARTBUDGET MONTHLY REPORT\n";
    r << "==================================================\n";
    r << "Month:               " << month << "\n";
    r << "Total Income:        " << UI::money(income) << "\n";
    r << "Total Expenses:      " << UI::money(expenses) << "\n";
    r << "Remaining Balance:   " << UI::money(income - expenses) << "\n";
    if (income > 0) r << "Savings Rate:        " << UI::percent(Analysis::calculateSavingsRate(income, expenses)) << "\n";
    else            r << "Savings Rate:        N/A (no income)\n";
    r << "Transactions:        " << count << "\n";

    std::vector<double> totals = Analysis::calculateCategoryTotals(transactions, month);
    int high = Analysis::findHighestSpendingCategory(totals);
    if (high != -1) {
        r << "Highest Spending:    " << EXPENSE_CATEGORIES[high] << " - " << UI::money(totals[high]) << "\n";
    }

    r << "\nSPENDING BY CATEGORY\n";
    r << "--------------------------------------------------\n";
    for (int i = 0; i < (int)totals.size(); i++) {
        if (totals[i] > 0) {
            r << "  " << std::left << std::setw(16) << EXPENSE_CATEGORIES[i] << std::right
              << std::setw(16) << UI::money(totals[i])
              << std::setw(10) << UI::percent(totals[i] / expenses * 100) << "\n";
        }
    }

    r << "\nBUDGET STATUS\n";
    r << "--------------------------------------------------\n";
    std::vector<std::string> warnings;
    bool anyBudget = false;
    for (const Budget& b : budgetManager.getAll()) {
        if (b.month != month) continue;
        anyBudget = true;
        std::string status = budgetManager.checkBudgetLimit(transactions, month, b.category);
        r << "  " << std::left << std::setw(16) << b.category << status << "\n";
        if (status == "Exceeded") warnings.push_back(b.category + " budget exceeded.");
        if (status == "Near Limit") warnings.push_back(b.category + " budget is almost used up.");
    }
    if (!anyBudget) r << "  No budgets set for this month.\n";

    if (expenses > income) warnings.push_back("Expenses are higher than income.");

    r << "\nWARNINGS\n";
    r << "--------------------------------------------------\n";
    if (warnings.empty()) r << "  None.\n";
    for (const std::string& w : warnings) r << "  ! " << w << "\n";
    r << "==================================================\n";
    return r.str();
}

bool FileManager::exportReportToFile(const std::string& report, const std::string& month, std::string& fileName) const {
    createDataFolder();
    fileName = REPORTS_FOLDER + "/report_" + month + ".txt";
    std::ofstream file(fileName);
    if (!file) {
        return false;
    }
    file << report;
    return true;
}
