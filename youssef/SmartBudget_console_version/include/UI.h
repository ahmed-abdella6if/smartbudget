// =====================================================================
// UI.h  -  colors, screen helpers and safe input functions
// Every read...() function keeps asking until the input is valid,
// so wrong input can never crash the program.
// =====================================================================
#ifndef UI_H
#define UI_H

#include <string>

namespace UI {
    // ANSI color codes (work in the Windows 10/11 terminal)
    const std::string RESET  = "\033[0m";
    const std::string BOLD   = "\033[1m";
    const std::string RED    = "\033[91m";
    const std::string GREEN  = "\033[92m";
    const std::string YELLOW = "\033[93m";
    const std::string CYAN   = "\033[96m";
    const std::string GRAY   = "\033[90m";

    // ---- Screen ----
    void enableColors();
    void clearScreen();
    void title(const std::string& text);   // big boxed title
    void line();
    void success(const std::string& message);
    void error(const std::string& message);
    void warning(const std::string& message);
    void info(const std::string& message);
    void pause();

    // ---- Formatting ----
    std::string money(double amount);         // 1250.5 -> "1250.50 EGP"
    std::string percent(double value);        // 12.345 -> "12.35%"
    std::string usageBar(double usagePercent); // colored [#####-----] bar

    // ---- Validation ----
    bool isValidDate(const std::string& date);    // YYYY-MM-DD, real calendar date
    bool isValidMonth(const std::string& month);  // YYYY-MM

    // ---- Safe input ----
    int readInt(const std::string& prompt, int min, int max);
    double readAmount(const std::string& prompt);  // > 0
    std::string readDate(const std::string& prompt);
    std::string readMonth(const std::string& prompt);
    std::string readText(const std::string& prompt);
    bool readYesNo(const std::string& prompt);
}

#endif
