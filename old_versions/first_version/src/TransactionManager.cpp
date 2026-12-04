// ============================================================================
// TransactionManager.cpp      (Student 1 - Transaction Management)
// ============================================================================
#include "TransactionManager.h"
#include "InputValidator.h"
#include "ConsoleUI.h"
#include "Sorting.h"

#include <iostream>
#include <iomanip>
#include <cmath>

namespace {
    // Money is compared in whole cents to avoid floating-point equality problems
    // (for example 0.1 + 0.2 is not exactly 0.3 as a double).
    long long toCents(double amount) {
        return std::llround(amount * 100.0);
    }

    void printTableHeader() {
        std::cout << std::left
                  << std::setw(6) << "ID"
                  << std::setw(12) << "Date"
                  << std::setw(9) << "Type"
                  << std::setw(16) << "Category"
                  << std::right << std::setw(16) << "Amount (EGP)"
                  << "   " << std::left << "Description" << "\n";
        ConsoleUI::printLine('-');
    }

    void printTableRow(const Transaction& t) {
        std::cout << std::left
                  << std::setw(6) << t.id
                  << std::setw(12) << t.date
                  << std::setw(9) << t.type
                  << std::setw(16) << t.category
                  << std::right << std::setw(16) << ConsoleUI::formatAmount(t.amount)
                  << "   " << std::left << ConsoleUI::shorten(t.description, 30) << "\n";
    }
}

TransactionManager::TransactionManager() : nextId(1) {}

int TransactionManager::generateTransactionID() {
    // IDs only grow. Because nextId is saved in the file, an ID that belonged
    // to a deleted transaction is never given to a new one.
    int id = nextId;
    nextId++;
    return id;
}

int TransactionManager::addTransaction(const std::string& type, const std::string& category,
                                       double amount, const std::string& description,
                                       const std::string& date, std::string& errorMessage) {
    // ---- Step 1: validate every field (defensive: never trust the caller) ----
    if (type != TYPE_INCOME && type != TYPE_EXPENSE) {
        errorMessage = "Transaction type must be Income or Expense.";
        return -1;
    }
    if (!isValidCategoryForType(type, category)) {
        errorMessage = "Category '" + category + "' is not valid for type " + type + ".";
        return -1;
    }
    double roundedAmount = InputValidator::roundToCents(amount);
    if (!InputValidator::isValidAmount(roundedAmount)) {
        errorMessage = "Amount must be greater than 0 and at most 10,000,000 EGP.";
        return -1;
    }
    if (!InputValidator::isValidDate(date)) {
        errorMessage = "Date must be a real date in the format YYYY-MM-DD.";
        return -1;
    }
    if (!InputValidator::isValidDescription(description)) {
        errorMessage = "Description must be 1-40 characters and must not contain '|'.";
        return -1;
    }

    // ---- Step 2: build the record with a new unique ID ----
    Transaction t;
    t.id = generateTransactionID();
    t.type = type;
    t.category = category;
    t.amount = roundedAmount;
    t.description = description;
    t.date = date;

    // ---- Step 3: append. IDs grow, so the vector stays sorted by ID. ----
    transactions.push_back(t);
    errorMessage = "";
    return t.id;
}

bool TransactionManager::deleteTransaction(int id) {
    int index = searchByID(id);  // O(log n) binary search
    if (index == -1) {
        return false;
    }
    // erase() shifts the following elements left, so the order (sorted by ID) is kept.
    transactions.erase(transactions.begin() + index);
    return true;
}

bool TransactionManager::updateTransaction(int id, double amount, const std::string& date,
                                           const std::string& description) {
    int index = searchByID(id);
    double roundedAmount = InputValidator::roundToCents(amount);
    if (index == -1 || !InputValidator::isValidAmount(roundedAmount)
        || !InputValidator::isValidDate(date) || !InputValidator::isValidDescription(description)) {
        return false;
    }
    transactions[index].amount = roundedAmount;
    transactions[index].date = date;
    transactions[index].description = description;
    return true;
}

// ---------------------------------------------------------------------------
// Binary Search by ID
// The vector is sorted by ID, so we repeatedly look at the middle element and
// throw away the half that cannot contain the ID.
// Time complexity: O(log n)   (1,000 transactions -> at most ~10 comparisons)
// ---------------------------------------------------------------------------
int TransactionManager::searchByID(int id) const {
    int low = 0;
    int high = static_cast<int>(transactions.size()) - 1;

    while (low <= high) {
        int middle = low + (high - low) / 2;  // avoids overflow of (low + high)
        if (transactions[middle].id == id) {
            return middle;
        }
        if (transactions[middle].id < id) {
            low = middle + 1;   // ID is in the right half
        } else {
            high = middle - 1;  // ID is in the left half
        }
    }
    return -1;  // not found
}

// ---------------------------------------------------------------------------
// Linear searches: check every transaction once. Time complexity: O(n)
// (The data is not sorted by these fields, so binary search cannot be used.)
// ---------------------------------------------------------------------------
std::vector<Transaction> TransactionManager::searchByCategory(const std::string& category) const {
    std::vector<Transaction> results;
    for (const Transaction& t : transactions) {
        if (t.category == category) {
            results.push_back(t);
        }
    }
    return results;
}

std::vector<Transaction> TransactionManager::searchByType(const std::string& type) const {
    std::vector<Transaction> results;
    for (const Transaction& t : transactions) {
        if (t.type == type) {
            results.push_back(t);
        }
    }
    return results;
}

std::vector<Transaction> TransactionManager::searchByAmount(double minAmount, double maxAmount) const {
    std::vector<Transaction> results;
    long long minCents = toCents(minAmount);
    long long maxCents = toCents(maxAmount);
    for (const Transaction& t : transactions) {
        long long cents = toCents(t.amount);
        if (cents >= minCents && cents <= maxCents) {
            results.push_back(t);
        }
    }
    return results;
}

std::vector<Transaction> TransactionManager::searchByDate(const std::string& date) const {
    std::vector<Transaction> results;
    for (const Transaction& t : transactions) {
        if (t.date == date) {
            results.push_back(t);
        }
    }
    return results;
}

std::vector<Transaction> TransactionManager::searchByMonth(const std::string& yearMonth) const {
    std::vector<Transaction> results;
    for (const Transaction& t : transactions) {
        if (isInMonth(t, yearMonth)) {
            results.push_back(t);
        }
    }
    return results;
}

void TransactionManager::displayTransactions(const std::vector<Transaction>& list) {
    if (list.empty()) {
        ConsoleUI::printInfo("No transactions to display.");
        return;
    }

    printTableHeader();
    double totalIncome = 0.0;
    double totalExpenses = 0.0;
    for (const Transaction& t : list) {
        printTableRow(t);
        if (t.type == TYPE_INCOME) {
            totalIncome += t.amount;
        } else {
            totalExpenses += t.amount;
        }
    }
    ConsoleUI::printLine('-');
    std::cout << "Transactions: " << list.size()
              << "   |   Income: " << ConsoleUI::formatMoney(totalIncome)
              << "   |   Expenses: " << ConsoleUI::formatMoney(totalExpenses) << "\n";
}

// ---------------------------------------------------------------------------
// Monthly history with running balance.
// 1. Collect the month's transactions.
// 2. Sort them by date (insertion sort from the Sorting module).
// 3. Walk through them in order: balance += income, balance -= expense.
// ---------------------------------------------------------------------------
void TransactionManager::displayHistory(const std::string& yearMonth) const {
    std::vector<Transaction> monthList = searchByMonth(yearMonth);
    if (monthList.empty()) {
        ConsoleUI::printInfo("No transactions recorded for " + yearMonth + ".");
        return;
    }

    Sorting::insertionSortByDate(monthList);

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(12) << "Date"
              << std::setw(16) << "Category"
              << std::right << std::setw(16) << "In (EGP)"
              << std::setw(16) << "Out (EGP)"
              << std::setw(18) << "Balance (EGP)" << "\n";
    ConsoleUI::printLine('-');

    double runningBalance = 0.0;
    for (const Transaction& t : monthList) {
        std::string incomeText = "";
        std::string expenseText = "";
        if (t.type == TYPE_INCOME) {
            runningBalance += t.amount;
            incomeText = ConsoleUI::formatAmount(t.amount);
        } else {
            runningBalance -= t.amount;
            expenseText = ConsoleUI::formatAmount(t.amount);
        }
        std::cout << std::left
                  << std::setw(6) << t.id
                  << std::setw(12) << t.date
                  << std::setw(16) << t.category
                  << std::right << std::setw(16) << incomeText
                  << std::setw(16) << expenseText
                  << std::setw(18) << ConsoleUI::formatAmount(runningBalance) << "\n";
    }
    ConsoleUI::printLine('-');
    std::cout << "Closing balance for " << yearMonth << ": " << ConsoleUI::formatMoney(runningBalance) << "\n";
    if (runningBalance < 0) {
        ConsoleUI::printWarning("Your expenses are higher than your income this month.");
    }
}

const std::vector<Transaction>& TransactionManager::getAll() const {
    return transactions;
}

const Transaction& TransactionManager::getAt(int index) const {
    return transactions.at(index);  // at() throws instead of reading invalid memory
}

bool TransactionManager::isEmpty() const {
    return transactions.empty();
}

int TransactionManager::getNextId() const {
    return nextId;
}

void TransactionManager::sortByIdAfterLoading() {
    // Insertion sort by ID. A saved file is normally already in order,
    // so this runs in about O(n) in practice.
    for (size_t i = 1; i < transactions.size(); i++) {
        Transaction current = transactions[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && transactions[j].id > current.id) {
            transactions[j + 1] = transactions[j];
            j--;
        }
        transactions[j + 1] = current;
    }
}

void TransactionManager::setData(const std::vector<Transaction>& loaded, int savedNextId) {
    transactions = loaded;
    sortByIdAfterLoading();

    // nextId must be larger than every existing ID, even if the file's
    // NEXT_ID line was missing or damaged.
    int maxId = 0;
    for (const Transaction& t : transactions) {
        if (t.id > maxId) {
            maxId = t.id;
        }
    }
    nextId = savedNextId;
    if (nextId <= maxId) {
        nextId = maxId + 1;
    }
    if (nextId < 1) {
        nextId = 1;
    }
}
