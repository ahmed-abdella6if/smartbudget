// ============================================================================
// InputValidator.h            (Student 1)
// Reusable, crash-proof input functions. Every function keeps asking until the
// user enters valid data, so invalid input can never break the program.
// ============================================================================
#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>

namespace InputValidator {

    const double MAX_AMOUNT = 10000000.0;   // 10 million EGP upper limit
    const int MIN_YEAR = 2000;
    const int MAX_YEAR = 2100;
    const int MAX_DESCRIPTION_LENGTH = 40;

    // ---- Interactive readers (loop until valid) ----

    // Reads a whole number between min and max (inclusive).
    int readInt(const std::string& prompt, int min, int max);

    // Reads a money amount: must be > 0 and <= MAX_AMOUNT. Rounded to 2 decimals.
    double readAmount(const std::string& prompt);

    // Reads a date in YYYY-MM-DD format (real calendar date, leap years checked).
    std::string readDate(const std::string& prompt);

    // Reads a month in YYYY-MM format. Also returns year and month as numbers.
    std::string readYearMonth(const std::string& prompt, int& year, int& month);

    // Reads Y/y/N/n. Returns true for yes.
    bool readYesNo(const std::string& prompt);

    // Reads a non-empty line of text (max maxLength chars, no '|' allowed).
    std::string readText(const std::string& prompt, int maxLength);

    // ---- Pure validation helpers (no input/output) ----
    bool isLeapYear(int year);
    int daysInMonth(int year, int month);
    bool isValidDate(const std::string& date);
    bool isValidYearMonth(const std::string& text, int& year, int& month);
    bool isValidAmount(double amount);
    bool isValidDescription(const std::string& text);

    // Rounds a value to 2 decimal places (cents).
    double roundToCents(double value);

    // Removes spaces/tabs/CR from both ends of a string.
    std::string trim(const std::string& text);
}

#endif
