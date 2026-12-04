// ============================================================================
// ConsoleUI.cpp               (Shared)
// ============================================================================
#include "ConsoleUI.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

namespace ConsoleUI {

    void printLine(char symbol, int width) {
        std::cout << std::string(width, symbol) << "\n";
    }

    void printHeader(const std::string& title) {
        std::cout << "\n";
        printLine('=');
        int padding = (SCREEN_WIDTH - static_cast<int>(title.size())) / 2;
        if (padding < 0) {
            padding = 0;
        }
        std::cout << std::string(padding, ' ') << title << "\n";
        printLine('=');
    }

    void printSuccess(const std::string& message) {
        std::cout << "[SUCCESS] " << message << "\n";
    }

    void printError(const std::string& message) {
        std::cout << "[ERROR] " << message << "\n";
    }

    void printWarning(const std::string& message) {
        std::cout << "[WARNING] " << message << "\n";
    }

    void printInfo(const std::string& message) {
        std::cout << "[INFO] " << message << "\n";
    }

    void pause() {
        std::cout << "\nPress Enter to return to the menu...";
        std::string dummy;
        std::getline(std::cin, dummy);
    }

    std::string formatAmount(double amount) {
        // Step 1: fixed format with exactly 2 decimals, e.g. "-1234567.50"
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << std::fabs(amount);
        std::string text = out.str();

        // Step 2: insert a comma every 3 digits in the integer part.
        size_t dotPosition = text.find('.');
        std::string integerPart = text.substr(0, dotPosition);
        std::string decimalPart = text.substr(dotPosition);  // ".50"

        std::string withCommas;
        int digitCount = 0;
        for (int i = static_cast<int>(integerPart.size()) - 1; i >= 0; i--) {
            withCommas.insert(withCommas.begin(), integerPart[i]);
            digitCount++;
            if (digitCount % 3 == 0 && i > 0) {
                withCommas.insert(withCommas.begin(), ',');
            }
        }

        // Step 3: restore the sign (ignore "-0.00").
        bool negative = amount < 0 && std::round(std::fabs(amount) * 100.0) > 0;
        return (negative ? "-" : "") + withCommas + decimalPart;
    }

    std::string formatMoney(double amount) {
        return formatAmount(amount) + " " + CURRENCY;
    }

    std::string formatPercent(double percent) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << percent << "%";
        return out.str();
    }

    std::string monthName(int month) {
        const std::string names[12] = {
            "January", "February", "March", "April", "May", "June",
            "July", "August", "September", "October", "November", "December"
        };
        if (month < 1 || month > 12) {
            return "Unknown";
        }
        return names[month - 1];
    }

    std::string shorten(const std::string& text, int maxLength) {
        if (static_cast<int>(text.size()) <= maxLength) {
            return text;
        }
        return text.substr(0, maxLength - 2) + "..";
    }
}
