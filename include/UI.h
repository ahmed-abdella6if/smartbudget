// =====================================================================
// UI.h  -  text formatting, colors and input checks
//
// The display functions of the 4 students print colored text with
// std::cout. The window captures that text and shows it with colors.
// =====================================================================
#ifndef UI_H
#define UI_H

#include <string>

namespace UI {
    // Color codes inside the text (the window turns them into real colors)
    const std::string RESET  = "\033[0m";
    const std::string BOLD   = "\033[1m";
    const std::string RED    = "\033[91m";
    const std::string GREEN  = "\033[92m";
    const std::string YELLOW = "\033[93m";
    const std::string CYAN   = "\033[96m";
    const std::string GRAY   = "\033[90m";

    // ---- Messages ----
    void line();
    void success(const std::string& message);
    void error(const std::string& message);
    void warning(const std::string& message);
    void info(const std::string& message);

    // ---- Formatting ----
    std::string money(double amount);          // 1250.5 -> "1250.50 EGP"
    std::string percent(double value);         // 12.345 -> "12.35%"
    std::string usageBar(double usagePercent); // colored [#####-----] bar

    // ---- Validation ----
    bool isValidDate(const std::string& date);    // YYYY-MM-DD, real calendar date
    bool isValidMonth(const std::string& month);  // YYYY-MM

    // Each check returns "" if the text is valid, otherwise the error message
    std::string trim(const std::string& text);
    std::string checkAmount(const std::string& text, double& amount);
    std::string checkId(const std::string& text, int& id);
    std::string checkText(const std::string& text);
    std::string today();                          // "YYYY-MM-DD"
}

#endif
