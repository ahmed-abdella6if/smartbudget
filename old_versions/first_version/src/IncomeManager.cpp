// ============================================================================
// IncomeManager.cpp           (Student 2 - Income Management)
// ============================================================================
#include "IncomeManager.h"
#include "InputValidator.h"
#include "ConsoleUI.h"

#include <iostream>
#include <iomanip>

namespace {
    // Linear search for a transaction ID inside a list. Returns index or -1.
    int findTransactionIndex(const std::vector<Transaction>& transactions, int id) {
        for (size_t i = 0; i < transactions.size(); i++) {
            if (transactions[i].id == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    // Reads year and month numbers out of a "YYYY-MM-DD" date.
    void splitDate(const std::string& date, int& year, int& month) {
        year = std::stoi(date.substr(0, 4));
        month = std::stoi(date.substr(5, 2));
    }
}

int IncomeManager::findRecord(int year, int month) const {
    for (size_t i = 0; i < records.size(); i++) {
        if (records[i].year == year && records[i].month == month) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// setMonthlyIncome
// Case A - the month already has a salary: update the record AND its linked
//          transaction, so both files stay consistent (no duplicate salary).
// Case B - first salary of the month: create an Income/Salary transaction,
//          then store a record that remembers its transaction ID.
// ---------------------------------------------------------------------------
bool IncomeManager::setMonthlyIncome(TransactionManager& transactionManager, double amount,
                                     const std::string& date, const std::string& description,
                                     bool& wasUpdate, std::string& message) {
    wasUpdate = false;
    if (!InputValidator::isValidDate(date)) {
        message = "Invalid salary date.";
        return false;
    }
    if (!InputValidator::isValidAmount(InputValidator::roundToCents(amount))) {
        message = "Monthly income must be greater than zero.";
        return false;
    }

    int year = 0;
    int month = 0;
    splitDate(date, year, month);
    int recordIndex = findRecord(year, month);

    // ---- Case A: update the existing salary ----
    if (recordIndex != -1) {
        IncomeRecord& record = records[recordIndex];
        if (transactionManager.updateTransaction(record.transactionId, amount, date, description)) {
            record.amount = InputValidator::roundToCents(amount);
            record.date = date;
            record.description = description;
            wasUpdate = true;
            message = "Monthly salary for " + makeYearMonth(year, month) + " updated to "
                      + ConsoleUI::formatMoney(record.amount) + ".";
            return true;
        }
        // The linked transaction no longer exists: drop the broken record and recreate below.
        records.erase(records.begin() + recordIndex);
    }

    // ---- Case B: create a new salary ----
    std::string error;
    int newId = transactionManager.addTransaction(TYPE_INCOME, SALARY_CATEGORY, amount,
                                                  description, date, error);
    if (newId == -1) {
        message = error;
        return false;
    }

    IncomeRecord record;
    record.year = year;
    record.month = month;
    record.amount = InputValidator::roundToCents(amount);
    record.transactionId = newId;
    record.date = date;
    record.description = description;
    records.push_back(record);

    message = "Monthly salary for " + makeYearMonth(year, month) + " set to "
              + ConsoleUI::formatMoney(record.amount) + " (Transaction ID " + std::to_string(newId) + ").";
    return true;
}

int IncomeManager::addIncome(TransactionManager& transactionManager, const std::string& category,
                             double amount, const std::string& description,
                             const std::string& date, std::string& message) {
    // Salary has its own rule (one per month) and must go through setMonthlyIncome().
    if (category == SALARY_CATEGORY) {
        message = "Salary must be set with 'Set / Update Monthly Salary'.";
        return -1;
    }
    int newId = transactionManager.addTransaction(TYPE_INCOME, category, amount,
                                                  description, date, message);
    if (newId != -1) {
        message = category + " income of " + ConsoleUI::formatMoney(InputValidator::roundToCents(amount))
                  + " added (Transaction ID " + std::to_string(newId) + ").";
    }
    return newId;
}

double IncomeManager::calculateTotalIncome(const std::vector<Transaction>& transactions,
                                           const std::string& yearMonth) const {
    double total = 0.0;
    for (const Transaction& t : transactions) {
        if (t.type == TYPE_INCOME && isInMonth(t, yearMonth)) {
            total += t.amount;
        }
    }
    return total;
}

void IncomeManager::displayIncomeRecords(const std::vector<Transaction>& transactions,
                                         int year, int month) const {
    std::string yearMonth = makeYearMonth(year, month);

    // ---- Salary record ----
    int recordIndex = findRecord(year, month);
    if (recordIndex == -1) {
        ConsoleUI::printInfo("No monthly salary set for " + yearMonth + ".");
    } else {
        const IncomeRecord& r = records[recordIndex];
        std::cout << "Monthly salary: " << ConsoleUI::formatMoney(r.amount)
                  << "  (date " << r.date << ", \"" << r.description
                  << "\", Transaction ID " << r.transactionId << ")\n";
    }

    // ---- Every income transaction of the month + total per category ----
    double categoryTotals[INCOME_CATEGORY_COUNT] = {0.0};
    int count = 0;

    std::cout << "\n" << std::left << std::setw(6) << "ID" << std::setw(12) << "Date"
              << std::setw(14) << "Category" << std::right << std::setw(16) << "Amount (EGP)"
              << "   " << std::left << "Description" << "\n";
    ConsoleUI::printLine('-');

    for (const Transaction& t : transactions) {
        if (t.type != TYPE_INCOME || !isInMonth(t, yearMonth)) {
            continue;
        }
        count++;
        std::cout << std::left << std::setw(6) << t.id << std::setw(12) << t.date
                  << std::setw(14) << t.category << std::right << std::setw(16)
                  << ConsoleUI::formatAmount(t.amount) << "   " << std::left
                  << ConsoleUI::shorten(t.description, 30) << "\n";
        for (int i = 0; i < INCOME_CATEGORY_COUNT; i++) {
            if (INCOME_CATEGORIES[i] == t.category) {
                categoryTotals[i] += t.amount;
            }
        }
    }

    if (count == 0) {
        ConsoleUI::printInfo("No income transactions for " + yearMonth + ".");
        return;
    }

    ConsoleUI::printLine('-');
    std::cout << "Income by source:\n";
    for (int i = 0; i < INCOME_CATEGORY_COUNT; i++) {
        if (categoryTotals[i] > 0) {
            std::cout << "  " << std::left << std::setw(14) << INCOME_CATEGORIES[i]
                      << std::right << std::setw(18) << ConsoleUI::formatMoney(categoryTotals[i]) << "\n";
        }
    }
    std::cout << "TOTAL MONTHLY INCOME (" << yearMonth << "): "
              << ConsoleUI::formatMoney(calculateTotalIncome(transactions, yearMonth)) << "\n";
}

bool IncomeManager::removeByTransactionId(int transactionId) {
    for (size_t i = 0; i < records.size(); i++) {
        if (records[i].transactionId == transactionId) {
            records.erase(records.begin() + i);
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// synchronizeWithTransactions
// Transactions are the "source of truth". After loading the files we repair:
//   1. records pointing to a missing / non-salary transaction -> removed
//   2. records whose amount/date differ from their transaction -> corrected
//   3. two records for the same month                          -> keep first
//   4. salary transactions without any record                  -> record added
// ---------------------------------------------------------------------------
int IncomeManager::synchronizeWithTransactions(const std::vector<Transaction>& transactions) {
    int corrections = 0;

    // Steps 1 and 2
    size_t i = 0;
    while (i < records.size()) {
        int txIndex = findTransactionIndex(transactions, records[i].transactionId);
        if (txIndex == -1 || transactions[txIndex].type != TYPE_INCOME
            || transactions[txIndex].category != SALARY_CATEGORY) {
            records.erase(records.begin() + i);
            corrections++;
            continue;  // do not advance i: the next element moved into position i
        }
        const Transaction& t = transactions[txIndex];
        int year = 0;
        int month = 0;
        splitDate(t.date, year, month);
        if (records[i].amount != t.amount || records[i].date != t.date
            || records[i].year != year || records[i].month != month
            || records[i].description != t.description) {
            records[i].amount = t.amount;
            records[i].date = t.date;
            records[i].year = year;
            records[i].month = month;
            records[i].description = t.description;
            corrections++;
        }
        i++;
    }

    // Step 3: duplicates of the same month
    for (size_t a = 0; a < records.size(); a++) {
        size_t b = a + 1;
        while (b < records.size()) {
            if (records[b].year == records[a].year && records[b].month == records[a].month) {
                records.erase(records.begin() + b);
                corrections++;
            } else {
                b++;
            }
        }
    }

    // Step 4: salary transactions without a record
    for (const Transaction& t : transactions) {
        if (t.type != TYPE_INCOME || t.category != SALARY_CATEGORY) {
            continue;
        }
        int year = 0;
        int month = 0;
        splitDate(t.date, year, month);
        if (findRecord(year, month) == -1) {
            IncomeRecord record;
            record.year = year;
            record.month = month;
            record.amount = t.amount;
            record.transactionId = t.id;
            record.date = t.date;
            record.description = t.description;
            records.push_back(record);
            corrections++;
        }
    }
    return corrections;
}

const std::vector<IncomeRecord>& IncomeManager::getAll() const {
    return records;
}

void IncomeManager::setData(const std::vector<IncomeRecord>& loaded) {
    records = loaded;
}
