// =====================================================================
// FinanceManager.h  -  the main window: sidebar, dashboard and pages.
// Connects the 4 student modules with the user interface.
// =====================================================================
#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include "TransactionManager.h"
#include "BudgetManager.h"
#include "FileManager.h"
#include "Form.h"
#include <commctrl.h>

#include <string>
#include <vector>

class FinanceManager {
private:
    TransactionManager transactions;   // Student 1
    BudgetManager budgets;             // Student 2
    FileManager files;                 // Student 4  (Analysis = Student 3)

    // ---- window parts ----
    HWND window = nullptr;
    HWND table = nullptr;              // list of transactions
    HWND textBox = nullptr;            // colored text: reports, analysis, ...
    std::vector<HWND> buttons;         // sidebar buttons, one per action
    std::vector<Transaction> shown;    // rows currently in the table
    std::vector<std::pair<int, std::string>> sectionTitles;   // y position + text
    std::string pageTitle, pageInfo, status;
    bool statusIsError = false;
    int activeAction = -1;

    void save();
    std::string latestMonth() const;
    bool askMonth(const std::string& title, std::string& month);
    bool failed(const std::string& problem);   // shows the error if there is one

    void setStatus(const std::string& text, bool isError = false);
    void showTable(const std::string& title, const std::vector<Transaction>& rows);
    void showText(const std::string& title, const std::string& text);

    void createControls(HINSTANCE instance);
    void layout();
    void paint(HDC dc);
    void drawButton(const DRAWITEMSTRUCT* item);
    LRESULT colorTableRow(NMLVCUSTOMDRAW* draw);
    void runAction(int action);
    LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK windowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

    // ---- one function per sidebar button ----
    void setMonthlyIncome();
    void addTransaction(const std::string& type);
    void viewAllTransactions();
    void searchTransactions();
    void sortTransactions();
    void deleteTransaction();
    void transactionHistory();
    void setBudget();
    void budgetStatus();
    void financialAnalysis();
    void monthlyReport();
    void compareMonths();

public:
    int run(HINSTANCE instance);
};

#endif
