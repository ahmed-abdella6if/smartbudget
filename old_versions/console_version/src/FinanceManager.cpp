// =====================================================================
// FinanceManager.cpp  -  connects all modules and shows the menus
// =====================================================================
#include "FinanceManager.h"
#include "Analysis.h"
#include "UI.h"

#include <iostream>
#include <iomanip>
#include <utility>   // std::swap

// Saves both files. Called after every change, so nothing is ever lost.
void FinanceManager::save() {
    files.saveTransactionsToFile(transactions.getAll(), transactions.getNextId());
    files.saveBudgetsToFile(budgets.getAll());
}

// Shows a numbered list and returns the chosen item.
std::string FinanceManager::chooseCategory(const std::vector<std::string>& list) const {
    for (int i = 0; i < (int)list.size(); i++) {
        std::cout << "    " << UI::CYAN << i + 1 << UI::RESET << ". " << list[i] << "\n";
    }
    int choice = UI::readInt("  Choose (1-" + std::to_string(list.size()) + "): ", 1, (int)list.size());
    return list[choice - 1];
}

// Summary box of the most recent month, shown above the main menu.
void FinanceManager::showDashboard() const {
    std::string month = "";
    for (const Transaction& t : transactions.getAll()) {
        if (t.date.substr(0, 7) > month) month = t.date.substr(0, 7);   // latest month
    }
    if (month == "") {
        UI::info("Welcome! Start with option 1 or 2 to add your first transaction.");
        return;
    }

    double income = Analysis::calculateTotalIncome(transactions.getAll(), month);
    double expenses = Analysis::calculateTotalExpenses(transactions.getAll(), month);
    double balance = income - expenses;

    std::cout << "  " << UI::BOLD << "Month " << month << UI::RESET
              << "   Income " << UI::GREEN << UI::money(income) << UI::RESET
              << "   Expenses " << UI::RED << UI::money(expenses) << UI::RESET << "\n"
              << "  Balance " << (balance < 0 ? UI::RED : UI::GREEN) << UI::money(balance) << UI::RESET;
    if (income > 0) {
        std::cout << "   Savings rate " << UI::percent(Analysis::calculateSavingsRate(income, expenses));
    }
    std::cout << "\n";

    for (const Budget& b : budgets.getAll()) {
        if (b.month != month) continue;
        std::string status = budgets.checkBudgetLimit(transactions.getAll(), month, b.category);
        if (status == "Exceeded") UI::warning(b.category + " budget exceeded!");
        else if (status == "Near Limit") UI::warning(b.category + " budget is almost used up.");
    }
}

void FinanceManager::run() {
    UI::enableColors();
    files.createDataFolder();

    std::vector<Transaction> loadedTransactions;
    std::vector<Budget> loadedBudgets;
    int nextId = 1;
    int badLines = files.loadTransactionsFromFile(loadedTransactions, nextId);
    badLines += files.loadBudgetsFromFile(loadedBudgets);
    transactions.setData(loadedTransactions, nextId);
    budgets.setData(loadedBudgets);
    save();   // creates missing files and removes damaged lines from the files
    if (badLines > 0) {
        UI::warning(std::to_string(badLines) + " damaged line(s) in the data files were skipped.");
        UI::pause();
    }

    while (true) {
        UI::clearScreen();
        UI::title("SMARTBUDGET  -  Personal Finance & Budget Analyzer");
        showDashboard();
        UI::line();
        std::cout << "   [1] Set Monthly Income          [7]  Compare Monthly Expenses\n"
                  << "   [2] Add New Transaction         [8]  Search Transactions\n"
                  << "   [3] View All Transactions       [9]  Sort Transactions\n"
                  << "   [4] Manage Monthly Budget       [10] Delete Transaction\n"
                  << "   [5] Financial Analysis          [11] View Transaction History\n"
                  << "   [6] Generate Monthly Report     [12] Exit\n";
        UI::line();

        int choice = UI::readInt("  Enter your choice: ", 1, 12);
        std::cout << "\n";
        switch (choice) {
            case 1:  incomeMenu(); break;
            case 2:  addTransaction(); break;
            case 3:  viewAllTransactions(); break;
            case 4:  budgetMenu(); break;
            case 5:  financialAnalysis(); break;
            case 6:  monthlyReport(); break;
            case 7:  compareMonths(); break;
            case 8:  searchTransactions(); break;
            case 9:  sortTransactions(); break;
            case 10: deleteTransaction(); break;
            case 11: transactionHistory(); break;
            case 12:
                UI::success("Your data is saved. Goodbye!");
                return;
        }
        UI::pause();
    }
}

// ---------------------------------------------------------------- 1
void FinanceManager::incomeMenu() {
    UI::title("MONTHLY INCOME");
    std::cout << "    1. Set monthly salary\n"
              << "    2. Add other income (Freelance, Business, ...)\n"
              << "    3. View income of a month\n";
    int choice = UI::readInt("  Choose (1-3): ", 1, 3);

    if (choice == 1) {
        std::string month = UI::readMonth("  Month (YYYY-MM): ");
        int index = transactions.findSalary(month);
        if (index != -1) {
            UI::info("Salary for " + month + " is already " + UI::money(transactions.getAll()[index].amount) + ".");
            if (!UI::readYesNo("  Update it? (Y/N): ")) return;
        }
        double amount = UI::readAmount("  Salary amount (EGP): ");
        bool updated = transactions.setMonthlyIncome(month, amount);
        save();
        UI::success(std::string(updated ? "Salary updated" : "Salary set") + " for " + month + ": " + UI::money(amount));
    } else if (choice == 2) {
        std::vector<std::string> sources = {"Freelance", "Business", "Investments", "Other"};
        std::string category = chooseCategory(sources);
        double amount = UI::readAmount("  Amount (EGP): ");
        std::string description = UI::readText("  Description: ");
        std::string date = UI::readDate("  Date (YYYY-MM-DD): ");
        int id = transactions.addTransaction("Income", category, amount, description, date);
        save();
        UI::success(category + " income added (ID " + std::to_string(id) + ").");
    } else {
        std::string month = UI::readMonth("  Month (YYYY-MM): ");
        std::vector<Transaction> income;
        for (const Transaction& t : transactions.searchByMonth(month)) {
            if (t.type == "Income") income.push_back(t);
        }
        TransactionManager::displayTransactions(income);
        std::cout << "\n  Total monthly income: " << UI::GREEN << UI::BOLD
                  << UI::money(Analysis::calculateTotalIncome(transactions.getAll(), month)) << UI::RESET << "\n";
    }
}

// ---------------------------------------------------------------- 2
void FinanceManager::addTransaction() {
    UI::title("ADD NEW TRANSACTION");
    std::cout << "    1. Expense\n    2. Income\n";
    std::string type = (UI::readInt("  Type (1-2): ", 1, 2) == 1) ? "Expense" : "Income";

    std::cout << "\n  Category:\n";
    std::string category = chooseCategory(type == "Expense" ? EXPENSE_CATEGORIES : INCOME_CATEGORIES);
    std::string date = UI::readDate("  Date (YYYY-MM-DD): ");

    // only one salary per month
    if (category == "Salary" && transactions.findSalary(date.substr(0, 7)) != -1) {
        UI::error("This month already has a salary. Use option 1 to change it.");
        return;
    }

    double amount = UI::readAmount("  Amount (EGP): ");
    std::string description = UI::readText("  Description: ");

    int id = transactions.addTransaction(type, category, amount, description, date);
    save();
    UI::success(type + " of " + UI::money(amount) + " added (ID " + std::to_string(id) + ").");

    if (type == "Expense") {
        std::string month = date.substr(0, 7);
        std::string status = budgets.checkBudgetLimit(transactions.getAll(), month, category);
        if (status == "Exceeded") {
            UI::warning("You exceeded your " + category + " budget for " + month + "!");
        } else if (status == "Near Limit") {
            UI::warning("Your " + category + " budget is almost used up. Left: "
                        + UI::money(budgets.calculateRemainingBudget(transactions.getAll(), month, category)));
        }
    }
}

// ---------------------------------------------------------------- 3
void FinanceManager::viewAllTransactions() {
    UI::title("ALL TRANSACTIONS");
    TransactionManager::displayTransactions(transactions.getAll());
}

// ---------------------------------------------------------------- 4
void FinanceManager::budgetMenu() {
    UI::title("MONTHLY BUDGET");
    std::cout << "    1. Set a category budget\n"
              << "    2. Update a category budget\n"
              << "    3. View budget status\n";
    int choice = UI::readInt("  Choose (1-3): ", 1, 3);
    std::string month = UI::readMonth("  Month (YYYY-MM): ");

    if (choice == 3) {
        std::cout << "\n";
        budgets.displayBudgets(transactions.getAll(), month);
        return;
    }

    std::cout << "\n  Category:\n";
    std::string category = chooseCategory(EXPENSE_CATEGORIES);
    bool exists = budgets.findBudget(month, category) != -1;

    if (choice == 1 && exists) {
        UI::error("A budget already exists (" + UI::money(budgets.getBudget(month, category)) + "). Use option 2 to update it.");
        return;
    }
    if (choice == 2 && !exists) {
        UI::error("There is no " + category + " budget for " + month + ". Use option 1 first.");
        return;
    }

    double amount = UI::readAmount("  Budget amount (EGP): ");
    if (choice == 1) budgets.setCategoryBudget(month, category, amount);
    else budgets.updateCategoryBudget(month, category, amount);
    save();
    UI::success(category + " budget for " + month + " is now " + UI::money(amount) + ".");
}

// ---------------------------------------------------------------- 5
void FinanceManager::financialAnalysis() {
    UI::title("FINANCIAL ANALYSIS");
    std::string month = UI::readMonth("  Month (YYYY-MM): ");
    std::cout << "\n";
    Analysis::analyzeFinances(transactions.getAll(), month);
}

// ---------------------------------------------------------------- 6
void FinanceManager::monthlyReport() {
    UI::title("MONTHLY REPORT");
    std::string month = UI::readMonth("  Month (YYYY-MM): ");
    if (transactions.searchByMonth(month).empty()) {
        UI::info("No transactions in " + month + ".");
        return;
    }
    std::string report = files.generateMonthlyReport(transactions.getAll(), budgets, month);
    std::cout << "\n" << report << "\n";

    if (UI::readYesNo("  Save this report to a file? (Y/N): ")) {
        std::string fileName;
        if (files.exportReportToFile(report, month, fileName)) UI::success("Saved to " + fileName);
        else UI::error("Could not save the report.");
    }
}

// ---------------------------------------------------------------- 7
void FinanceManager::compareMonths() {
    UI::title("COMPARE MONTHLY EXPENSES");
    std::string first = UI::readMonth("  First month (YYYY-MM): ");
    std::string second = UI::readMonth("  Second month (YYYY-MM): ");
    if (first == second) {
        UI::error("Please choose two different months.");
        return;
    }
    if (first > second) std::swap(first, second);   // the earlier month is the "previous" one
    std::cout << "\n";
    Analysis::compareMonthlyExpenses(transactions.getAll(), first, second);
}

// ---------------------------------------------------------------- 8
void FinanceManager::searchTransactions() {
    UI::title("SEARCH TRANSACTIONS");
    std::cout << "    1. By ID\n    2. By category\n    3. By type\n    4. By amount\n    5. By date\n";
    int choice = UI::readInt("  Search by (1-5): ", 1, 5);
    std::vector<Transaction> result;

    if (choice == 1) {
        int index = transactions.searchByID(UI::readInt("  Transaction ID: ", 1, 1000000));
        if (index != -1) result.push_back(transactions.getAll()[index]);
    } else if (choice == 2) {
        std::cout << "    1. Expense categories\n    2. Income categories\n";
        bool expense = UI::readInt("  Choose (1-2): ", 1, 2) == 1;
        std::string category = chooseCategory(expense ? EXPENSE_CATEGORIES : INCOME_CATEGORIES);
        for (const Transaction& t : transactions.searchByCategory(category)) {
            if (t.type == (expense ? "Expense" : "Income")) result.push_back(t);   // "Other" is in both lists
        }
    } else if (choice == 3) {
        std::cout << "    1. Expense\n    2. Income\n";
        result = transactions.searchByType(UI::readInt("  Type (1-2): ", 1, 2) == 1 ? "Expense" : "Income");
    } else if (choice == 4) {
        double min = UI::readAmount("  Minimum amount: ");
        double max = UI::readAmount("  Maximum amount: ");
        if (max < min) std::swap(min, max);
        result = transactions.searchByAmount(min, max);
    } else {
        result = transactions.searchByDate(UI::readDate("  Date (YYYY-MM-DD): "));
    }

    std::cout << "\n";
    TransactionManager::displayTransactions(result);
}

// ---------------------------------------------------------------- 9
void FinanceManager::sortTransactions() {
    UI::title("SORT TRANSACTIONS");
    std::cout << "    1. Amount (low to high)\n    2. Amount (high to low)\n"
              << "    3. Date (old to new)\n    4. Category (A to Z)\n";
    int choice = UI::readInt("  Sort by (1-4): ", 1, 4);

    std::vector<Transaction> copy = transactions.getAll();   // sort a copy, the saved order stays by ID
    Analysis::sortTransactions(copy, choice);
    std::cout << "\n";
    TransactionManager::displayTransactions(copy);
}

// ---------------------------------------------------------------- 10
void FinanceManager::deleteTransaction() {
    UI::title("DELETE TRANSACTION");
    if (transactions.getAll().empty()) {
        UI::info("There are no transactions to delete.");
        return;
    }
    int id = UI::readInt("  Transaction ID to delete: ", 1, 1000000);
    int index = transactions.searchByID(id);
    if (index == -1) {
        UI::error("Transaction " + std::to_string(id) + " does not exist.");
        return;
    }

    std::vector<Transaction> one = {transactions.getAll()[index]};
    TransactionManager::displayTransactions(one);
    if (UI::readYesNo("  Delete this transaction? (Y/N): ")) {
        transactions.deleteTransaction(id);
        save();
        UI::success("Transaction " + std::to_string(id) + " deleted.");
    } else {
        UI::info("Nothing was deleted.");
    }
}

// ---------------------------------------------------------------- 11
void FinanceManager::transactionHistory() {
    UI::title("TRANSACTION HISTORY");
    std::string month = UI::readMonth("  Month (YYYY-MM): ");
    std::cout << "\n";
    transactions.displayHistory(month);
}
