// ============================================================================
// Reports.cpp                 (Student 4 - Reports)
// ============================================================================
#include "Reports.h"
#include "Analysis.h"
#include "ConsoleUI.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>

namespace {
    const int REPORT_WIDTH = 72;

    void addLine(std::ostringstream& out, char symbol) {
        out << std::string(REPORT_WIDTH, symbol) << "\n";
    }

    void addRow(std::ostringstream& out, const std::string& label, const std::string& value) {
        out << "  " << std::left << std::setw(30) << label << value << "\n";
    }
}

// ---------------------------------------------------------------------------
// generateMonthlyReport
// Builds the report into an ostringstream (a "string you can write to with <<").
// Sections: summary -> category breakdown -> budget status -> warnings.
// ---------------------------------------------------------------------------
std::string ReportGenerator::generateMonthlyReport(const std::vector<Transaction>& transactions,
                                                   const BudgetManager& budgetManager,
                                                   int year, int month) const {
    std::string yearMonth = makeYearMonth(year, month);
    std::ostringstream out;
    std::vector<std::string> warnings;

    double income = Analysis::calculateTotalIncome(transactions, yearMonth);
    double expenses = Analysis::calculateTotalExpenses(transactions, yearMonth);
    double balance = Analysis::calculateBalance(transactions, yearMonth);
    int count = Analysis::countTransactions(transactions, yearMonth);

    // ---- Title ----
    addLine(out, '=');
    out << "                      SMARTBUDGET MONTHLY REPORT\n";
    addLine(out, '=');
    addRow(out, "Month:", ConsoleUI::monthName(month) + " " + std::to_string(year));
    addLine(out, '-');

    // ---- Summary ----
    addRow(out, "Total Income:", ConsoleUI::formatMoney(income));
    addRow(out, "Total Expenses:", ConsoleUI::formatMoney(expenses));
    addRow(out, "Remaining Balance:", ConsoleUI::formatMoney(balance));
    addRow(out, "Savings:", ConsoleUI::formatMoney(Analysis::calculateSavings(transactions, yearMonth)));

    double rate = 0.0;
    if (Analysis::calculateSavingsRate(transactions, yearMonth, rate)) {
        addRow(out, "Savings Rate:", ConsoleUI::formatPercent(rate));
    } else {
        addRow(out, "Savings Rate:", "N/A (no income)");
    }
    addRow(out, "Total Transactions:", std::to_string(count) + "  (income "
           + std::to_string(Analysis::countTransactions(transactions, yearMonth, TYPE_INCOME))
           + ", expenses " + std::to_string(Analysis::countTransactions(transactions, yearMonth, TYPE_EXPENSE)) + ")");

    std::string topCategory;
    double topAmount = 0.0;
    if (Analysis::findHighestSpendingCategory(transactions, yearMonth, topCategory, topAmount)) {
        addRow(out, "Highest Spending Category:", topCategory + " - " + ConsoleUI::formatMoney(topAmount));
    } else {
        addRow(out, "Highest Spending Category:", "N/A (no expenses)");
    }

    // ---- Category breakdown ----
    out << "\nSPENDING BY CATEGORY\n";
    addLine(out, '-');
    std::vector<CategoryAmount> breakdown = Analysis::calculateCategoryBreakdown(transactions, yearMonth);
    bool anySpending = false;
    for (const CategoryAmount& item : breakdown) {
        if (item.amount <= 0.0) {
            continue;
        }
        anySpending = true;
        out << "  " << std::left << std::setw(18) << item.category
            << std::right << std::setw(20) << ConsoleUI::formatMoney(item.amount)
            << std::setw(12) << ConsoleUI::formatPercent(item.percentage) << "\n";
    }
    if (!anySpending) {
        out << "  No expenses recorded.\n";
    }

    // ---- Budget status ----
    out << "\nBUDGET STATUS\n";
    addLine(out, '-');
    if (!budgetManager.hasBudgetsForMonth(year, month)) {
        out << "  No budgets set for this month.\n";
    } else {
        out << "  " << std::left << std::setw(16) << "Category" << std::right << std::setw(14) << "Budget"
            << std::setw(14) << "Spent" << std::setw(10) << "Usage" << "   " << std::left << "Status" << "\n";
        for (int i = 0; i < EXPENSE_CATEGORY_COUNT; i++) {
            const std::string& category = EXPENSE_CATEGORIES[i];
            BudgetStatus status = budgetManager.checkBudgetLimit(transactions, year, month, category);
            if (status == BudgetStatus::NoBudget) {
                continue;
            }
            double usage = 0.0;
            budgetManager.calculateBudgetUsage(transactions, year, month, category, usage);
            double spent = budgetManager.calculateCategoryExpenses(transactions, category, year, month);
            out << "  " << std::left << std::setw(16) << category
                << std::right << std::setw(14) << ConsoleUI::formatAmount(budgetManager.getBudgetAmount(year, month, category))
                << std::setw(14) << ConsoleUI::formatAmount(spent)
                << std::setw(10) << ConsoleUI::formatPercent(usage)
                << "   " << std::left << budgetStatusToString(status) << "\n";

            double remaining = budgetManager.calculateRemainingBudget(transactions, year, month, category);
            if (status == BudgetStatus::Exceeded) {
                warnings.push_back(category + " budget exceeded by " + ConsoleUI::formatMoney(-remaining) + ".");
            } else if (status == BudgetStatus::NearLimit) {
                warnings.push_back(category + " budget is near its limit (" + ConsoleUI::formatMoney(remaining) + " left).");
            }
        }
    }

    // ---- Overall warnings ----
    if (count > 0 && income == 0.0) {
        warnings.push_back("No income recorded for this month.");
    }
    if (expenses > income) {
        warnings.push_back("Expenses exceed income by " + ConsoleUI::formatMoney(expenses - income) + ".");
    }

    out << "\nWARNINGS\n";
    addLine(out, '-');
    if (warnings.empty()) {
        out << "  None. Good job!\n";
    }
    for (const std::string& w : warnings) {
        out << "  ! " << w << "\n";
    }
    addLine(out, '=');
    return out.str();
}

void ReportGenerator::displayReport(const std::string& report) const {
    std::cout << "\n" << report;
}

bool ReportGenerator::exportReportToFile(const std::string& report, const std::string& reportsDirectory,
                                         int year, int month, std::string& outputPath) const {
    std::error_code error;
    std::filesystem::create_directories(reportsDirectory, error);  // in case it was deleted

    std::string monthText = (month < 10 ? "0" : "") + std::to_string(month);
    outputPath = reportsDirectory + "/report_" + std::to_string(year) + "_" + monthText + ".txt";

    std::ofstream out(outputPath, std::ios::trunc);
    if (!out) {
        return false;
    }
    out << report;
    return static_cast<bool>(out);
}
