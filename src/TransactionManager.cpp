// =====================================================================
// TransactionManager.cpp  -  STUDENT 1: Transaction Management
// =====================================================================
#include "TransactionManager.h"
#include "Analysis.h"
#include "UI.h"

#include <iostream>
#include <iomanip>
#include <sstream>

int TransactionManager::addTransaction(const std::string& type, const std::string& category,
                                       double amount, const std::string& description,
                                       const std::string& date) {
    Transaction t;
    t.id = nextId;           // give the next free ID
    nextId++;
    t.type = type;
    t.category = category;
    t.amount = amount;
    t.description = description;
    t.date = date;

    transactions.push_back(t);   // new IDs are bigger, so the list stays sorted by ID
    return t.id;
}

bool TransactionManager::deleteTransaction(int id) {
    int index = searchByID(id);
    if (index == -1) {
        return false;
    }
    transactions.erase(transactions.begin() + index);
    return true;
}

bool TransactionManager::setMonthlyIncome(const std::string& month, double amount) {
    int index = findSalary(month);
    if (index != -1) {
        transactions[index].amount = amount;   // update the existing salary
        return true;
    }
    addTransaction("Income", "Salary", amount, "Monthly salary", month + "-01");
    return false;
}

// ---------------------------------------------------------------------
// Binary Search  -  O(log n)
// Look at the middle element. If its ID is too small, search the right
// half; if too big, search the left half. Repeat until found.
// ---------------------------------------------------------------------
int TransactionManager::searchByID(int id) const {
    int low = 0;
    int high = (int)transactions.size() - 1;

    while (low <= high) {
        int middle = (low + high) / 2;
        if (transactions[middle].id == id) {
            return middle;            // found
        } else if (transactions[middle].id < id) {
            low = middle + 1;         // go right
        } else {
            high = middle - 1;        // go left
        }
    }
    return -1;                        // not found
}

// ---------------------------------------------------------------------
// Linear searches  -  O(n): check every transaction one by one
// ---------------------------------------------------------------------
int TransactionManager::findSalary(const std::string& month) const {
    for (int i = 0; i < (int)transactions.size(); i++) {
        const Transaction& t = transactions[i];
        if (t.type == "Income" && t.category == "Salary" && t.date.substr(0, 7) == month) {
            return i;
        }
    }
    return -1;
}

std::vector<Transaction> TransactionManager::searchByCategory(const std::string& category) const {
    std::vector<Transaction> result;
    for (const Transaction& t : transactions) {
        if (t.category == category) result.push_back(t);
    }
    return result;
}

std::vector<Transaction> TransactionManager::searchByType(const std::string& type) const {
    std::vector<Transaction> result;
    for (const Transaction& t : transactions) {
        if (t.type == type) result.push_back(t);
    }
    return result;
}

std::vector<Transaction> TransactionManager::searchByAmount(double min, double max) const {
    std::vector<Transaction> result;
    for (const Transaction& t : transactions) {
        // small tolerance (half a cent) because doubles are not 100% exact
        if (t.amount >= min - 0.005 && t.amount <= max + 0.005) result.push_back(t);
    }
    return result;
}

std::vector<Transaction> TransactionManager::searchByDate(const std::string& date) const {
    std::vector<Transaction> result;
    for (const Transaction& t : transactions) {
        if (t.date == date) result.push_back(t);
    }
    return result;
}

std::vector<Transaction> TransactionManager::searchByMonth(const std::string& month) const {
    std::vector<Transaction> result;
    for (const Transaction& t : transactions) {
        if (t.date.substr(0, 7) == month) result.push_back(t);
    }
    return result;
}

// ---------------------------------------------------------------------
// Display
// ---------------------------------------------------------------------
void TransactionManager::displayTransactions(const std::vector<Transaction>& list) {
    if (list.empty()) {
        UI::info("No transactions found.");
        return;
    }

    std::cout << UI::BOLD << std::left << std::setw(5) << "ID" << std::setw(12) << "Date"
              << std::setw(9) << "Type" << std::setw(16) << "Category"
              << std::right << std::setw(12) << "Amount" << "  " << std::left << "Description"
              << UI::RESET << "\n";
    UI::line();

    double income = 0, expenses = 0;
    for (const Transaction& t : list) {
        std::string color = (t.type == "Income") ? UI::GREEN : UI::RED;
        std::cout << std::left << std::setw(5) << t.id << std::setw(12) << t.date
                  << color << std::setw(9) << t.type << UI::RESET
                  << std::setw(16) << t.category
                  << color << std::right << std::setw(12) << std::fixed << std::setprecision(2)
                  << t.amount << UI::RESET << "  " << std::left << t.description << "\n";

        if (t.type == "Income") income += t.amount;
        else expenses += t.amount;
    }
    UI::line();
    std::cout << "  " << list.size() << " transaction(s)   "
              << UI::GREEN << "Income: " << UI::money(income) << UI::RESET << "   "
              << UI::RED << "Expenses: " << UI::money(expenses) << UI::RESET << "\n";
}

// Shows one month in date order. After every row we print the balance so far:
// income adds to the balance, an expense subtracts from it.
void TransactionManager::displayHistory(const std::string& month) const {
    std::vector<Transaction> list = searchByMonth(month);
    if (list.empty()) {
        UI::info("No transactions in " + month + ".");
        return;
    }
    Analysis::sortTransactions(list, 3);   // 3 = by date

    std::cout << UI::BOLD << std::left << std::setw(12) << "Date" << std::setw(16) << "Category"
              << std::right << std::setw(14) << "Amount" << std::setw(16) << "Balance" << UI::RESET << "\n";
    UI::line();

    double balance = 0;
    for (const Transaction& t : list) {
        std::string sign;
        if (t.type == "Income") {
            balance += t.amount;
            sign = UI::GREEN + "+";
        } else {
            balance -= t.amount;
            sign = UI::RED + "-";
        }
        std::ostringstream amountText;
        amountText << std::fixed << std::setprecision(2) << t.amount;
        std::cout << std::left << std::setw(12) << t.date << std::setw(16) << t.category
                  << sign << std::right << std::setw(13) << amountText.str() << UI::RESET
                  << std::setw(16) << std::fixed << std::setprecision(2) << balance << "\n";
    }
    UI::line();
    std::cout << "  Final balance for " << month << ": " << UI::BOLD << UI::money(balance) << UI::RESET << "\n";
    if (balance < 0) {
        UI::warning("You spent more than you earned this month.");
    }
}

void TransactionManager::setData(const std::vector<Transaction>& list, int savedNextId) {
    transactions = list;
    nextId = savedNextId;
    // make sure nextId is bigger than every ID we already have
    if (!transactions.empty() && nextId <= transactions.back().id) {
        nextId = transactions.back().id + 1;
    }
}
