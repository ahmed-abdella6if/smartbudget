// =====================================================================
// Form.h  -  small pop-up windows that ask the user for input
//
// Example:
//   std::vector<Field> form = { {"Month (YYYY-MM)", "2026-11", {}},
//                               {"Category", "Food", EXPENSE_CATEGORIES} };
//   if (Form::ask(window, "Set Budget", form)) { ... form[0].value ... }
// =====================================================================
#ifndef FORM_H
#define FORM_H

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <string>
#include <vector>

struct Field {
    std::string label;
    std::string value;                 // starting value; holds the answer after OK
    std::vector<std::string> options;  // empty = text box, otherwise a drop-down list
};

namespace Form {
    void setup(HINSTANCE instance, HFONT font, double scale);

    // Shows the form. Returns false if the user pressed Cancel.
    bool ask(HWND parent, const std::string& title, std::vector<Field>& fields);

    bool confirm(HWND parent, const std::string& question);   // Yes / No
    void error(HWND parent, const std::string& message);
    void warning(HWND parent, const std::string& message);
    void info(HWND parent, const std::string& message);

    // Text conversion for the Windows functions (UTF-8 <-> UTF-16)
    std::wstring widen(const std::string& text);
    std::string narrow(const std::wstring& text);
}

#endif
