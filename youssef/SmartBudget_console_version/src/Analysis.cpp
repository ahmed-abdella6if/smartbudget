// =====================================================================
// Analysis.cpp  -  STUDENT 3: Financial Analysis and Sorting
// =====================================================================
#include "Analysis.h"
#include "UI.h"

#include <iostream>
#include <iomanip>

namespace Analysis {

// Sum of all INCOME transactions in the month
double calculateTotalIncome(const std::vector<Transaction>& transactions, const std::string& month) {
    double total = 0;
    for (const Transaction& t : transactions) {
        if (t.type == "Income" && t.date.substr(0, 7) == month) total += t.amount;
    }
    return total;
}

// Sum of all EXPENSE transactions in the month
double calculateTotalExpenses(const std::vector<Transaction>& transactions, const std::string& month) {
    double total = 0;
    for (const Transaction& t : transactions) {
        if (t.type == "Expense" && t.date.substr(0, 7) == month) total += t.amount;
    }
    return total;
}

double calculateSavings(double income, double expenses) {
    double balance = income - expenses;
    if (balance < 0) return 0;     // overspent: nothing was saved
    return balance;
}

double calculateSavingsRate(double income, double expenses) {
    if (income == 0) return 0;     // avoid division by zero
    return (income - expenses) / income * 100;
}

double calculateAverageExpense(const std::vector<Transaction>& transactions, const std::string& month) {
    double total = 0;
    int count = 0;
    for (const Transaction& t : transactions) {
        if (t.type == "Expense" && t.date.substr(0, 7) == month) {
            total += t.amount;
            count++;
        }
    }
    if (count == 0) return 0;      // avoid division by zero
    return total / count;
}

// One pass over the data: each expense is added to the total of its category.
std::vector<double> calculateCategoryTotals(const std::vector<Transaction>& transactions, const std::string& month) {
    std::vector<double> totals(EXPENSE_CATEGORIES.size(), 0.0);
    for (const Transaction& t : transactions) {
        if (t.type != "Expense" || t.date.substr(0, 7) != month) continue;
        for (int i = 0; i < (int)EXPENSE_CATEGORIES.size(); i++) {
            if (EXPENSE_CATEGORIES[i] == t.category) totals[i] += t.amount;
        }
    }
    return totals;
}

// Finding the maximum: remember the biggest value seen so far.
int findHighestSpendingCategory(const std::vector<double>& totals) {
    int best = -1;
    for (int i = 0; i < (int)totals.size(); i++) {
        if (totals[i] > 0 && (best == -1 || totals[i] > totals[best])) best = i;
    }
    return best;
}

// Finding the minimum: only categories where money was spent are compared.
int findLowestSpendingCategory(const std::vector<double>& totals) {
    int best = -1;
    for (int i = 0; i < (int)totals.size(); i++) {
        if (totals[i] > 0 && (best == -1 || totals[i] < totals[best])) best = i;
    }
    return best;
}

static void row(const std::string& label, const std::string& value) {
    std::cout << "  " << std::left << std::setw(28) << label << value << "\n";
}

void analyzeFinances(const std::vector<Transaction>& transactions, const std::string& month) {
    double income = calculateTotalIncome(transactions, month);
    double expenses = calculateTotalExpenses(transactions, month);
    if (income == 0 && expenses == 0) {
        UI::info("No transactions in " + month + ".");
        return;
    }
    double balance = income - expenses;

    row("Total income:", UI::GREEN + UI::money(income) + UI::RESET);
    row("Total expenses:", UI::RED + UI::money(expenses) + UI::RESET);
    row("Remaining balance:", UI::money(balance));
    row("Savings:", UI::money(calculateSavings(income, expenses)));
    row("Savings rate:", income > 0 ? UI::percent(calculateSavingsRate(income, expenses)) : "N/A (no income)");
    row("Average expense:", UI::money(calculateAverageExpense(transactions, month)));

    std::vector<double> totals = calculateCategoryTotals(transactions, month);
    int high = findHighestSpendingCategory(totals);
    int low = findLowestSpendingCategory(totals);
    if (high != -1) {
        row("Highest spending category:", EXPENSE_CATEGORIES[high] + " (" + UI::money(totals[high]) + ")");
        row("Lowest spending category:", EXPENSE_CATEGORIES[low] + " (" + UI::money(totals[low]) + ")");

        std::cout << "\n  " << UI::BOLD << "Where your money went:" << UI::RESET << "\n";
        for (int i = 0; i < (int)totals.size(); i++) {
            if (totals[i] == 0) continue;
            double share = totals[i] / expenses * 100;    // expenses > 0 here
            int barLength = (int)(share / 5);             // one '#' = 5%
            std::cout << "  " << std::left << std::setw(16) << EXPENSE_CATEGORIES[i]
                      << std::right << std::setw(16) << UI::money(totals[i])
                      << std::setw(9) << UI::percent(share) << "  "
                      << UI::CYAN << std::string(barLength, '#') << UI::RESET << "\n";
        }
    }

    std::cout << "\n";
    if (expenses > income) {
        UI::warning("Expenses are higher than income by " + UI::money(expenses - income) + "!");
    } else if (calculateSavingsRate(income, expenses) < 10) {
        UI::warning("You are saving less than 10% of your income.");
    } else {
        UI::success("Good job! You are saving money this month.");
    }
}

void compareMonthlyExpenses(const std::vector<Transaction>& transactions,
                            const std::string& previousMonth, const std::string& currentMonth) {
    double previous = calculateTotalExpenses(transactions, previousMonth);
    double current = calculateTotalExpenses(transactions, currentMonth);
    double difference = current - previous;

    row(previousMonth + " expenses:", UI::money(previous));
    row(currentMonth + " expenses:", UI::money(current));
    row("Difference:", UI::money(difference));

    if (previous == 0) {
        row("Percentage change:", "N/A (no expenses in " + previousMonth + ")");
    } else {
        row("Percentage change:", UI::percent(difference / previous * 100));
    }
    std::cout << "\n";

    if (difference > 0) {
        std::string text = "Expenses increased by " + UI::money(difference);
        if (previous > 0) text += " (" + UI::percent(difference / previous * 100) + ")";
        UI::warning(text + ".");
    } else if (difference < 0) {
        UI::success("Expenses decreased by " + UI::money(-difference) + " ("
                    + UI::percent(-difference / previous * 100) + "). Spending improved!");
    } else {
        UI::info("Expenses did not change.");
    }
}

// Returns true if a should come AFTER b (so they must be swapped).
static bool shouldSwap(const Transaction& a, const Transaction& b, int sortType) {
    if (sortType == 1) return a.amount > b.amount;       // amount, small to big
    if (sortType == 2) return a.amount < b.amount;       // amount, big to small
    if (sortType == 3) return a.date > b.date;           // date, old to new ("YYYY-MM-DD" sorts as text)
    return a.category > b.category;                      // category, A to Z
}

// ---------------------------------------------------------------------
// Bubble Sort  -  O(n^2)
// Compare each pair of neighbours and swap them if they are in the
// wrong order. After each pass the biggest item "bubbles" to the end.
// If a pass makes no swaps, the list is already sorted and we stop.
// ---------------------------------------------------------------------
void sortTransactions(std::vector<Transaction>& list, int sortType) {
    int n = (int)list.size();
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int i = 0; i < n - 1 - pass; i++) {
            if (shouldSwap(list[i], list[i + 1], sortType)) {
                Transaction temp = list[i];
                list[i] = list[i + 1];
                list[i + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

}  // namespace Analysis
