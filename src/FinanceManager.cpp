// =====================================================================
// FinanceManager.cpp  -  the main window: sidebar, dashboard and pages
//
// Left:  sidebar with one button per feature
// Top:   dashboard cards for the latest month (income, expenses, ...)
// Main:  a table of transactions OR a colored text page (reports, ...)
// =====================================================================
#include "FinanceManager.h"
#include "Analysis.h"
#include "UI.h"

#include <commctrl.h>
#include <richedit.h>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <utility>
#include <cctype>

namespace {

// ---- colors ----
const COLORREF SIDEBAR         = RGB(30, 41, 59);
const COLORREF SIDEBAR_ACTIVE  = RGB(51, 65, 85);
const COLORREF SIDEBAR_PRESSED = RGB(71, 85, 105);
const COLORREF SIDEBAR_TEXT    = RGB(226, 232, 240);
const COLORREF SIDEBAR_TITLE   = RGB(148, 163, 184);
const COLORREF ACCENT          = RGB(96, 165, 250);
const COLORREF BACKGROUND      = RGB(241, 245, 249);
const COLORREF WHITE           = RGB(255, 255, 255);
const COLORREF BORDER          = RGB(226, 232, 240);
const COLORREF TEXT            = RGB(15, 23, 42);
const COLORREF MUTED           = RGB(100, 116, 139);
const COLORREF GREEN           = RGB(5, 150, 105);
const COLORREF RED             = RGB(220, 38, 38);
const COLORREF BLUE            = RGB(37, 99, 235);
const COLORREF PURPLE          = RGB(124, 58, 237);
const COLORREF AMBER           = RGB(180, 83, 9);

// ---- sidebar buttons ----
enum Action {
    SET_INCOME, ADD_EXPENSE, ADD_INCOME, VIEW_ALL, SEARCH, SORT, DELETE_TRANSACTION, HISTORY,
    SET_BUDGET, BUDGET_STATUS, ANALYSIS, REPORT, COMPARE, EXIT_APP, ACTION_COUNT
};

struct MenuEntry { const char* text; int action; };   // action -1 = section title
const MenuEntry MENU[] = {
    {"INCOME & EXPENSES", -1},
    {"Set Monthly Income", SET_INCOME}, {"Add Expense", ADD_EXPENSE}, {"Add Income", ADD_INCOME},
    {"TRANSACTIONS", -1},
    {"View All", VIEW_ALL}, {"Search", SEARCH}, {"Sort", SORT},
    {"Delete", DELETE_TRANSACTION}, {"History", HISTORY},
    {"BUDGET", -1},
    {"Set Budget", SET_BUDGET}, {"Budget Status", BUDGET_STATUS},
    {"REPORTS", -1},
    {"Financial Analysis", ANALYSIS}, {"Monthly Report", REPORT}, {"Compare Months", COMPARE},
};

const int SIDEBAR_WIDTH = 230;
const int FIRST_BUTTON_ID = 100;
const int TABLE_ID = 50;

// ---- sizes and fonts (scaled for high-DPI screens) ----
double scale = 1.0;
HFONT fontNormal, fontSmall, fontBold, fontBig, fontTitle, fontLogo;

int S(int value) { return (int)(value * scale + 0.5); }

HFONT makeFont(int points, int weight) {
    return CreateFontW(-MulDiv(points, (int)(96 * scale), 72), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
}

// ---- drawing helpers ----
void fill(HDC dc, RECT area, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &area, brush);
    DeleteObject(brush);
}

void drawText(HDC dc, const std::string& text, RECT area, HFONT font, COLORREF color,
              UINT align = DT_LEFT) {
    SelectObject(dc, font);
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);
    std::wstring wide = Form::widen(text);
    DrawTextW(dc, wide.c_str(), -1, &area, align | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
}

void drawCard(HDC dc, RECT area, const std::string& label, const std::string& value, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(WHITE);
    HPEN pen = CreatePen(PS_SOLID, 1, BORDER);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    RoundRect(dc, area.left, area.top, area.right, area.bottom, S(14), S(14));
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);

    fill(dc, {area.left + S(1), area.top + S(16), area.left + S(5), area.bottom - S(16)}, color);
    drawText(dc, label, {area.left + S(20), area.top + S(10), area.right - S(10), area.top + S(34)}, fontSmall, MUTED);
    drawText(dc, value, {area.left + S(20), area.top + S(34), area.right - S(10), area.bottom - S(10)}, fontBig, color);
}

// Runs a display function and catches what it prints with std::cout,
// so the students' display code works in the window without changes.
template <typename Function>
std::string capture(Function display) {
    std::ostringstream output;
    std::streambuf* old = std::cout.rdbuf(output.rdbuf());
    display();
    std::cout.rdbuf(old);
    return output.str();
}

// Turns text with color codes (\033[92m ...) into RTF, the format the
// rich text box understands, so the colors appear in the window.
std::string toRichText(const std::string& text) {
    std::string rtf = "{\\rtf1\\ansi{\\fonttbl{\\f0\\fmodern Consolas;}}"
                      "{\\colortbl;\\red15\\green23\\blue42;\\red220\\green38\\blue38;\\red5\\green150\\blue105;"
                      "\\red180\\green83\\blue9;\\red37\\green99\\blue235;\\red100\\green116\\blue139;}"
                      "\\f0\\fs21\\cf1 ";
    std::wstring wide = Form::widen(text);
    for (size_t i = 0; i < wide.size(); i++) {
        wchar_t c = wide[i];
        if (c == L'\033') {                       // color code: ESC [ number m
            size_t end = wide.find(L'm', i);
            if (end == std::wstring::npos) break;
            std::wstring code = wide.substr(i + 2, end - i - 2);
            if (code == L"0") rtf += "\\b0\\cf1 ";
            else if (code == L"1") rtf += "\\b ";
            else if (code == L"91") rtf += "\\cf2 ";   // red
            else if (code == L"92") rtf += "\\cf3 ";   // green
            else if (code == L"93") rtf += "\\cf4 ";   // yellow -> amber (readable on white)
            else if (code == L"96") rtf += "\\cf5 ";   // cyan -> blue
            else if (code == L"90") rtf += "\\cf6 ";   // gray
            i = end;
        } else if (c == L'\n') {
            rtf += "\\par\n";
        } else if (c == L'\\' || c == L'{' || c == L'}') {
            rtf += '\\';
            rtf += (char)c;
        } else if (c < 128) {
            rtf += (char)c;
        } else {
            rtf += "\\u" + std::to_string((short)c) + "?";   // Arabic and other letters
        }
    }
    return rtf + "}";
}

std::string twoDecimals(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

// Finds text in a list without caring about upper/lower case ("food" -> "Food")
std::string findInList(const std::string& text, const std::vector<std::string>& list) {
    for (const std::string& item : list) {
        if (item.size() != text.size()) continue;
        bool same = true;
        for (size_t i = 0; i < item.size(); i++) {
            if (std::tolower((unsigned char)item[i]) != std::tolower((unsigned char)text[i])) same = false;
        }
        if (same) return item;
    }
    return "";
}

std::string joinList(const std::vector<std::string>& list) {
    std::string result;
    for (size_t i = 0; i < list.size(); i++) result += (i > 0 ? ", " : "") + list[i];
    return result;
}

std::string previousMonth(const std::string& month) {
    int year = std::stoi(month.substr(0, 4)), number = std::stoi(month.substr(5, 2)) - 1;
    if (number == 0) { number = 12; year--; }
    std::ostringstream out;
    out << year << "-" << std::setw(2) << std::setfill('0') << number;
    return out.str();
}

}  // namespace

// =====================================================================
// Start-up
// =====================================================================
int FinanceManager::run(HINSTANCE instance) {
    SetProcessDPIAware();
    HDC screen = GetDC(nullptr);
    scale = GetDeviceCaps(screen, LOGPIXELSX) / 96.0;
    ReleaseDC(nullptr, screen);

    INITCOMMONCONTROLSEX controls = {sizeof(controls), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);
    LoadLibraryW(L"Msftedit.dll");   // the rich text box

    fontNormal = makeFont(10, FW_NORMAL);
    fontSmall  = makeFont(9, FW_NORMAL);
    fontBold   = makeFont(10, FW_SEMIBOLD);
    fontBig    = makeFont(16, FW_BOLD);
    fontTitle  = makeFont(14, FW_BOLD);
    fontLogo   = makeFont(17, FW_BOLD);
    Form::setup(instance, fontNormal, scale);

    // ---- load the data files ----
    files.createDataFolder();
    std::vector<Transaction> loadedTransactions;
    std::vector<Budget> loadedBudgets;
    int nextId = 1;
    int badLines = files.loadTransactionsFromFile(loadedTransactions, nextId);
    badLines += files.loadBudgetsFromFile(loadedBudgets);
    transactions.setData(loadedTransactions, nextId);
    budgets.setData(loadedBudgets);
    save();   // creates missing files and removes damaged lines from the files

    // ---- create the main window ----
    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = windowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    windowClass.lpszClassName = L"SmartBudgetWindow";
    RegisterClassW(&windowClass);

    RECT work;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int width = std::min(S(1200), (int)(work.right - work.left));
    int height = std::min(S(780), (int)(work.bottom - work.top));
    CreateWindowExW(0, L"SmartBudgetWindow", L"SmartBudget - Personal Finance & Budget Analyzer",
                    WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                    work.left + (work.right - work.left - width) / 2, work.top + (work.bottom - work.top - height) / 2,
                    width, height, nullptr, nullptr, instance, this);   // sets 'window' in WM_NCCREATE

    createControls(instance);
    layout();
    activeAction = VIEW_ALL;
    showTable("All Transactions", transactions.getAll());
    setStatus(transactions.getAll().empty() ? "Welcome! Start with \"Set Monthly Income\" or \"Add Expense\"."
                                            : "Welcome back! Your data is saved automatically after every change.");
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);

    if (badLines > 0) {
        Form::warning(window, std::to_string(badLines) + " damaged line(s) in the data files were skipped.");
    }

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    for (HFONT font : {fontNormal, fontSmall, fontBold, fontBig, fontTitle, fontLogo}) DeleteObject(font);
    return 0;
}

void FinanceManager::createControls(HINSTANCE instance) {
    // sidebar buttons (we draw them ourselves: BS_OWNERDRAW)
    buttons.assign(ACTION_COUNT, nullptr);
    for (const MenuEntry& entry : MENU) {
        if (entry.action < 0) continue;
        buttons[entry.action] = CreateWindowExW(0, L"BUTTON", Form::widen(entry.text).c_str(),
                                                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 0, 0, window,
                                                (HMENU)(INT_PTR)(FIRST_BUTTON_ID + entry.action), instance, nullptr);
    }
    buttons[EXIT_APP] = CreateWindowExW(0, L"BUTTON", L"Exit", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 0, 0,
                                        window, (HMENU)(INT_PTR)(FIRST_BUTTON_ID + EXIT_APP), instance, nullptr);

    // table of transactions
    table = CreateWindowExW(0, WC_LISTVIEWW, L"", WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                            0, 0, 0, 0, window, (HMENU)(INT_PTR)TABLE_ID, instance, nullptr);
    SendMessageW(table, LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    SendMessageW(table, WM_SETFONT, (WPARAM)fontNormal, TRUE);
    HIMAGELIST rowHeight = ImageList_Create(1, S(30), ILC_COLOR, 1, 1);   // trick to make the rows taller
    SendMessageW(table, LVM_SETIMAGELIST, LVSIL_SMALL, (LPARAM)rowHeight);

    const wchar_t* columns[] = {L"ID", L"Date", L"Type", L"Category", L"Amount (EGP)", L"Description"};
    int widths[] = {60, 110, 90, 140, 130, 300};
    for (int i = 0; i < 6; i++) {
        LVCOLUMNW column = {};
        column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
        column.fmt = (i == 4) ? LVCFMT_RIGHT : LVCFMT_LEFT;
        column.cx = S(widths[i]);
        column.pszText = (LPWSTR)columns[i];
        SendMessageW(table, LVM_INSERTCOLUMNW, i, (LPARAM)&column);
    }

    // colored text box for reports, analysis, history, ...
    textBox = CreateWindowExW(0, L"RICHEDIT50W", L"",
                              WS_CHILD | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                              0, 0, 0, 0, window, nullptr, instance, nullptr);
    SendMessageW(textBox, EM_SETBKGNDCOLOR, 0, WHITE);
    SendMessageW(textBox, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(12), S(12)));
}

// Places every control. Called when the window opens and when it is resized.
void FinanceManager::layout() {
    RECT client;
    GetClientRect(window, &client);

    sectionTitles.clear();
    int y = S(92);
    for (const MenuEntry& entry : MENU) {
        if (entry.action < 0) {
            sectionTitles.push_back({y, entry.text});
            y += S(28);
        } else {
            MoveWindow(buttons[entry.action], 0, y, S(SIDEBAR_WIDTH), S(32), TRUE);
            y += S(32);
        }
    }
    MoveWindow(buttons[EXIT_APP], 0, std::max(y + S(10), (int)client.bottom - S(50)), S(SIDEBAR_WIDTH), S(36), TRUE);

    int left = S(SIDEBAR_WIDTH + 24), top = S(240);
    int width = std::max(S(100), (int)client.right - S(24) - left);
    int height = std::max(S(100), (int)client.bottom - S(20) - top);
    MoveWindow(table, left, top, width, height, TRUE);
    MoveWindow(textBox, left, top, width, height, TRUE);
    SendMessageW(table, LVM_SETCOLUMNWIDTH, 5, LVSCW_AUTOSIZE_USEHEADER);   // description fills the rest
}

// =====================================================================
// Drawing
// =====================================================================
void FinanceManager::paint(HDC dc) {
    RECT client;
    GetClientRect(window, &client);

    // ---- sidebar ----
    fill(dc, {0, 0, S(SIDEBAR_WIDTH), client.bottom}, SIDEBAR);
    drawText(dc, "SmartBudget", {S(24), S(18), S(SIDEBAR_WIDTH), S(50)}, fontLogo, WHITE);
    drawText(dc, "Personal Finance & Budget", {S(24), S(50), S(SIDEBAR_WIDTH), S(70)}, fontSmall, SIDEBAR_TITLE);
    for (const auto& section : sectionTitles) {
        drawText(dc, section.second, {S(24), section.first, S(SIDEBAR_WIDTH), section.first + S(28)}, fontSmall, SIDEBAR_TITLE);
    }

    // ---- dashboard for the latest month ----
    fill(dc, {S(SIDEBAR_WIDTH), 0, client.right, client.bottom}, BACKGROUND);
    int left = S(SIDEBAR_WIDTH + 24), right = client.right - S(24);
    const std::vector<Transaction>& all = transactions.getAll();
    std::string month = latestMonth();
    double income = Analysis::calculateTotalIncome(all, month);
    double expenses = Analysis::calculateTotalExpenses(all, month);
    double balance = income - expenses;

    drawText(dc, "Dashboard", {left, S(16), right, S(54)}, fontTitle, TEXT);
    drawText(dc, all.empty() ? "No data yet" : "Latest month: " + month, {left, S(16), right, S(54)}, fontNormal, MUTED, DT_RIGHT);

    int gap = S(16);
    int cardWidth = (right - left - 3 * gap) / 4;
    RECT card = {left, S(62), left + cardWidth, S(140)};
    drawCard(dc, card, "Income", UI::money(income), GREEN);
    OffsetRect(&card, cardWidth + gap, 0);
    drawCard(dc, card, "Expenses", UI::money(expenses), RED);
    OffsetRect(&card, cardWidth + gap, 0);
    drawCard(dc, card, "Balance", UI::money(balance), balance < 0 ? RED : BLUE);
    OffsetRect(&card, cardWidth + gap, 0);
    drawCard(dc, card, "Savings rate", income > 0 ? UI::percent(Analysis::calculateSavingsRate(income, expenses)) : "N/A", PURPLE);

    // budget warnings of that month
    std::string warnings;
    bool hasBudget = false;
    for (const Budget& b : budgets.getAll()) {
        if (b.month != month) continue;
        hasBudget = true;
        std::string limit = budgets.checkBudgetLimit(all, month, b.category);
        if (limit == "Exceeded") warnings += (warnings.empty() ? "" : "   |   ") + b.category + " budget exceeded";
        else if (limit == "Near Limit") warnings += (warnings.empty() ? "" : "   |   ") + b.category + " budget almost used up";
    }
    RECT line = {left, S(148), right, S(172)};
    if (!warnings.empty()) drawText(dc, "Warning:  " + warnings, line, fontBold, AMBER);
    else if (hasBudget) drawText(dc, "All budgets for " + month + " are on track.", line, fontBold, GREEN);
    else drawText(dc, "No budgets set for " + month + ".", line, fontNormal, MUTED);

    // message about the last action
    drawText(dc, status, {left, S(172), right, S(196)}, fontNormal, statusIsError ? RED : GREEN);

    // ---- page title ----
    drawText(dc, pageTitle, {left, S(202), right, S(234)}, fontBold, TEXT);
    drawText(dc, pageInfo, {left, S(202), right, S(234)}, fontNormal, MUTED, DT_RIGHT);
}

void FinanceManager::drawButton(const DRAWITEMSTRUCT* item) {
    int action = (int)item->CtlID - FIRST_BUTTON_ID;
    COLORREF background = SIDEBAR;
    if (action == activeAction) background = SIDEBAR_ACTIVE;
    if (item->itemState & ODS_SELECTED) background = SIDEBAR_PRESSED;
    fill(item->hDC, item->rcItem, background);
    if (action == activeAction) {
        fill(item->hDC, {0, item->rcItem.top, S(4), item->rcItem.bottom}, ACCENT);
    }

    wchar_t text[64];
    GetWindowTextW(item->hwndItem, text, 64);
    RECT area = item->rcItem;
    area.left += S(30);
    SelectObject(item->hDC, action == activeAction ? fontBold : fontNormal);
    SetTextColor(item->hDC, action == EXIT_APP ? RGB(252, 165, 165) : SIDEBAR_TEXT);
    SetBkMode(item->hDC, TRANSPARENT);
    DrawTextW(item->hDC, text, -1, &area, DT_SINGLELINE | DT_VCENTER | DT_LEFT);
}

// Colors the table: Type and Amount are green for income, red for expenses.
LRESULT FinanceManager::colorTableRow(NMLVCUSTOMDRAW* draw) {
    switch (draw->nmcd.dwDrawStage) {
    case CDDS_PREPAINT:
        return CDRF_NOTIFYITEMDRAW;
    case CDDS_ITEMPREPAINT:
        return CDRF_NOTIFYSUBITEMDRAW;
    case CDDS_ITEMPREPAINT | CDDS_SUBITEM: {
        size_t row = draw->nmcd.dwItemSpec;
        draw->clrTextBk = (row % 2 == 0) ? WHITE : RGB(248, 250, 252);   // striped rows
        draw->clrText = TEXT;
        if (row < shown.size() && (draw->iSubItem == 2 || draw->iSubItem == 4)) {
            draw->clrText = (shown[row].type == "Income") ? GREEN : RED;
        }
        return CDRF_NEWFONT;
    }
    }
    return CDRF_DODEFAULT;
}

// =====================================================================
// Messages from Windows (clicks, resizing, painting, ...)
// =====================================================================
LRESULT CALLBACK FinanceManager::windowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        FinanceManager* app = (FinanceManager*)((CREATESTRUCTW*)lParam)->lpCreateParams;
        app->window = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)app);
    }
    FinanceManager* app = (FinanceManager*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (app == nullptr) return DefWindowProcW(hwnd, message, wParam, lParam);
    return app->handleMessage(message, wParam, lParam);
}

LRESULT FinanceManager::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_SIZE:
        if (table != nullptr) layout();
        InvalidateRect(window, nullptr, FALSE);
        return 0;

    case WM_GETMINMAXINFO: {
        MINMAXINFO* limits = (MINMAXINFO*)lParam;
        limits->ptMinTrackSize.x = S(960);
        limits->ptMinTrackSize.y = S(700);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;   // we paint the whole background in WM_PAINT

    case WM_PAINT: {
        // draw into a hidden picture first, then copy it: no flickering
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(window, &ps);
        RECT client;
        GetClientRect(window, &client);
        HDC memory = CreateCompatibleDC(dc);
        HBITMAP picture = CreateCompatibleBitmap(dc, client.right, client.bottom);
        HGDIOBJ old = SelectObject(memory, picture);
        paint(memory);
        BitBlt(dc, 0, 0, client.right, client.bottom, memory, 0, 0, SRCCOPY);
        SelectObject(memory, old);
        DeleteObject(picture);
        DeleteDC(memory);
        EndPaint(window, &ps);
        return 0;
    }
    case WM_DRAWITEM:
        drawButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id >= FIRST_BUTTON_ID && id < FIRST_BUTTON_ID + ACTION_COUNT) runAction(id - FIRST_BUTTON_ID);
        return 0;
    }
    case WM_NOTIFY: {
        NMHDR* header = (NMHDR*)lParam;
        if (header->idFrom == TABLE_ID && header->code == NM_CUSTOMDRAW) {
            return colorTableRow((NMLVCUSTOMDRAW*)lParam);
        }
        if (header->idFrom == TABLE_ID && header->code == LVN_KEYDOWN &&
            ((NMLVKEYDOWN*)lParam)->wVKey == VK_DELETE) {
            runAction(DELETE_TRANSACTION);   // Delete key = delete the selected row
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

void FinanceManager::runAction(int action) {
    if (action == EXIT_APP) {
        DestroyWindow(window);   // data is already saved after every change
        return;
    }
    activeAction = action;
    status = "";   // the message line shows only the result of this action
    for (HWND button : buttons) InvalidateRect(button, nullptr, FALSE);

    switch (action) {
        case SET_INCOME:         setMonthlyIncome(); break;
        case ADD_EXPENSE:        addTransaction("Expense"); break;
        case ADD_INCOME:         addTransaction("Income"); break;
        case VIEW_ALL:           viewAllTransactions(); break;
        case SEARCH:             searchTransactions(); break;
        case SORT:               sortTransactions(); break;
        case DELETE_TRANSACTION: deleteTransaction(); break;
        case HISTORY:            transactionHistory(); break;
        case SET_BUDGET:         setBudget(); break;
        case BUDGET_STATUS:      budgetStatus(); break;
        case ANALYSIS:           financialAnalysis(); break;
        case REPORT:             monthlyReport(); break;
        case COMPARE:            compareMonths(); break;
    }
    InvalidateRect(window, nullptr, FALSE);
}

// =====================================================================
// Helpers
// =====================================================================

// Saves both files. Called after every change, so nothing is ever lost.
void FinanceManager::save() {
    files.saveTransactionsToFile(transactions.getAll(), transactions.getNextId());
    files.saveBudgetsToFile(budgets.getAll());
}

// The newest month that has transactions (or this month if there are none)
std::string FinanceManager::latestMonth() const {
    std::string month = "";
    for (const Transaction& t : transactions.getAll()) {
        if (t.date.substr(0, 7) > month) month = t.date.substr(0, 7);
    }
    return month.empty() ? UI::today().substr(0, 7) : month;
}

bool FinanceManager::failed(const std::string& problem) {
    if (problem.empty()) return false;
    Form::error(window, problem);
    return true;
}

bool FinanceManager::askMonth(const std::string& title, std::string& month) {
    std::vector<Field> form = {{"Month (YYYY-MM)", latestMonth(), {}}};
    while (Form::ask(window, title, form)) {
        if (UI::isValidMonth(form[0].value)) {
            month = form[0].value;
            return true;
        }
        Form::error(window, "Invalid month. Use YYYY-MM, for example 2026-11.");
    }
    return false;
}

void FinanceManager::setStatus(const std::string& text, bool isError) {
    status = text;
    statusIsError = isError;
    InvalidateRect(window, nullptr, FALSE);
}

void FinanceManager::showTable(const std::string& title, const std::vector<Transaction>& rows) {
    shown = rows;
    SendMessageW(table, LVM_DELETEALLITEMS, 0, 0);
    double income = 0, expenses = 0;
    for (size_t i = 0; i < rows.size(); i++) {
        const Transaction& t = rows[i];
        std::string cells[] = {std::to_string(t.id), t.date, t.type, t.category, twoDecimals(t.amount), t.description};
        for (int column = 0; column < 6; column++) {
            std::wstring text = Form::widen(cells[column]);
            LVITEMW item = {};
            item.iItem = (int)i;
            item.iSubItem = column;
            item.mask = LVIF_TEXT;
            item.pszText = (LPWSTR)text.c_str();
            if (column == 0) SendMessageW(table, LVM_INSERTITEMW, 0, (LPARAM)&item);
            else SendMessageW(table, LVM_SETITEMTEXTW, i, (LPARAM)&item);
        }
        if (t.type == "Income") income += t.amount;
        else expenses += t.amount;
    }
    pageTitle = title;
    pageInfo = std::to_string(rows.size()) + " transaction(s)     Income " + UI::money(income)
               + "     Expenses " + UI::money(expenses);
    ShowWindow(textBox, SW_HIDE);
    ShowWindow(table, SW_SHOW);
    InvalidateRect(window, nullptr, FALSE);
}

void FinanceManager::showText(const std::string& title, const std::string& text) {
    std::string rtf = toRichText("\n" + text);   // small space at the top
    SETTEXTEX options = {ST_DEFAULT, CP_ACP};
    SendMessageW(textBox, EM_SETTEXTEX, (WPARAM)&options, (LPARAM)rtf.c_str());
    pageTitle = title;
    pageInfo = "";
    ShowWindow(table, SW_HIDE);
    ShowWindow(textBox, SW_SHOW);
    InvalidateRect(window, nullptr, FALSE);
}

// =====================================================================
// Sidebar actions
// =====================================================================

void FinanceManager::setMonthlyIncome() {
    std::vector<Field> form = {{"Month (YYYY-MM)", UI::today().substr(0, 7), {}},
                               {"Salary (EGP)", "", {}}};
    while (Form::ask(window, "Set Monthly Income", form)) {
        std::string month = form[0].value;
        double amount = 0;
        if (!UI::isValidMonth(month)) { failed("Invalid month. Use YYYY-MM, for example 2026-11."); continue; }
        if (failed(UI::checkAmount(form[1].value, amount))) continue;

        int index = transactions.findSalary(month);   // only one salary per month
        if (index != -1 && !Form::confirm(window, "The salary for " + month + " is already "
                + UI::money(transactions.getAll()[index].amount) + ".\nChange it to " + UI::money(amount) + "?")) {
            return;
        }
        bool updated = transactions.setMonthlyIncome(month, amount);
        save();
        showTable("All Transactions", transactions.getAll());
        setStatus(std::string(updated ? "Salary updated" : "Salary set") + " for " + month + ": " + UI::money(amount));
        return;
    }
}

void FinanceManager::addTransaction(const std::string& type) {
    const std::vector<std::string>& categories = (type == "Expense") ? EXPENSE_CATEGORIES : INCOME_CATEGORIES;
    std::vector<Field> form = {{"Category", categories[0], categories},
                               {"Amount (EGP)", "", {}},
                               {"Description", "", {}},
                               {"Date (YYYY-MM-DD)", UI::today(), {}}};
    while (Form::ask(window, "Add " + type, form)) {
        std::string category = form[0].value, description = form[2].value, date = form[3].value;
        double amount = 0;
        if (failed(UI::checkAmount(form[1].value, amount))) continue;
        if (failed(UI::checkText(description))) continue;
        if (!UI::isValidDate(date)) { failed("Invalid date. Use YYYY-MM-DD, for example 2026-11-05."); continue; }
        if (category == "Salary" && transactions.findSalary(date.substr(0, 7)) != -1) {
            failed("This month already has a salary. Use \"Set Monthly Income\" to change it.");
            continue;
        }

        int id = transactions.addTransaction(type, category, amount, description, date);
        save();
        activeAction = VIEW_ALL;
        showTable("All Transactions", transactions.getAll());
        setStatus(type + " of " + UI::money(amount) + " added (ID " + std::to_string(id) + ").");

        if (type == "Expense") {   // budget warning
            std::string month = date.substr(0, 7);
            std::string limit = budgets.checkBudgetLimit(transactions.getAll(), month, category);
            if (limit == "Exceeded") {
                Form::warning(window, "You exceeded your " + category + " budget for " + month + "!");
            } else if (limit == "Near Limit") {
                Form::warning(window, "Your " + category + " budget is almost used up.\nLeft: "
                              + UI::money(budgets.calculateRemainingBudget(transactions.getAll(), month, category)));
            }
        }
        return;
    }
}

void FinanceManager::viewAllTransactions() {
    showTable("All Transactions", transactions.getAll());
}

void FinanceManager::searchTransactions() {
    std::vector<std::string> modes = {"ID", "Expense category", "Income category", "Type", "Amount range", "Date"};
    std::vector<Field> form = {{"Search by", modes[0], modes},
                               {"Value (or minimum)", "", {}},
                               {"Maximum (amount only)", "", {}}};
    while (Form::ask(window, "Search Transactions", form)) {
        std::string mode = form[0].value, value = form[1].value;
        std::vector<Transaction> result;

        if (mode == "ID") {
            int id = 0;
            if (failed(UI::checkId(value, id))) continue;
            int index = transactions.searchByID(id);   // binary search
            if (index != -1) result.push_back(transactions.getAll()[index]);
        } else if (mode == "Expense category" || mode == "Income category") {
            bool expense = (mode == "Expense category");
            const std::vector<std::string>& list = expense ? EXPENSE_CATEGORIES : INCOME_CATEGORIES;
            std::string category = findInList(value, list);
            if (category.empty()) { failed("Unknown category. Choose one of:\n" + joinList(list)); continue; }
            for (const Transaction& t : transactions.searchByCategory(category)) {
                if (t.type == (expense ? "Expense" : "Income")) result.push_back(t);   // "Other" is in both lists
            }
            value = category;
        } else if (mode == "Type") {
            std::string type = findInList(value, {"Income", "Expense"});
            if (type.empty()) { failed("Type must be Income or Expense."); continue; }
            result = transactions.searchByType(type);
            value = type;
        } else if (mode == "Amount range") {
            double min = 0, max = 0;
            if (failed(UI::checkAmount(value, min))) continue;
            if (failed(UI::checkAmount(form[2].value, max))) continue;
            if (max < min) std::swap(min, max);
            result = transactions.searchByAmount(min, max);
            value = twoDecimals(min) + " to " + twoDecimals(max);
        } else {
            if (!UI::isValidDate(value)) { failed("Invalid date. Use YYYY-MM-DD, for example 2026-11-05."); continue; }
            result = transactions.searchByDate(value);
        }

        showTable("Search: " + mode + " = " + value, result);
        setStatus(result.empty() ? "No transactions found." : std::to_string(result.size()) + " transaction(s) found.",
                  result.empty());
        return;
    }
}

void FinanceManager::sortTransactions() {
    std::vector<std::string> orders = {"Amount (low to high)", "Amount (high to low)",
                                       "Date (old to new)", "Category (A to Z)"};
    std::vector<Field> form = {{"Sort by", orders[0], orders}};
    if (!Form::ask(window, "Sort Transactions", form)) return;

    int sortType = (int)(std::find(orders.begin(), orders.end(), form[0].value) - orders.begin()) + 1;
    std::vector<Transaction> copy = transactions.getAll();   // sort a copy, the saved order stays by ID
    Analysis::sortTransactions(copy, sortType);              // bubble sort
    showTable("Sorted by " + form[0].value, copy);
}

void FinanceManager::deleteTransaction() {
    if (transactions.getAll().empty()) {
        Form::info(window, "There are no transactions to delete.");
        return;
    }
    // if a row is selected in the table, use its ID
    std::string selectedId = "";
    int row = (int)SendMessageW(table, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (IsWindowVisible(table) && row >= 0 && row < (int)shown.size()) selectedId = std::to_string(shown[row].id);

    std::vector<Field> form = {{"Transaction ID", selectedId, {}}};
    while (Form::ask(window, "Delete Transaction", form)) {
        int id = 0;
        if (failed(UI::checkId(form[0].value, id))) continue;
        int index = transactions.searchByID(id);
        if (index == -1) { failed("Transaction " + std::to_string(id) + " does not exist."); continue; }

        const Transaction& t = transactions.getAll()[index];
        std::string details = "ID " + std::to_string(t.id) + ":  " + t.type + " / " + t.category + "\n"
                              + UI::money(t.amount) + "  on " + t.date + "\n\"" + t.description + "\"";
        if (Form::confirm(window, "Delete this transaction?\n\n" + details)) {
            transactions.deleteTransaction(id);
            save();
            setStatus("Transaction " + std::to_string(id) + " deleted.");
        } else {
            setStatus("Nothing was deleted.");
        }
        activeAction = VIEW_ALL;
        showTable("All Transactions", transactions.getAll());
        return;
    }
}

void FinanceManager::transactionHistory() {
    std::string month;
    if (!askMonth("Transaction History", month)) return;
    showText("Transaction History - " + month, capture([&] { transactions.displayHistory(month); }));
}

void FinanceManager::setBudget() {
    std::vector<Field> form = {{"Month (YYYY-MM)", UI::today().substr(0, 7), {}},
                               {"Category", EXPENSE_CATEGORIES[0], EXPENSE_CATEGORIES},
                               {"Budget (EGP)", "", {}}};
    while (Form::ask(window, "Set Monthly Budget", form)) {
        std::string month = form[0].value, category = form[1].value;
        double amount = 0;
        if (!UI::isValidMonth(month)) { failed("Invalid month. Use YYYY-MM, for example 2026-11."); continue; }
        if (failed(UI::checkAmount(form[2].value, amount))) continue;

        if (budgets.findBudget(month, category) == -1) {
            budgets.setCategoryBudget(month, category, amount);
        } else if (Form::confirm(window, "A " + category + " budget for " + month + " already exists ("
                                 + UI::money(budgets.getBudget(month, category)) + ").\nUpdate it to "
                                 + UI::money(amount) + "?")) {
            budgets.updateCategoryBudget(month, category, amount);
        } else {
            return;
        }
        save();
        activeAction = BUDGET_STATUS;
        showText("Budget Status - " + month, capture([&] { budgets.displayBudgets(transactions.getAll(), month); }));
        setStatus(category + " budget for " + month + " is now " + UI::money(amount) + ".");
        return;
    }
}

void FinanceManager::budgetStatus() {
    std::string month;
    if (!askMonth("Budget Status", month)) return;
    showText("Budget Status - " + month, capture([&] { budgets.displayBudgets(transactions.getAll(), month); }));
}

void FinanceManager::financialAnalysis() {
    std::string month;
    if (!askMonth("Financial Analysis", month)) return;
    showText("Financial Analysis - " + month, capture([&] { Analysis::analyzeFinances(transactions.getAll(), month); }));
}

void FinanceManager::monthlyReport() {
    std::string month;
    if (!askMonth("Monthly Report", month)) return;
    if (transactions.searchByMonth(month).empty()) {
        Form::info(window, "No transactions in " + month + ".");
        return;
    }
    std::string report = files.generateMonthlyReport(transactions.getAll(), budgets, month);
    showText("Monthly Report - " + month, report);
    UpdateWindow(window);

    if (Form::confirm(window, "Save this report to a file?")) {
        std::string fileName;
        if (files.exportReportToFile(report, month, fileName)) setStatus("Report saved to " + fileName);
        else setStatus("Could not save the report.", true);
    }
}

void FinanceManager::compareMonths() {
    std::string latest = latestMonth();
    std::vector<Field> form = {{"First month (YYYY-MM)", previousMonth(latest), {}},
                               {"Second month (YYYY-MM)", latest, {}}};
    while (Form::ask(window, "Compare Monthly Expenses", form)) {
        std::string first = form[0].value, second = form[1].value;
        if (!UI::isValidMonth(first) || !UI::isValidMonth(second)) {
            failed("Invalid month. Use YYYY-MM, for example 2026-11.");
            continue;
        }
        if (first == second) { failed("Please choose two different months."); continue; }
        if (first > second) std::swap(first, second);   // the earlier month is the "previous" one
        showText("Compare: " + first + " vs " + second,
                 capture([&] { Analysis::compareMonthlyExpenses(transactions.getAll(), first, second); }));
        return;
    }
}
