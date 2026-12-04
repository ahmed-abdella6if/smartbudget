// =====================================================================
// TransactionManager.h  -  STUDENT 1: Transaction Management
// Stores all transactions (income and expenses).
// The list is always sorted by ID, so we can use Binary Search.
// =====================================================================
#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include "Models.h"
#include <vector>
#include <string>

class TransactionManager {
private:
    std::vector<Transaction> transactions;
    int nextId = 1;   // next free ID (saved in the file, so IDs are never reused)

public:
    // Adds a transaction and returns its new ID
    int addTransaction(const std::string& type, const std::string& category,
                       double amount, const std::string& description, const std::string& date);

    // Removes a transaction. Returns false if the ID does not exist.
    bool deleteTransaction(int id);

    // Sets the salary of a month. Only ONE salary per month:
    // if it already exists, its amount is updated. Returns true if updated.
    bool setMonthlyIncome(const std::string& month, double amount);

    // ---- Searching ----
    int searchByID(int id) const;                        // Binary Search, returns index or -1
    int findSalary(const std::string& month) const;      // index of the month's salary or -1
    std::vector<Transaction> searchByCategory(const std::string& category) const;
    std::vector<Transaction> searchByType(const std::string& type) const;
    std::vector<Transaction> searchByAmount(double min, double max) const;
    std::vector<Transaction> searchByDate(const std::string& date) const;
    std::vector<Transaction> searchByMonth(const std::string& month) const;

    // ---- Display ----
    static void displayTransactions(const std::vector<Transaction>& list);
    void displayHistory(const std::string& month) const;   // with running balance

    // ---- Used by other modules ----
    const std::vector<Transaction>& getAll() const { return transactions; }
    int getNextId() const { return nextId; }
    void setData(const std::vector<Transaction>& list, int savedNextId);
};

#endif
