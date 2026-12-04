// ============================================================================
// FinanceManager.cpp          (Shared - Coordinator)
// ============================================================================
#include "FinanceManager.h"
#include "InputValidator.h"
#include "ConsoleUI.h"
#include "Analysis.h"
#include "Sorting.h"

#include <iostream>
#include <vector>
#include <climits>

using InputValidator::readInt;
using InputValidator::readAmount;
using InputValidator::readDate;
using InputValidator::readYearMonth;
using InputValidator::readYesNo;
using InputValidator::readText;

FinanceManager::FinanceManager() : fileManager("Data") {}

// ===========================================================================
// Persistence
// ===========================================================================
void FinanceManager::loadAllData() {
    if (!fileManager.ensureDataFiles()) {
        ConsoleUI::printWarning("Could not create the Data folder/files. Changes may not be saved.");
    }

    // ---- Transactions ----
    std::vector<Transaction> loadedTransactions;
    int nextId = 1;
    LoadResult tr = fileManager.loadTransactionsFromFile(loadedTransactions, nextId);
    transactionManager.setData(loadedTransactions, nextId);

    // ---- Budgets ----
    std::vector<Budget> loadedBudgets;
    LoadResult br = fileManager.loadBudgetsFromFile(loadedBudgets);
    budgetManager.setData(loadedBudgets);

    // ---- Income records (+ consistency check against transactions) ----
    std::vector<IncomeRecord> loadedIncome;
    LoadResult ir = fileManager.loadIncomeFromFile(loadedIncome);
    incomeManager.setData(loadedIncome);
    int corrections = incomeManager.synchronizeWithTransactions(transactionManager.getAll());

    ConsoleUI::printInfo("Loaded " + std::to_string(tr.loaded) + " transactions, "
                         + std::to_string(br.loaded) + " budgets, "
                         + std::to_string(ir.loaded) + " income records.");
    int skipped = tr.skipped + br.skipped + ir.skipped;
    if (skipped > 0) {
        ConsoleUI::printWarning(std::to_string(skipped)
                                + " corrupted or invalid line(s) were found in the data files and ignored.");
    }
    if (corrections > 0) {
        ConsoleUI::printWarning(std::to_string(corrections)
                                + " income record(s) were repaired to match the transactions.");
        saveIncome();
    }
    if (skipped > 0) {
        // Rewrite the files so the corrupted lines are removed permanently.
        saveTransactions();
        saveBudgets();
        saveIncome();
    }
}

void FinanceManager::saveTransactions() {
    if (!fileManager.saveTransactionsToFile(transactionManager.getAll(), transactionManager.getNextId())) {
        ConsoleUI::printError("Could not save transactions to file!");
    }
}

void FinanceManager::saveIncome() {
    if (!fileManager.saveIncomeToFile(incomeManager.getAll())) {
        ConsoleUI::printError("Could not save income records to file!");
    }
}

void FinanceManager::saveBudgets() {
    if (!fileManager.saveBudgetsToFile(budgetManager.getAll())) {
        ConsoleUI::printError("Could not save budgets to file!");
    }
}

// ===========================================================================
// Main loop
// ===========================================================================
void FinanceManager::run() {
    ConsoleUI::printHeader("SMARTBUDGET - Personal Finance & Budget Analyzer");
    loadAllData();

    while (true) {
        showMainMenu();
        int choice = readInt("Enter your choice: ", 1, 12);

        switch (choice) {
            case 1:  handleIncomeMenu(); break;
            case 2:  handleAddTransaction(); break;
            case 3:  handleViewAllTransactions(); break;
            case 4:  handleBudgetMenu(); break;
            case 5:  handleFinancialAnalysis(); break;
            case 6:  handleMonthlyReport(); break;
            case 7:  handleCompareMonths(); break;
            case 8:  handleSearch(); break;
            case 9:  handleSort(); break;
            case 10: handleDeleteTransaction(); break;
            case 11: handleTransactionHistory(); break;
            case 12:
                ConsoleUI::printSuccess("All data is saved. Thank you for using SmartBudget. Goodbye!");
                return;
        }
        // Sub-menus return here directly when "Back" is chosen; otherwise wait for Enter.
        if (choice != 1 && choice != 4) {
            ConsoleUI::pause();
        }
    }
}

void FinanceManager::showMainMenu() const {
    ConsoleUI::printHeader("SMARTBUDGET - MAIN MENU");
    std::cout << "  1.  Set Monthly Income\n"
              << "  2.  Add New Transaction\n"
              << "  3.  View All Transactions\n"
              << "  4.  Manage Monthly Budget\n"
              << "  5.  Financial Analysis\n"
              << "  6.  Generate Monthly Report\n"
              << "  7.  Compare Monthly Expenses\n"
              << "  8.  Search Transactions\n"
              << "  9.  Sort Transactions\n"
              << "  10. Delete Transaction\n"
              << "  11. View Transaction History\n"
              << "  12. Exit\n";
    ConsoleUI::printLine('=');
}

// Shows the numbered category list of a type and returns the chosen category.
std::string FinanceManager::chooseCategory(const std::string& type) const {
    const std::string* list = (type == TYPE_EXPENSE) ? EXPENSE_CATEGORIES : INCOME_CATEGORIES;
    int count = (type == TYPE_EXPENSE) ? EXPENSE_CATEGORY_COUNT : INCOME_CATEGORY_COUNT;

    std::cout << "\n" << type << " categories:\n";
    for (int i = 0; i < count; i++) {
        std::cout << "  " << (i + 1) << ". " << list[i] << "\n";
    }
    int choice = readInt("Choose a category (1-" + std::to_string(count) + "): ", 1, count);
    return list[choice - 1];
}

// All distinct category names of both types (used by search).
std::string FinanceManager::chooseAnyCategory() const {
    std::vector<std::string> names;
    for (int i = 0; i < EXPENSE_CATEGORY_COUNT; i++) {
        names.push_back(EXPENSE_CATEGORIES[i]);
    }
    for (int i = 0; i < INCOME_CATEGORY_COUNT; i++) {
        bool alreadyListed = false;
        for (const std::string& n : names) {
            if (n == INCOME_CATEGORIES[i]) {
                alreadyListed = true;  // "Other" exists in both lists
            }
        }
        if (!alreadyListed) {
            names.push_back(INCOME_CATEGORIES[i]);
        }
    }
    std::cout << "\nCategories:\n";
    for (size_t i = 0; i < names.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << names[i] << "\n";
    }
    int choice = readInt("Choose a category (1-" + std::to_string(names.size()) + "): ",
                         1, static_cast<int>(names.size()));
    return names[choice - 1];
}

// ===========================================================================
// 1. Income
// ===========================================================================
void FinanceManager::handleIncomeMenu() {
    while (true) {
        ConsoleUI::printHeader("MONTHLY INCOME");
        std::cout << "  1. Set / Update Monthly Salary\n"
                  << "  2. Add Additional Income (Freelance, Business, Investments, Other)\n"
                  << "  3. View Income Records & Total Monthly Income\n"
                  << "  4. Back to Main Menu\n";
        ConsoleUI::printLine('-');
        int choice = readInt("Enter your choice: ", 1, 4);
        if (choice == 4) {
            return;
        }
        if (choice == 1) {
            handleSetSalary();
        } else if (choice == 2) {
            handleAddExtraIncome();
        } else {
            handleViewIncome();
        }
        ConsoleUI::pause();
    }
}

void FinanceManager::handleSetSalary() {
    ConsoleUI::printHeader("SET / UPDATE MONTHLY SALARY");
    std::string date = readDate("Salary date (YYYY-MM-DD): ");
    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));

    int existing = incomeManager.findRecord(year, month);
    if (existing != -1) {
        const IncomeRecord& r = incomeManager.getAll()[existing];
        ConsoleUI::printInfo("A salary of " + ConsoleUI::formatMoney(r.amount) + " is already set for "
                             + makeYearMonth(year, month) + ".");
        if (!readYesNo("Do you want to update it? (Y/N): ")) {
            ConsoleUI::printInfo("Salary was not changed.");
            return;
        }
    }

    double amount = readAmount("Monthly salary amount (EGP): ");
    std::string description = readText("Description (e.g. November salary): ",
                                       InputValidator::MAX_DESCRIPTION_LENGTH);

    bool wasUpdate = false;
    std::string message;
    if (incomeManager.setMonthlyIncome(transactionManager, amount, date, description, wasUpdate, message)) {
        saveTransactions();
        saveIncome();
        ConsoleUI::printSuccess(message);
    } else {
        ConsoleUI::printError(message);
    }
}

void FinanceManager::handleAddExtraIncome() {
    ConsoleUI::printHeader("ADD ADDITIONAL INCOME");
    // Salary (index 0) is excluded here; it has its own option.
    std::cout << "Income sources:\n";
    for (int i = 1; i < INCOME_CATEGORY_COUNT; i++) {
        std::cout << "  " << i << ". " << INCOME_CATEGORIES[i] << "\n";
    }
    int choice = readInt("Choose a source (1-" + std::to_string(INCOME_CATEGORY_COUNT - 1) + "): ",
                         1, INCOME_CATEGORY_COUNT - 1);
    std::string category = INCOME_CATEGORIES[choice];
    double amount = readAmount("Amount (EGP): ");
    std::string description = readText("Description: ", InputValidator::MAX_DESCRIPTION_LENGTH);
    std::string date = readDate("Date (YYYY-MM-DD): ");

    std::string message;
    if (incomeManager.addIncome(transactionManager, category, amount, description, date, message) != -1) {
        saveTransactions();
        ConsoleUI::printSuccess(message);
    } else {
        ConsoleUI::printError(message);
    }
}

void FinanceManager::handleViewIncome() {
    ConsoleUI::printHeader("INCOME RECORDS");
    int year = 0;
    int month = 0;
    readYearMonth("Month to view (YYYY-MM): ", year, month);
    incomeManager.displayIncomeRecords(transactionManager.getAll(), year, month);
}

// ===========================================================================
// 2. Add transaction
// ===========================================================================
void FinanceManager::handleAddTransaction() {
    ConsoleUI::printHeader("ADD NEW TRANSACTION");
    std::cout << "  1. Expense\n  2. Income\n";
    int typeChoice = readInt("Transaction type (1-2): ", 1, 2);
    std::string type = (typeChoice == 1) ? TYPE_EXPENSE : TYPE_INCOME;

    std::string category = chooseCategory(type);
    std::string date = readDate("Date (YYYY-MM-DD): ");

    // Salary rule: only one salary per month (managed by IncomeManager).
    if (type == TYPE_INCOME && category == SALARY_CATEGORY) {
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        if (incomeManager.findRecord(year, month) != -1) {
            ConsoleUI::printError("A salary already exists for " + makeYearMonth(year, month)
                                  + ". Use option 1 (Set Monthly Income) to update it.");
            return;
        }
    }

    double amount = readAmount("Amount (EGP): ");
    std::string description = readText("Description: ", InputValidator::MAX_DESCRIPTION_LENGTH);

    std::string message;
    if (type == TYPE_INCOME && category == SALARY_CATEGORY) {
        bool wasUpdate = false;
        if (incomeManager.setMonthlyIncome(transactionManager, amount, date, description, wasUpdate, message)) {
            saveTransactions();
            saveIncome();
            ConsoleUI::printSuccess(message);
        } else {
            ConsoleUI::printError(message);
        }
        return;
    }

    int id = transactionManager.addTransaction(type, category, amount, description, date, message);
    if (id == -1) {
        ConsoleUI::printError(message);
        return;
    }
    saveTransactions();
    ConsoleUI::printSuccess(type + " of " + ConsoleUI::formatMoney(InputValidator::roundToCents(amount))
                            + " added with Transaction ID " + std::to_string(id) + ".");

    // Immediate feedback when an expense pushes a budget near/over its limit.
    if (type == TYPE_EXPENSE) {
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        BudgetStatus status = budgetManager.checkBudgetLimit(transactionManager.getAll(), year, month, category);
        double remaining = budgetManager.calculateRemainingBudget(transactionManager.getAll(), year, month, category);
        if (status == BudgetStatus::Exceeded) {
            ConsoleUI::printWarning(category + " budget for " + makeYearMonth(year, month)
                                    + " is EXCEEDED by " + ConsoleUI::formatMoney(-remaining) + ".");
        } else if (status == BudgetStatus::NearLimit) {
            ConsoleUI::printWarning(category + " budget for " + makeYearMonth(year, month)
                                    + " is near its limit. Remaining: " + ConsoleUI::formatMoney(remaining) + ".");
        }
    }
}

// ===========================================================================
// 3. View all
// ===========================================================================
void FinanceManager::handleViewAllTransactions() {
    ConsoleUI::printHeader("ALL TRANSACTIONS");
    if (transactionManager.isEmpty()) {
        ConsoleUI::printInfo("Transaction history is empty. Add a transaction first (option 2).");
        return;
    }
    TransactionManager::displayTransactions(transactionManager.getAll());
}

// ===========================================================================
// 4. Budgets
// ===========================================================================
void FinanceManager::handleBudgetMenu() {
    while (true) {
        ConsoleUI::printHeader("MANAGE MONTHLY BUDGET");
        std::cout << "  1. Set Category Budget\n"
                  << "  2. Update Category Budget\n"
                  << "  3. View Budget Status for a Month\n"
                  << "  4. Back to Main Menu\n";
        ConsoleUI::printLine('-');
        int choice = readInt("Enter your choice: ", 1, 4);
        if (choice == 4) {
            return;
        }
        if (choice == 1) {
            handleSetBudget();
        } else if (choice == 2) {
            handleUpdateBudget();
        } else {
            handleViewBudgets();
        }
        ConsoleUI::pause();
    }
}

void FinanceManager::handleSetBudget() {
    ConsoleUI::printHeader("SET CATEGORY BUDGET");
    int year = 0;
    int month = 0;
    readYearMonth("Budget month (YYYY-MM): ", year, month);
    std::string category = chooseCategory(TYPE_EXPENSE);

    if (budgetManager.findBudget(year, month, category) != -1) {
        ConsoleUI::printInfo("A " + category + " budget of "
                             + ConsoleUI::formatMoney(budgetManager.getBudgetAmount(year, month, category))
                             + " already exists for " + makeYearMonth(year, month) + ".");
        if (!readYesNo("Do you want to update it instead? (Y/N): ")) {
            return;
        }
        double newAmount = readAmount("New budget amount (EGP): ");
        std::string message;
        if (budgetManager.updateCategoryBudget(year, month, category, newAmount, message)) {
            saveBudgets();
            ConsoleUI::printSuccess(message);
        } else {
            ConsoleUI::printError(message);
        }
        return;
    }

    double amount = readAmount("Budget amount (EGP): ");
    std::string message;
    if (budgetManager.setCategoryBudget(year, month, category, amount, message)) {
        saveBudgets();
        ConsoleUI::printSuccess(message);
    } else {
        ConsoleUI::printError(message);
    }
}

void FinanceManager::handleUpdateBudget() {
    ConsoleUI::printHeader("UPDATE CATEGORY BUDGET");
    int year = 0;
    int month = 0;
    readYearMonth("Budget month (YYYY-MM): ", year, month);
    if (!budgetManager.hasBudgetsForMonth(year, month)) {
        ConsoleUI::printError("No budgets exist for " + makeYearMonth(year, month) + ". Set one first.");
        return;
    }
    std::string category = chooseCategory(TYPE_EXPENSE);
    if (budgetManager.findBudget(year, month, category) == -1) {
        ConsoleUI::printError("No " + category + " budget exists for " + makeYearMonth(year, month) + ".");
        return;
    }
    ConsoleUI::printInfo("Current budget: "
                         + ConsoleUI::formatMoney(budgetManager.getBudgetAmount(year, month, category)));
    double amount = readAmount("New budget amount (EGP): ");
    std::string message;
    if (budgetManager.updateCategoryBudget(year, month, category, amount, message)) {
        saveBudgets();
        ConsoleUI::printSuccess(message);
    } else {
        ConsoleUI::printError(message);
    }
}

void FinanceManager::handleViewBudgets() {
    ConsoleUI::printHeader("BUDGET STATUS");
    int year = 0;
    int month = 0;
    readYearMonth("Month (YYYY-MM): ", year, month);
    budgetManager.displayBudgets(transactionManager.getAll(), year, month);
}

// ===========================================================================
// 5-7. Analysis, report, comparison
// ===========================================================================
void FinanceManager::handleFinancialAnalysis() {
    ConsoleUI::printHeader("FINANCIAL ANALYSIS");
    int year = 0;
    int month = 0;
    std::string yearMonth = readYearMonth("Month to analyze (YYYY-MM): ", year, month);
    Analysis::analyzeFinances(transactionManager.getAll(), yearMonth);
}

void FinanceManager::handleMonthlyReport() {
    ConsoleUI::printHeader("GENERATE MONTHLY REPORT");
    int year = 0;
    int month = 0;
    std::string yearMonth = readYearMonth("Report month (YYYY-MM): ", year, month);
    if (Analysis::countTransactions(transactionManager.getAll(), yearMonth) == 0
        && !budgetManager.hasBudgetsForMonth(year, month)) {
        ConsoleUI::printInfo("No transactions or budgets exist for " + yearMonth + ". Nothing to report.");
        return;
    }

    std::string report = reportGenerator.generateMonthlyReport(transactionManager.getAll(),
                                                               budgetManager, year, month);
    reportGenerator.displayReport(report);

    if (readYesNo("\nExport this report to a text file? (Y/N): ")) {
        std::string path;
        if (reportGenerator.exportReportToFile(report, fileManager.getReportsDirectory(), year, month, path)) {
            ConsoleUI::printSuccess("Report saved to " + path);
        } else {
            ConsoleUI::printError("Could not write the report file.");
        }
    }
}

void FinanceManager::handleCompareMonths() {
    ConsoleUI::printHeader("COMPARE MONTHLY EXPENSES");
    int year1 = 0, month1 = 0, year2 = 0, month2 = 0;
    std::string first = readYearMonth("First month (YYYY-MM): ", year1, month1);
    std::string second = readYearMonth("Second month (YYYY-MM): ", year2, month2);
    while (second == first) {
        ConsoleUI::printError("Please choose two DIFFERENT months.");
        second = readYearMonth("Second month (YYYY-MM): ", year2, month2);
    }
    std::cout << "\n";
    Analysis::compareMonthlyExpenses(transactionManager.getAll(), first, second);
}

// ===========================================================================
// 8. Search
// ===========================================================================
void FinanceManager::handleSearch() {
    ConsoleUI::printHeader("SEARCH TRANSACTIONS");
    if (transactionManager.isEmpty()) {
        ConsoleUI::printInfo("Transaction history is empty. Nothing to search.");
        return;
    }
    std::cout << "  1. By Transaction ID\n"
              << "  2. By Category\n"
              << "  3. By Type (Income / Expense)\n"
              << "  4. By Amount (exact or range)\n"
              << "  5. By Date (exact day)\n"
              << "  6. By Month (YYYY-MM)\n"
              << "  7. Back\n";
    int choice = readInt("Search by: ", 1, 7);
    std::vector<Transaction> results;

    switch (choice) {
        case 1: {
            int id = readInt("Transaction ID: ", 1, INT_MAX);
            int index = transactionManager.searchByID(id);
            if (index == -1) {
                ConsoleUI::printError("Transaction with ID " + std::to_string(id) + " was not found.");
                return;
            }
            results.push_back(transactionManager.getAt(index));
            break;
        }
        case 2:
            results = transactionManager.searchByCategory(chooseAnyCategory());
            break;
        case 3: {
            std::cout << "  1. Income\n  2. Expense\n";
            int t = readInt("Type (1-2): ", 1, 2);
            results = transactionManager.searchByType(t == 1 ? TYPE_INCOME : TYPE_EXPENSE);
            break;
        }
        case 4: {
            std::cout << "  1. Exact amount\n  2. Amount range (min - max)\n";
            int mode = readInt("Choice (1-2): ", 1, 2);
            if (mode == 1) {
                double amount = readAmount("Amount (EGP): ");
                results = transactionManager.searchByAmount(amount, amount);
            } else {
                double minAmount = readAmount("Minimum amount (EGP): ");
                double maxAmount = readAmount("Maximum amount (EGP): ");
                while (maxAmount < minAmount) {
                    ConsoleUI::printError("Maximum must be greater than or equal to minimum.");
                    maxAmount = readAmount("Maximum amount (EGP): ");
                }
                results = transactionManager.searchByAmount(minAmount, maxAmount);
            }
            break;
        }
        case 5:
            results = transactionManager.searchByDate(readDate("Date (YYYY-MM-DD): "));
            break;
        case 6: {
            int year = 0;
            int month = 0;
            results = transactionManager.searchByMonth(readYearMonth("Month (YYYY-MM): ", year, month));
            break;
        }
        default:
            return;
    }

    std::cout << "\n";
    if (results.empty()) {
        ConsoleUI::printInfo("No matching transactions found.");
        return;
    }
    ConsoleUI::printSuccess(std::to_string(results.size()) + " matching transaction(s) found:");
    TransactionManager::displayTransactions(results);
}

// ===========================================================================
// 9. Sort (sorts a COPY; the stored order by ID is not changed)
// ===========================================================================
void FinanceManager::handleSort() {
    ConsoleUI::printHeader("SORT TRANSACTIONS");
    if (transactionManager.isEmpty()) {
        ConsoleUI::printInfo("Transaction history is empty. Nothing to sort.");
        return;
    }
    std::cout << "  1. Amount (Ascending)   - Selection Sort\n"
              << "  2. Amount (Descending)  - Selection Sort\n"
              << "  3. Date (Oldest first)  - Insertion Sort\n"
              << "  4. Category (A-Z)       - Selection Sort\n"
              << "  5. Back\n";
    int choice = readInt("Sort by: ", 1, 5);
    if (choice == 5) {
        return;
    }

    std::vector<Transaction> sorted = transactionManager.getAll();  // copy
    switch (choice) {
        case 1: Sorting::sortByAmountAscending(sorted); break;
        case 2: Sorting::sortByAmountDescending(sorted); break;
        case 3: Sorting::sortByDate(sorted); break;
        case 4: Sorting::sortByCategory(sorted); break;
    }
    std::cout << "\n";
    TransactionManager::displayTransactions(sorted);
}

// ===========================================================================
// 10. Delete
// ===========================================================================
void FinanceManager::handleDeleteTransaction() {
    ConsoleUI::printHeader("DELETE TRANSACTION");
    if (transactionManager.isEmpty()) {
        ConsoleUI::printInfo("Transaction history is empty. Nothing to delete.");
        return;
    }
    int id = readInt("Enter the Transaction ID to delete: ", 1, INT_MAX);
    int index = transactionManager.searchByID(id);
    if (index == -1) {
        ConsoleUI::printError("Transaction with ID " + std::to_string(id) + " does not exist.");
        return;
    }

    const Transaction& t = transactionManager.getAt(index);
    std::vector<Transaction> preview;
    preview.push_back(t);
    TransactionManager::displayTransactions(preview);

    bool isSalary = (t.type == TYPE_INCOME && t.category == SALARY_CATEGORY);
    if (isSalary) {
        ConsoleUI::printInfo("This is the monthly salary for " + getYearMonth(t)
                             + ". Its income record will also be removed.");
    }
    if (!readYesNo("Are you sure you want to delete this transaction? (Y/N): ")) {
        ConsoleUI::printInfo("Deletion cancelled.");
        return;
    }

    if (transactionManager.deleteTransaction(id)) {
        saveTransactions();
        if (incomeManager.removeByTransactionId(id)) {
            saveIncome();
        }
        ConsoleUI::printSuccess("Transaction " + std::to_string(id) + " deleted. All totals are updated.");
    } else {
        ConsoleUI::printError("Deletion failed.");
    }
}

// ===========================================================================
// 11. History
// ===========================================================================
void FinanceManager::handleTransactionHistory() {
    ConsoleUI::printHeader("TRANSACTION HISTORY");
    if (transactionManager.isEmpty()) {
        ConsoleUI::printInfo("Transaction history is empty.");
        return;
    }
    int year = 0;
    int month = 0;
    std::string yearMonth = readYearMonth("Month (YYYY-MM): ", year, month);
    std::cout << "\n";
    transactionManager.displayHistory(yearMonth);
}
