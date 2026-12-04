// ============================================================================
// IncomeRecord.h
// Monthly salary declaration. There is at most ONE record per month.
// Each record is linked to the Income/Salary transaction that represents it,
// so all calculations can use transactions only (no double counting).
// ============================================================================
#ifndef INCOMERECORD_H
#define INCOMERECORD_H

#include <string>

struct IncomeRecord {
    int year;                 // 2000..2100
    int month;                // 1..12
    double amount;            // salary amount, > 0
    int transactionId;        // ID of the linked Income/Salary transaction
    std::string date;         // "YYYY-MM-DD" (inside year/month)
    std::string description;  // e.g. "November salary"
};

#endif
