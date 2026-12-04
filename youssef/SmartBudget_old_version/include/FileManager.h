// ============================================================================
// FileManager.h               (Student 4 - Data Management)
// Saves and loads all data as pipe-delimited text files.
//
// File formats ('#' lines are comments, ignored when loading):
//   Data/transactions.txt   NEXT_ID|<number>
//                           id|type|category|amount|description|date
//   Data/budgets.txt        year|month|category|amount
//   Data/income.txt         year|month|amount|transactionId|date|description
//
// '|' is used as the separator because descriptions may contain spaces and
// commas. Input validation forbids '|' inside descriptions.
// ============================================================================
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Transaction.h"
#include "Budget.h"
#include "IncomeRecord.h"
#include <vector>
#include <string>

// Summary of one load operation.
struct LoadResult {
    bool fileFound = false;
    int loaded = 0;    // valid records loaded
    int skipped = 0;   // corrupted / invalid / duplicate lines ignored
};

class FileManager {
private:
    std::string dataDirectory;
    std::string transactionsPath;
    std::string budgetsPath;
    std::string incomePath;
    std::string reportsDirectory;

    // Writes to "<path>.tmp" first, then replaces the real file.
    // If the program stops while writing, the old file is still intact.
    bool writeFileSafely(const std::string& path, const std::string& content) const;
    bool createFileIfMissing(const std::string& path, const std::string& header) const;

public:
    explicit FileManager(const std::string& directory = "Data");

    // Creates Data/, Data/reports/ and empty data files when they are missing.
    bool ensureDataFiles() const;

    bool saveTransactionsToFile(const std::vector<Transaction>& transactions, int nextId) const;
    LoadResult loadTransactionsFromFile(std::vector<Transaction>& transactions, int& nextId) const;

    bool saveBudgetsToFile(const std::vector<Budget>& budgets) const;
    LoadResult loadBudgetsFromFile(std::vector<Budget>& budgets) const;

    bool saveIncomeToFile(const std::vector<IncomeRecord>& records) const;
    LoadResult loadIncomeFromFile(std::vector<IncomeRecord>& records) const;

    std::string getReportsDirectory() const;

    // ---- Parsing helpers (public so they can be reused/tested) ----
    static std::vector<std::string> splitLine(const std::string& line, char delimiter);
    static bool parseInt(const std::string& text, int& value);
    static bool parseDouble(const std::string& text, double& value);
};

#endif
