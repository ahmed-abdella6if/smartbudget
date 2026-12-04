// ============================================================================
// Analysis.cpp                (Student 3 - Financial Analysis)
// ============================================================================
#include "Analysis.h"
#include "ConsoleUI.h"
#include "InputValidator.h"

#include <iostream>
#include <iomanip>

namespace {
    // Sums all transactions of one type in one month.
    double sumByTypeAndMonth(const std::vector<Transaction>& transactions,
                             const std::string& type, const std::string& yearMonth) {
        double total = 0.0;
        for (const Transaction& t : transactions) {
            if (t.type == type && isInMonth(t, yearMonth)) {
                total += t.amount;
            }
        }
        return InputValidator::roundToCents(total);
    }

    void printRow(const std::string& label, const std::string& value) {
        std::cout << "  " << std::left << std::setw(34) << label << value << "\n";
    }
}

namespace Analysis {

    double calculateTotalIncome(const std::vector<Transaction>& transactions, const std::string& yearMonth) {
        return sumByTypeAndMonth(transactions, TYPE_INCOME, yearMonth);
    }

    double calculateTotalExpenses(const std::vector<Transaction>& transactions, const std::string& yearMonth) {
        return sumByTypeAndMonth(transactions, TYPE_EXPENSE, yearMonth);
    }

    double calculateBalance(const std::vector<Transaction>& transactions, const std::string& yearMonth) {
        return InputValidator::roundToCents(calculateTotalIncome(transactions, yearMonth)
                                            - calculateTotalExpenses(transactions, yearMonth));
    }

    double calculateSavings(const std::vector<Transaction>& transactions, const std::string& yearMonth) {
        double balance = calculateBalance(transactions, yearMonth);
        return balance > 0.0 ? balance : 0.0;  // a deficit means nothing was saved
    }

    bool calculateSavingsRate(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                              double& rate) {
        rate = 0.0;
        double income = calculateTotalIncome(transactions, yearMonth);
        if (income <= 0.0) {
            return false;  // division by zero guard
        }
        rate = (calculateBalance(transactions, yearMonth) / income) * 100.0;
        return true;
    }

    int countTransactions(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                          const std::string& type) {
        int count = 0;
        for (const Transaction& t : transactions) {
            if (isInMonth(t, yearMonth) && (type.empty() || t.type == type)) {
                count++;
            }
        }
        return count;
    }

    // -----------------------------------------------------------------------
    // Category breakdown in ONE pass: an array of 9 totals (one per category).
    // For each expense of the month we find its category index and add the
    // amount there. Then every percentage = total / allExpenses * 100.
    // Time complexity: O(n * 9) = O(n)
    // -----------------------------------------------------------------------
    std::vector<CategoryAmount> calculateCategoryBreakdown(const std::vector<Transaction>& transactions,
                                                           const std::string& yearMonth) {
        double totals[EXPENSE_CATEGORY_COUNT] = {0.0};
        double allExpenses = 0.0;

        for (const Transaction& t : transactions) {
            if (t.type != TYPE_EXPENSE || !isInMonth(t, yearMonth)) {
                continue;
            }
            int index = getExpenseCategoryIndex(t.category);
            if (index != -1) {
                totals[index] += t.amount;
                allExpenses += t.amount;
            }
        }

        std::vector<CategoryAmount> result;
        for (int i = 0; i < EXPENSE_CATEGORY_COUNT; i++) {
            CategoryAmount item;
            item.category = EXPENSE_CATEGORIES[i];
            item.amount = InputValidator::roundToCents(totals[i]);
            item.percentage = (allExpenses > 0.0) ? (totals[i] / allExpenses) * 100.0 : 0.0;
            result.push_back(item);
        }
        return result;
    }

    // Maximum search: start with "nothing found" and keep the biggest amount.
    bool findHighestSpendingCategory(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                     std::string& category, double& amount) {
        std::vector<CategoryAmount> breakdown = calculateCategoryBreakdown(transactions, yearMonth);
        int bestIndex = -1;
        for (int i = 0; i < static_cast<int>(breakdown.size()); i++) {
            if (breakdown[i].amount > 0.0
                && (bestIndex == -1 || breakdown[i].amount > breakdown[bestIndex].amount)) {
                bestIndex = i;
            }
        }
        if (bestIndex == -1) {
            return false;  // no expenses in this month
        }
        category = breakdown[bestIndex].category;
        amount = breakdown[bestIndex].amount;
        return true;
    }

    // Minimum search: only categories that actually have spending are compared,
    // otherwise the answer would always be a category with 0 EGP.
    bool findLowestSpendingCategory(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                    std::string& category, double& amount) {
        std::vector<CategoryAmount> breakdown = calculateCategoryBreakdown(transactions, yearMonth);
        int bestIndex = -1;
        for (int i = 0; i < static_cast<int>(breakdown.size()); i++) {
            if (breakdown[i].amount > 0.0
                && (bestIndex == -1 || breakdown[i].amount < breakdown[bestIndex].amount)) {
                bestIndex = i;
            }
        }
        if (bestIndex == -1) {
            return false;
        }
        category = breakdown[bestIndex].category;
        amount = breakdown[bestIndex].amount;
        return true;
    }

    bool calculateAverageExpense(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                 double& average) {
        int count = countTransactions(transactions, yearMonth, TYPE_EXPENSE);
        average = 0.0;
        if (count == 0) {
            return false;  // division by zero guard
        }
        average = calculateTotalExpenses(transactions, yearMonth) / count;
        return true;
    }

    bool calculateAverageIncome(const std::vector<Transaction>& transactions, const std::string& yearMonth,
                                double& average) {
        int count = countTransactions(transactions, yearMonth, TYPE_INCOME);
        average = 0.0;
        if (count == 0) {
            return false;
        }
        average = calculateTotalIncome(transactions, yearMonth) / count;
        return true;
    }

    double calculateExpenseDifference(double previousExpenses, double currentExpenses) {
        return InputValidator::roundToCents(currentExpenses - previousExpenses);
    }

    bool calculateExpenseChangePercentage(double previousExpenses, double currentExpenses, double& percent) {
        percent = 0.0;
        if (previousExpenses <= 0.0) {
            return false;  // cannot divide by zero
        }
        percent = (calculateExpenseDifference(previousExpenses, currentExpenses) / previousExpenses) * 100.0;
        return true;
    }

    void analyzeFinances(const std::vector<Transaction>& transactions, const std::string& yearMonth) {
        int total = countTransactions(transactions, yearMonth);
        if (total == 0) {
            ConsoleUI::printInfo("No transactions recorded for " + yearMonth + ". Nothing to analyze.");
            return;
        }

        double income = calculateTotalIncome(transactions, yearMonth);
        double expenses = calculateTotalExpenses(transactions, yearMonth);
        double balance = calculateBalance(transactions, yearMonth);
        double savings = calculateSavings(transactions, yearMonth);

        std::cout << "Financial analysis for " << yearMonth << "\n";
        ConsoleUI::printLine('-');
        printRow("Total income:", ConsoleUI::formatMoney(income));
        printRow("Total expenses:", ConsoleUI::formatMoney(expenses));
        printRow("Remaining balance:", ConsoleUI::formatMoney(balance));
        printRow("Savings:", ConsoleUI::formatMoney(savings));

        double rate = 0.0;
        if (calculateSavingsRate(transactions, yearMonth, rate)) {
            printRow("Savings rate:", ConsoleUI::formatPercent(rate));
        } else {
            printRow("Savings rate:", "N/A (no income recorded)");
        }

        printRow("Number of transactions:", std::to_string(total) + "  (income "
                 + std::to_string(countTransactions(transactions, yearMonth, TYPE_INCOME)) + ", expenses "
                 + std::to_string(countTransactions(transactions, yearMonth, TYPE_EXPENSE)) + ")");

        double average = 0.0;
        printRow("Average expense transaction:",
                 calculateAverageExpense(transactions, yearMonth, average) ? ConsoleUI::formatMoney(average) : "N/A");
        printRow("Average income transaction:",
                 calculateAverageIncome(transactions, yearMonth, average) ? ConsoleUI::formatMoney(average) : "N/A");

        std::string category;
        double amount = 0.0;
        if (findHighestSpendingCategory(transactions, yearMonth, category, amount)) {
            printRow("Highest spending category:", category + " - " + ConsoleUI::formatMoney(amount));
            findLowestSpendingCategory(transactions, yearMonth, category, amount);
            printRow("Lowest spending category:", category + " - " + ConsoleUI::formatMoney(amount));
        } else {
            printRow("Highest spending category:", "N/A (no expenses)");
            printRow("Lowest spending category:", "N/A (no expenses)");
        }

        // ---- Category percentages ----
        if (expenses > 0.0) {
            std::cout << "\nExpense distribution by category:\n";
            std::vector<CategoryAmount> breakdown = calculateCategoryBreakdown(transactions, yearMonth);
            for (const CategoryAmount& item : breakdown) {
                if (item.amount <= 0.0) {
                    continue;
                }
                // Simple text bar: one '#' for every 2.5% (40 characters = 100%)
                int barLength = static_cast<int>(item.percentage / 2.5 + 0.5);
                std::cout << "  " << std::left << std::setw(16) << item.category
                          << std::right << std::setw(18) << ConsoleUI::formatMoney(item.amount)
                          << std::setw(9) << ConsoleUI::formatPercent(item.percentage)
                          << "  " << std::string(barLength, '#') << "\n";
            }
        }

        // ---- Warnings ----
        std::cout << "\n";
        if (income == 0.0) {
            ConsoleUI::printWarning("No income recorded for this month.");
        }
        if (expenses > income) {
            ConsoleUI::printWarning("Expenses exceed income by " + ConsoleUI::formatMoney(expenses - income) + "!");
        } else if (income > 0.0 && rate < 10.0) {
            ConsoleUI::printWarning("Savings rate is below 10%. Consider reducing expenses.");
        } else if (income > 0.0) {
            ConsoleUI::printSuccess("Healthy month: you are saving " + ConsoleUI::formatPercent(rate) + " of your income.");
        }
    }

    void compareMonthlyExpenses(const std::vector<Transaction>& transactions,
                                const std::string& firstMonth, const std::string& secondMonth) {
        // "YYYY-MM" strings compare correctly in time order, so the smaller one is earlier.
        std::string previousMonth = firstMonth < secondMonth ? firstMonth : secondMonth;
        std::string currentMonth = firstMonth < secondMonth ? secondMonth : firstMonth;

        double previous = calculateTotalExpenses(transactions, previousMonth);
        double current = calculateTotalExpenses(transactions, currentMonth);
        double difference = calculateExpenseDifference(previous, current);

        std::cout << "Comparing " << previousMonth << " (previous) with " << currentMonth << " (current)\n";
        ConsoleUI::printLine('-');
        printRow(previousMonth + " expenses:", ConsoleUI::formatMoney(previous));
        printRow(currentMonth + " expenses:", ConsoleUI::formatMoney(current));
        printRow("Difference:", ConsoleUI::formatMoney(difference));

        double percent = 0.0;
        bool hasPercent = calculateExpenseChangePercentage(previous, current, percent);
        printRow("Percentage change:", hasPercent ? ConsoleUI::formatPercent(percent)
                                                  : "N/A (no expenses in previous month)");

        std::cout << "\nResult: ";
        if (previous == 0.0 && current == 0.0) {
            std::cout << "No expenses in either month.\n";
        } else if (difference > 0.0) {
            std::cout << "Expenses INCREASED by " << ConsoleUI::formatMoney(difference);
            if (hasPercent) {
                std::cout << " (" << ConsoleUI::formatPercent(percent) << ")";
            }
            std::cout << ". Spending got worse.\n";
        } else if (difference < 0.0) {
            std::cout << "Expenses DECREASED by " << ConsoleUI::formatMoney(-difference)
                      << " (" << ConsoleUI::formatPercent(-percent) << "). Spending improved!\n";
        } else {
            std::cout << "Expenses did not change.\n";
        }

        // ---- Per-category comparison ----
        std::vector<CategoryAmount> before = calculateCategoryBreakdown(transactions, previousMonth);
        std::vector<CategoryAmount> after = calculateCategoryBreakdown(transactions, currentMonth);
        std::cout << "\n  " << std::left << std::setw(16) << "Category"
                  << std::right << std::setw(16) << previousMonth
                  << std::setw(16) << currentMonth
                  << std::setw(17) << "Difference" << "\n";
        std::cout << "  " << std::string(65, '-') << "\n";
        for (int i = 0; i < EXPENSE_CATEGORY_COUNT; i++) {
            if (before[i].amount == 0.0 && after[i].amount == 0.0) {
                continue;
            }
            double change = calculateExpenseDifference(before[i].amount, after[i].amount);
            std::cout << "  " << std::left << std::setw(16) << before[i].category
                      << std::right << std::setw(16) << ConsoleUI::formatAmount(before[i].amount)
                      << std::setw(16) << ConsoleUI::formatAmount(after[i].amount)
                      << std::setw(17) << ((change > 0 ? "+" : "") + ConsoleUI::formatAmount(change)) << "\n";
        }
    }
}
