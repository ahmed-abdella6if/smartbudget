// =====================================================================
// UI.cpp  -  colors, screen helpers and safe input functions
// =====================================================================
#include "UI.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <cmath>
#include <cstdlib>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX          // stops windows.h from breaking std::numeric_limits<>::max()
#endif
#include <windows.h>
#endif

namespace UI {

const int WIDTH = 66;

// Turns on color support in the Windows console.
void enableColors() {
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode)) {
        SetConsoleMode(console, mode | 0x0004);  // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
#endif
}

void clearScreen() {
    std::cout << "\033[2J\033[H";
}

void line() {
    std::cout << GRAY << std::string(WIDTH, '-') << RESET << "\n";
}

void title(const std::string& text) {
    int left = (WIDTH - 2 - (int)text.size()) / 2;
    int right = WIDTH - 2 - (int)text.size() - left;
    std::cout << CYAN << "+" << std::string(WIDTH - 2, '=') << "+\n"
              << "|" << std::string(left, ' ') << BOLD << text << RESET << CYAN
              << std::string(right, ' ') << "|\n"
              << "+" << std::string(WIDTH - 2, '=') << "+" << RESET << "\n";
}

void success(const std::string& message) { std::cout << GREEN  << "  [OK] "      << message << RESET << "\n"; }
void error(const std::string& message)   { std::cout << RED    << "  [ERROR] "   << message << RESET << "\n"; }
void warning(const std::string& message) { std::cout << YELLOW << "  [WARNING] " << message << RESET << "\n"; }
void info(const std::string& message)    { std::cout << CYAN   << "  [INFO] "    << message << RESET << "\n"; }

// If input ends (Ctrl+Z or end of a test file) we cannot continue.
// Data is saved after every change, so exiting here is safe.
static void exitIfInputClosed() {
    if (std::cin.eof()) {
        std::cout << "\nInput closed. Data is saved. Goodbye!\n";
        std::exit(0);
    }
}

static std::string readLine() {
    std::string text;
    std::getline(std::cin, text);
    exitIfInputClosed();
    // remove spaces at both ends
    size_t first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) return "";
    size_t last = text.find_last_not_of(" \t\r");
    return text.substr(first, last - first + 1);
}

void pause() {
    std::cout << GRAY << "\n  Press Enter to continue..." << RESET;
    readLine();
}

std::string money(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount << " EGP";
    return out.str();
}

std::string percent(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value << "%";
    return out.str();
}

// Green below 80%, yellow from 80% to 100%, red above 100%.
std::string usageBar(double usagePercent) {
    const int size = 20;
    int filled = (int)(usagePercent / 100.0 * size);
    if (filled > size) filled = size;
    std::string color = GREEN;
    if (usagePercent > 100) color = RED;
    else if (usagePercent >= 80) color = YELLOW;
    return color + "[" + std::string(filled, '#') + std::string(size - filled, '.') + "]" + RESET;
}

// ---------------------------------------------------------------------
// Validation
// ---------------------------------------------------------------------
static bool allDigits(const std::string& text) {
    if (text.empty()) return false;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

// Format YYYY-MM, year 2000-2100, month 1-12
bool isValidMonth(const std::string& month) {
    if (month.size() != 7 || month[4] != '-') return false;
    if (!allDigits(month.substr(0, 4)) || !allDigits(month.substr(5, 2))) return false;
    int y = std::stoi(month.substr(0, 4));
    int m = std::stoi(month.substr(5, 2));
    return y >= 2000 && y <= 2100 && m >= 1 && m <= 12;
}

// Format YYYY-MM-DD and the day must really exist (leap years included)
bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[7] != '-') return false;
    if (!isValidMonth(date.substr(0, 7)) || !allDigits(date.substr(8, 2))) return false;

    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));

    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (leapYear) daysInMonth[1] = 29;

    return day >= 1 && day <= daysInMonth[month - 1];
}

// ---------------------------------------------------------------------
// Safe input
// ---------------------------------------------------------------------

// Reads a whole number between min and max.
// If the user types letters, cin "fails": we clear the error state and
// throw away the bad input, otherwise the program would loop forever.
int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::cout << prompt;
        int value;
        std::cin >> value;
        exitIfInputClosed();

        if (std::cin.fail()) {
            std::cin.clear();                                                    // reset the error
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // remove bad input
            error("Please enter a number.");
            continue;
        }
        if (!readLine().empty()) {          // e.g. "12abc"
            error("Please enter only one number.");
            continue;
        }
        if (value < min || value > max) {
            error("Please choose a number from " + std::to_string(min) + " to " + std::to_string(max) + ".");
            continue;
        }
        return value;
    }
}

// Reads an amount of money: must be > 0 and at most 10,000,000.
double readAmount(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double value;
        std::cin >> value;
        exitIfInputClosed();

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error("Please enter a number, for example 250 or 99.50.");
            continue;
        }
        if (!readLine().empty()) {
            error("Please enter digits only.");
            continue;
        }
        value = std::round(value * 100) / 100;   // keep 2 decimal places
        if (value <= 0) {
            error("Amount must be greater than zero.");
            continue;
        }
        if (value > 10000000) {
            error("Amount is too large (maximum 10,000,000 EGP).");
            continue;
        }
        return value;
    }
}

std::string readDate(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string text = readLine();
        if (isValidDate(text)) return text;
        error("Invalid date. Use YYYY-MM-DD, for example 2026-11-05.");
    }
}

std::string readMonth(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string text = readLine();
        if (isValidMonth(text)) return text;
        error("Invalid month. Use YYYY-MM, for example 2026-11.");
    }
}

// Reads a description: not empty, at most 40 characters, no '|'
// ('|' separates the fields in our data files).
std::string readText(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string text = readLine();
        if (text.empty()) {
            error("This field cannot be empty.");
        } else if (text.size() > 40) {
            error("Too long (maximum 40 characters).");
        } else if (text.find('|') != std::string::npos) {
            error("The character | is not allowed.");
        } else {
            return text;
        }
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string text = readLine();
        if (text == "y" || text == "Y") return true;
        if (text == "n" || text == "N") return false;
        error("Please type Y or N.");
    }
}

}  // namespace UI
