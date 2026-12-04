// ============================================================================
// FileManager.cpp             (Student 4 - Data Management)
// ============================================================================
#include "FileManager.h"
#include "InputValidator.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <set>
#include <filesystem>

namespace fs = std::filesystem;

namespace {
    const std::string TRANSACTIONS_HEADER =
        "# SmartBudget transactions file. Format: id|type|category|amount|description|date";
    const std::string BUDGETS_HEADER =
        "# SmartBudget budgets file. Format: year|month|category|amount";
    const std::string INCOME_HEADER =
        "# SmartBudget income file (monthly salary). Format: year|month|amount|transactionId|date|description";

    // Money is always written with exactly two decimals, e.g. 250.50
    std::string amountToText(double amount) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << amount;
        return out.str();
    }

    // True for lines that carry no data (empty lines and '#' comments).
    bool isIgnorableLine(const std::string& line) {
        return line.empty() || line[0] == '#';
    }
}

FileManager::FileManager(const std::string& directory)
    : dataDirectory(directory),
      transactionsPath(directory + "/transactions.txt"),
      budgetsPath(directory + "/budgets.txt"),
      incomePath(directory + "/income.txt"),
      reportsDirectory(directory + "/reports") {}

std::string FileManager::getReportsDirectory() const {
    return reportsDirectory;
}

// ---------------------------------------------------------------------------
// Parsing helpers
// ---------------------------------------------------------------------------
std::vector<std::string> FileManager::splitLine(const std::string& line, char delimiter) {
    // Walk through the line character by character; every delimiter ends a field.
    // "a|b||c" -> {"a", "b", "", "c"}  (empty fields are kept so we can detect them)
    std::vector<std::string> fields;
    std::string current;
    for (char c : line) {
        if (c == delimiter) {
            fields.push_back(InputValidator::trim(current));
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(InputValidator::trim(current));
    return fields;
}

bool FileManager::parseInt(const std::string& text, int& value) {
    try {
        size_t used = 0;
        int result = std::stoi(text, &used);
        if (used != text.size()) {
            return false;  // extra characters like "12abc"
        }
        value = result;
        return true;
    } catch (...) {  // std::invalid_argument or std::out_of_range
        return false;
    }
}

bool FileManager::parseDouble(const std::string& text, double& value) {
    try {
        size_t used = 0;
        double result = std::stod(text, &used);
        if (used != text.size()) {
            return false;
        }
        value = result;
        return true;
    } catch (...) {
        return false;
    }
}

// ---------------------------------------------------------------------------
// File creation and safe writing
// ---------------------------------------------------------------------------
bool FileManager::createFileIfMissing(const std::string& path, const std::string& header) const {
    std::ifstream test(path);
    if (test.is_open()) {
        return true;  // already exists, never overwrite existing data
    }
    std::ofstream out(path);
    if (!out) {
        return false;
    }
    out << header << "\n";
    return static_cast<bool>(out);
}

bool FileManager::ensureDataFiles() const {
    std::error_code error;
    fs::create_directories(dataDirectory, error);
    fs::create_directories(reportsDirectory, error);

    bool ok = createFileIfMissing(transactionsPath, TRANSACTIONS_HEADER + "\nNEXT_ID|1");
    ok = createFileIfMissing(budgetsPath, BUDGETS_HEADER) && ok;
    ok = createFileIfMissing(incomePath, INCOME_HEADER) && ok;
    return ok;
}

bool FileManager::writeFileSafely(const std::string& path, const std::string& content) const {
    std::string tempPath = path + ".tmp";
    {
        std::ofstream out(tempPath, std::ios::trunc);
        if (!out) {
            return false;
        }
        out << content;
        out.flush();
        if (!out) {
            return false;  // disk full or write error: the original file is untouched
        }
    }  // file is closed here

    std::error_code error;
    fs::rename(tempPath, path, error);
    if (error) {
        // Some older compilers cannot rename over an existing file on Windows.
        fs::remove(path, error);
        fs::rename(tempPath, path, error);
        if (error) {
            return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// Transactions
// ---------------------------------------------------------------------------
bool FileManager::saveTransactionsToFile(const std::vector<Transaction>& transactions, int nextId) const {
    std::ostringstream content;
    content << TRANSACTIONS_HEADER << "\n";
    content << "NEXT_ID|" << nextId << "\n";
    for (const Transaction& t : transactions) {
        content << t.id << "|" << t.type << "|" << t.category << "|"
                << amountToText(t.amount) << "|" << t.description << "|" << t.date << "\n";
    }
    return writeFileSafely(transactionsPath, content.str());
}

// ---------------------------------------------------------------------------
// loadTransactionsFromFile
// Reads the file line by line. Each line must have exactly 6 valid fields.
// Invalid or duplicate lines are skipped (and counted) instead of crashing,
// so one corrupted line never destroys the rest of the data.
// ---------------------------------------------------------------------------
LoadResult FileManager::loadTransactionsFromFile(std::vector<Transaction>& transactions, int& nextId) const {
    LoadResult result;
    transactions.clear();
    nextId = 1;

    std::ifstream in(transactionsPath);
    if (!in.is_open()) {
        return result;  // missing file: start with empty data
    }
    result.fileFound = true;

    std::set<int> seenIds;  // to detect duplicate IDs
    std::string line;
    while (std::getline(in, line)) {
        line = InputValidator::trim(line);
        if (isIgnorableLine(line)) {
            continue;
        }

        std::vector<std::string> fields = splitLine(line, '|');

        // Special line that stores the next free ID.
        if (fields.size() == 2 && fields[0] == "NEXT_ID") {
            int value = 0;
            if (parseInt(fields[1], value) && value > 0) {
                nextId = value;
            } else {
                result.skipped++;
            }
            continue;
        }

        if (fields.size() != 6) {
            result.skipped++;
            continue;
        }

        Transaction t;
        double amount = 0.0;
        if (!parseInt(fields[0], t.id) || t.id <= 0 || !parseDouble(fields[3], amount)) {
            result.skipped++;
            continue;
        }
        t.type = fields[1];
        t.category = fields[2];
        t.amount = InputValidator::roundToCents(amount);
        t.description = fields[4];
        t.date = fields[5];

        bool valid = isValidCategoryForType(t.type, t.category)
                     && InputValidator::isValidAmount(t.amount)
                     && InputValidator::isValidDescription(t.description)
                     && InputValidator::isValidDate(t.date)
                     && seenIds.count(t.id) == 0;
        if (!valid) {
            result.skipped++;
            continue;
        }

        seenIds.insert(t.id);
        transactions.push_back(t);
        result.loaded++;
    }
    return result;
}

// ---------------------------------------------------------------------------
// Budgets
// ---------------------------------------------------------------------------
bool FileManager::saveBudgetsToFile(const std::vector<Budget>& budgets) const {
    std::ostringstream content;
    content << BUDGETS_HEADER << "\n";
    for (const Budget& b : budgets) {
        content << b.year << "|" << b.month << "|" << b.category << "|" << amountToText(b.amount) << "\n";
    }
    return writeFileSafely(budgetsPath, content.str());
}

LoadResult FileManager::loadBudgetsFromFile(std::vector<Budget>& budgets) const {
    LoadResult result;
    budgets.clear();

    std::ifstream in(budgetsPath);
    if (!in.is_open()) {
        return result;
    }
    result.fileFound = true;

    std::set<std::string> seenKeys;  // "YYYY-MM|Category" must be unique
    std::string line;
    while (std::getline(in, line)) {
        line = InputValidator::trim(line);
        if (isIgnorableLine(line)) {
            continue;
        }
        std::vector<std::string> fields = splitLine(line, '|');
        if (fields.size() != 4) {
            result.skipped++;
            continue;
        }

        Budget b;
        double amount = 0.0;
        if (!parseInt(fields[0], b.year) || !parseInt(fields[1], b.month) || !parseDouble(fields[3], amount)) {
            result.skipped++;
            continue;
        }
        b.category = fields[2];
        b.amount = InputValidator::roundToCents(amount);

        std::string key = makeYearMonth(b.year, b.month) + "|" + b.category;
        bool valid = b.year >= InputValidator::MIN_YEAR && b.year <= InputValidator::MAX_YEAR
                     && b.month >= 1 && b.month <= 12
                     && isValidExpenseCategory(b.category)
                     && InputValidator::isValidAmount(b.amount)
                     && seenKeys.count(key) == 0;
        if (!valid) {
            result.skipped++;
            continue;
        }
        seenKeys.insert(key);
        budgets.push_back(b);
        result.loaded++;
    }
    return result;
}

// ---------------------------------------------------------------------------
// Income records
// ---------------------------------------------------------------------------
bool FileManager::saveIncomeToFile(const std::vector<IncomeRecord>& records) const {
    std::ostringstream content;
    content << INCOME_HEADER << "\n";
    for (const IncomeRecord& r : records) {
        content << r.year << "|" << r.month << "|" << amountToText(r.amount) << "|"
                << r.transactionId << "|" << r.date << "|" << r.description << "\n";
    }
    return writeFileSafely(incomePath, content.str());
}

LoadResult FileManager::loadIncomeFromFile(std::vector<IncomeRecord>& records) const {
    LoadResult result;
    records.clear();

    std::ifstream in(incomePath);
    if (!in.is_open()) {
        return result;
    }
    result.fileFound = true;

    std::set<std::string> seenMonths;  // one salary per month
    std::string line;
    while (std::getline(in, line)) {
        line = InputValidator::trim(line);
        if (isIgnorableLine(line)) {
            continue;
        }
        std::vector<std::string> fields = splitLine(line, '|');
        if (fields.size() != 6) {
            result.skipped++;
            continue;
        }

        IncomeRecord r;
        double amount = 0.0;
        if (!parseInt(fields[0], r.year) || !parseInt(fields[1], r.month)
            || !parseDouble(fields[2], amount) || !parseInt(fields[3], r.transactionId)) {
            result.skipped++;
            continue;
        }
        r.amount = InputValidator::roundToCents(amount);
        r.date = fields[4];
        r.description = fields[5];

        std::string monthKey = makeYearMonth(r.year, r.month);
        bool valid = InputValidator::isValidDate(r.date)
                     && r.date.substr(0, 7) == monthKey  // date must be inside year/month
                     && InputValidator::isValidAmount(r.amount)
                     && r.transactionId > 0
                     && InputValidator::isValidDescription(r.description)
                     && seenMonths.count(monthKey) == 0;
        if (!valid) {
            result.skipped++;
            continue;
        }
        seenMonths.insert(monthKey);
        records.push_back(r);
        result.loaded++;
    }
    return result;
}
