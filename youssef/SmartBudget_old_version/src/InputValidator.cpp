// ============================================================================
// InputValidator.cpp          (Student 1)
// Implementation of safe input functions.
//
// Key technique for numbers:
//   1. Try to read with  std::cin >> value
//   2. If it fails (letters typed), std::cin enters a "fail" state.
//      We call cin.clear() to reset the state and cin.ignore(...) to throw away
//      the bad characters, otherwise the loop would repeat forever.
//   3. We also read the REST of the line and reject it if it is not empty,
//      so inputs like "12abc" or "5 7" are rejected instead of half-accepted.
// ============================================================================
#include "InputValidator.h"
#include "ConsoleUI.h"

#include <iostream>
#include <limits>
#include <cmath>
#include <cstdlib>
#include <cctype>

namespace {
    // If the input stream is closed (Ctrl+Z / end of a piped file), we cannot
    // read anything anymore. All data is already saved after every change,
    // so exiting here is safe and prevents an infinite loop.
    void exitOnEndOfInput() {
        std::cout << "\n\nInput stream closed. All data is saved. Exiting SmartBudget.\n";
        std::exit(0);
    }

    // Reads one full line from std::cin. Exits safely on end of input.
    std::string readLine() {
        std::string line;
        if (!std::getline(std::cin, line)) {
            exitOnEndOfInput();
        }
        return line;
    }

    // After a successful "cin >> value", checks that nothing else was typed.
    bool restOfLineIsEmpty() {
        std::string rest;
        std::getline(std::cin, rest);
        return InputValidator::trim(rest).empty();
    }

    // Checks that every character in [start, start+length) is a digit.
    bool allDigits(const std::string& text, size_t start, size_t length) {
        for (size_t i = start; i < start + length; i++) {
            if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
                return false;
            }
        }
        return true;
    }
}

namespace InputValidator {

    std::string trim(const std::string& text) {
        const std::string spaces = " \t\r\n";
        size_t first = text.find_first_not_of(spaces);
        if (first == std::string::npos) {
            return "";
        }
        size_t last = text.find_last_not_of(spaces);
        return text.substr(first, last - first + 1);
    }

    int readInt(const std::string& prompt, int min, int max) {
        while (true) {
            std::cout << prompt;
            int value;
            if (!(std::cin >> value)) {
                if (std::cin.eof()) {
                    exitOnEndOfInput();
                }
                std::cin.clear();  // reset fail state
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // discard bad input
                ConsoleUI::printError("Invalid input. Please enter a whole number.");
                continue;
            }
            if (!restOfLineIsEmpty()) {
                ConsoleUI::printError("Invalid input. Please enter a single whole number only.");
                continue;
            }
            if (value < min || value > max) {
                ConsoleUI::printError("Number out of range. Please enter a value between "
                                      + std::to_string(min) + " and " + std::to_string(max) + ".");
                continue;
            }
            return value;
        }
    }

    double roundToCents(double value) {
        return std::round(value * 100.0) / 100.0;
    }

    bool isValidAmount(double amount) {
        return std::isfinite(amount) && amount > 0.0 && amount <= MAX_AMOUNT;
    }

    double readAmount(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            double value;
            if (!(std::cin >> value)) {
                if (std::cin.eof()) {
                    exitOnEndOfInput();
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                ConsoleUI::printError("Invalid amount. Please enter a number (e.g. 250 or 99.50).");
                continue;
            }
            if (!restOfLineIsEmpty()) {
                ConsoleUI::printError("Invalid amount. Please enter digits only (e.g. 250 or 99.50).");
                continue;
            }
            if (!std::isfinite(value)) {
                ConsoleUI::printError("Invalid amount.");
                continue;
            }
            if (value < 0) {
                ConsoleUI::printError("Amount cannot be negative.");
                continue;
            }
            value = roundToCents(value);
            if (value == 0.0) {
                ConsoleUI::printError("Amount must be greater than zero.");
                continue;
            }
            if (value > MAX_AMOUNT) {
                ConsoleUI::printError("Amount is too large (maximum is 10,000,000 EGP).");
                continue;
            }
            return value;
        }
    }

    bool isLeapYear(int year) {
        // Leap year rule: divisible by 4, except centuries, unless divisible by 400.
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int daysInMonth(int year, int month) {
        const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (month < 1 || month > 12) {
            return 0;
        }
        if (month == 2 && isLeapYear(year)) {
            return 29;
        }
        return days[month - 1];
    }

    bool isValidYearMonth(const std::string& text, int& year, int& month) {
        // Expected format: YYYY-MM  (exactly 7 characters)
        if (text.size() != 7 || text[4] != '-') {
            return false;
        }
        if (!allDigits(text, 0, 4) || !allDigits(text, 5, 2)) {
            return false;
        }
        int y = std::stoi(text.substr(0, 4));
        int m = std::stoi(text.substr(5, 2));
        if (y < MIN_YEAR || y > MAX_YEAR || m < 1 || m > 12) {
            return false;
        }
        year = y;
        month = m;
        return true;
    }

    bool isValidDate(const std::string& date) {
        // Expected format: YYYY-MM-DD  (exactly 10 characters)
        if (date.size() != 10 || date[7] != '-') {
            return false;
        }
        int year = 0;
        int month = 0;
        if (!isValidYearMonth(date.substr(0, 7), year, month)) {
            return false;
        }
        if (!allDigits(date, 8, 2)) {
            return false;
        }
        int day = std::stoi(date.substr(8, 2));
        return day >= 1 && day <= daysInMonth(year, month);
    }

    std::string readDate(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string text = trim(readLine());
            if (isValidDate(text)) {
                return text;
            }
            ConsoleUI::printError("Invalid date. Use the format YYYY-MM-DD with a real calendar date "
                                  "(years " + std::to_string(MIN_YEAR) + "-" + std::to_string(MAX_YEAR) + ").");
        }
    }

    std::string readYearMonth(const std::string& prompt, int& year, int& month) {
        while (true) {
            std::cout << prompt;
            std::string text = trim(readLine());
            if (isValidYearMonth(text, year, month)) {
                return text;
            }
            ConsoleUI::printError("Invalid month. Use the format YYYY-MM (e.g. 2026-11), month 01-12, "
                                  "year " + std::to_string(MIN_YEAR) + "-" + std::to_string(MAX_YEAR) + ".");
        }
    }

    bool readYesNo(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string text = trim(readLine());
            if (text == "Y" || text == "y") {
                return true;
            }
            if (text == "N" || text == "n") {
                return false;
            }
            ConsoleUI::printError("Please enter Y or N.");
        }
    }

    bool isValidDescription(const std::string& text) {
        return !text.empty()
               && static_cast<int>(text.size()) <= MAX_DESCRIPTION_LENGTH
               && text.find('|') == std::string::npos;
    }

    std::string readText(const std::string& prompt, int maxLength) {
        while (true) {
            std::cout << prompt;
            std::string text = trim(readLine());
            if (text.empty()) {
                ConsoleUI::printError("This field cannot be empty.");
                continue;
            }
            if (static_cast<int>(text.size()) > maxLength) {
                ConsoleUI::printError("Text is too long (maximum " + std::to_string(maxLength) + " characters).");
                continue;
            }
            if (text.find('|') != std::string::npos) {
                ConsoleUI::printError("The character '|' is not allowed (it is used in the data files).");
                continue;
            }
            return text;
        }
    }
}
