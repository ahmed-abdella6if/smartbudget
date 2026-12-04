// ============================================================================
// Reports.h                   (Student 4 - Reports)
// Builds the monthly financial report as ONE text string. The same string is
// shown on screen and written to the export file, so both always match.
// ============================================================================
#ifndef REPORTS_H
#define REPORTS_H

#include "Transaction.h"
#include "BudgetManager.h"
#include <vector>
#include <string>

class ReportGenerator {
public:
    // Collects all monthly figures (Analysis + BudgetManager) into a report.
    std::string generateMonthlyReport(const std::vector<Transaction>& transactions,
                                      const BudgetManager& budgetManager,
                                      int year, int month) const;

    void displayReport(const std::string& report) const;

    // Writes the report to <reportsDirectory>/report_YYYY_MM.txt.
    // Returns false if the file cannot be written. outputPath receives the file name.
    bool exportReportToFile(const std::string& report, const std::string& reportsDirectory,
                            int year, int month, std::string& outputPath) const;
};

#endif
