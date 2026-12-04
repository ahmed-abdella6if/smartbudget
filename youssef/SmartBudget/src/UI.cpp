// =====================================================================
// UI.cpp  -  text formatting, colors and input checks
// =====================================================================
#include "UI.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <ctime>

namespace UI {

const int WIDTH = 66;

void line() {
    std::cout << GRAY << std::string(WIDTH, '-') << RESET << "\n";
}

void success(const std::string& message) { std::cout << GREEN  << "  [OK] "      << message << RESET << "\n"; }
void error(const std::string& message)   { std::cout << RED    << "  [ERROR] "   << message << RESET << "\n"; }
void warning(const std::string& message) { std::cout << YELLOW << "  [WARNING] " << message << RESET << "\n"; }
void info(const std::string& message)    { std::cout << CYAN   << "  [INFO] "    << message << RESET << "\n"; }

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
// Input checks: each returns "" when the text is valid,
// otherwise the error message to show to the user.
// ---------------------------------------------------------------------

std::string trim(const std::string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Money: a number > 0 and at most 10,000,000. "abc", "12abc", "-5" are refused.
std::string checkAmount(const std::string& text, double& amount) {
    std::istringstream in(trim(text));
    double value;
    in >> value;
    if (in.fail()) return "Please enter a number, for example 250 or 99.50.";
    std::string rest;
    if (in >> rest) return "Please enter digits only.";
    value = std::round(value * 100) / 100;   // keep 2 decimal places
    if (!(value > 0)) return "Amount must be greater than zero.";
    if (value > 10000000) return "Amount is too large (maximum 10,000,000 EGP).";
    amount = value;
    return "";
}

// Transaction ID: a whole number >= 1
std::string checkId(const std::string& text, int& id) {
    std::istringstream in(trim(text));
    int value;
    in >> value;
    if (in.fail()) return "Please enter a number.";
    std::string rest;
    if (in >> rest) return "Please enter only one whole number.";
    if (value < 1) return "The ID must be 1 or more.";
    id = value;
    return "";
}

// Description: not empty, at most 40 characters, no '|'
// ('|' separates the fields in our data files).
std::string checkText(const std::string& text) {
    if (trim(text).empty()) return "The description cannot be empty.";
    if (text.size() > 40) return "The description is too long (maximum 40 characters).";
    if (text.find('|') != std::string::npos) return "The character | is not allowed.";
    return "";
}

// Today's date as YYYY-MM-DD (used as the default in the forms)
std::string today() {
    std::time_t now = std::time(nullptr);
    char text[11];
    std::strftime(text, sizeof(text), "%Y-%m-%d", std::localtime(&now));
    return text;
}

}  // namespace UI
