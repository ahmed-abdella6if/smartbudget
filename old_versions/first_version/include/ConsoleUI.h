// ============================================================================
// ConsoleUI.h                 (Shared)
// Small helpers for consistent console output: titles, lines, messages and
// money formatting. Uses plain ASCII so it works in any Windows terminal.
// ============================================================================
#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <string>

namespace ConsoleUI {

    const int SCREEN_WIDTH = 92;
    const std::string CURRENCY = "EGP";

    void printLine(char symbol = '-', int width = SCREEN_WIDTH);
    void printHeader(const std::string& title);
    void printSuccess(const std::string& message);
    void printError(const std::string& message);
    void printWarning(const std::string& message);
    void printInfo(const std::string& message);

    // Waits for the user to press Enter.
    void pause();

    // 1234.5   -> "1,234.50"
    std::string formatAmount(double amount);
    // 1234.5   -> "1,234.50 EGP"
    std::string formatMoney(double amount);
    // 12.345   -> "12.35%"
    std::string formatPercent(double percent);

    // 11 -> "November"
    std::string monthName(int month);

    // Cuts text to maxLength characters, adding ".." when it was longer.
    std::string shorten(const std::string& text, int maxLength);
}

#endif
