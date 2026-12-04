// ============================================================================
// IncomeManager.h             (Student 2 - Income Management)
// Manages monthly salary declarations (one per month) and extra income.
//
// Design rule: every income amount is ALSO a transaction. The IncomeRecord only
// remembers "which transaction is this month's salary". All totals are
// calculated from transactions, so income can never be counted twice.
// ============================================================================
#ifndef INCOMEMANAGER_H
#define INCOMEMANAGER_H

#include "IncomeRecord.h"
#include "Transaction.h"
#include "TransactionManager.h"
#include <vector>
#include <string>

class IncomeManager {
private:
    std::vector<IncomeRecord> records;

public:
    // Linear search for the salary record of a month. Returns index or -1.
    int findRecord(int year, int month) const;

    // Creates the salary for a month, or updates it if it already exists.
    // Keeps the IncomeRecord and its linked transaction synchronized.
    // Returns true on success; 'wasUpdate' tells which case happened.
    bool setMonthlyIncome(TransactionManager& transactionManager, double amount,
                          const std::string& date, const std::string& description,
                          bool& wasUpdate, std::string& message);

    // Adds an additional income source (Freelance, Business, Investments, Other).
    // Returns the new transaction ID or -1.
    int addIncome(TransactionManager& transactionManager, const std::string& category,
                  double amount, const std::string& description,
                  const std::string& date, std::string& message);

    // Total income of a month = sum of ALL income transactions in that month.
    double calculateTotalIncome(const std::vector<Transaction>& transactions,
                                const std::string& yearMonth) const;

    // Shows the salary record, every income transaction and per-category totals.
    void displayIncomeRecords(const std::vector<Transaction>& transactions,
                              int year, int month) const;

    // Called after a transaction is deleted. Removes a record linked to it.
    bool removeByTransactionId(int transactionId);

    // Repairs inconsistencies after loading files (missing links, changed amounts).
    // Returns the number of corrections made.
    int synchronizeWithTransactions(const std::vector<Transaction>& transactions);

    const std::vector<IncomeRecord>& getAll() const;
    void setData(const std::vector<IncomeRecord>& loaded);
};

#endif
