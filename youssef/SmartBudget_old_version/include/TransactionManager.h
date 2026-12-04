// ============================================================================
// TransactionManager.h        (Student 1 - Transaction Management)
// Owns the list of all transactions. Adds, deletes, searches and displays them.
//
// Invariant: the vector is ALWAYS sorted by ID (ascending), because new IDs
// are always larger than old ones and are appended at the end. This allows
// searchByID() to use Binary Search.
// ============================================================================
#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include "Transaction.h"
#include <vector>
#include <string>

class TransactionManager {
private:
    std::vector<Transaction> transactions;
    int nextId;  // next ID to assign; saved in the file so IDs are never reused

    void sortByIdAfterLoading();  // restores the "sorted by ID" invariant

public:
    TransactionManager();

    // Validates all fields, assigns a unique ID and stores the transaction.
    // Returns the new ID, or -1 on failure (errorMessage explains why).
    int addTransaction(const std::string& type, const std::string& category,
                       double amount, const std::string& description,
                       const std::string& date, std::string& errorMessage);

    // Returns a new unique ID (nextId, then increments it).
    int generateTransactionID();

    // Removes the transaction with this ID. Returns false if not found.
    bool deleteTransaction(int id);

    // Changes amount/date/description of an existing transaction (used for salary updates).
    bool updateTransaction(int id, double amount, const std::string& date,
                           const std::string& description);

    // ---- Searching ----
    int searchByID(int id) const;  // Binary search: returns index or -1
    std::vector<Transaction> searchByCategory(const std::string& category) const;
    std::vector<Transaction> searchByType(const std::string& type) const;
    std::vector<Transaction> searchByAmount(double minAmount, double maxAmount) const;
    std::vector<Transaction> searchByDate(const std::string& date) const;
    std::vector<Transaction> searchByMonth(const std::string& yearMonth) const;

    // ---- Display ----
    // Prints a formatted table of any list of transactions with totals.
    static void displayTransactions(const std::vector<Transaction>& list);
    // Prints one month in date order with a running balance column.
    void displayHistory(const std::string& yearMonth) const;

    // ---- Access for other modules ----
    const std::vector<Transaction>& getAll() const;
    const Transaction& getAt(int index) const;
    bool isEmpty() const;
    int getNextId() const;

    // Replaces all data (used once after loading from file).
    void setData(const std::vector<Transaction>& loaded, int savedNextId);
};

#endif
