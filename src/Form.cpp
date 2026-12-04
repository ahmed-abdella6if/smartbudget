// =====================================================================
// Form.cpp  -  small pop-up windows that ask the user for input
// =====================================================================
#include "Form.h"

namespace {

HINSTANCE appInstance = nullptr;
HFONT appFont = nullptr;
double appScale = 1.0;

int S(int value) { return (int)(value * appScale + 0.5); }   // scale for high-DPI screens

struct FormState {
    std::vector<Field>* fields;
    std::vector<HWND> inputs;
    bool done = false;
    bool ok = false;
};

void closeForm(HWND form, FormState* state, bool ok) {
    if (ok) {
        // copy what the user typed / chose back into the fields
        for (size_t i = 0; i < state->inputs.size(); i++) {
            Field& field = (*state->fields)[i];
            if (field.options.empty()) {
                wchar_t text[256];
                GetWindowTextW(state->inputs[i], text, 256);
                std::string value = Form::narrow(text);
                size_t first = value.find_first_not_of(" \t");
                size_t last = value.find_last_not_of(" \t");
                field.value = (first == std::string::npos) ? "" : value.substr(first, last - first + 1);
            } else {
                int selected = (int)SendMessageW(state->inputs[i], CB_GETCURSEL, 0, 0);
                if (selected >= 0) field.value = field.options[selected];
            }
        }
    }
    state->ok = ok;
    state->done = true;
    EnableWindow(GetWindow(form, GW_OWNER), TRUE);   // give control back to the main window
    DestroyWindow(form);
}

LRESULT CALLBACK formProc(HWND form, UINT message, WPARAM wParam, LPARAM lParam) {
    FormState* state = (FormState*)GetWindowLongPtrW(form, GWLP_USERDATA);

    switch (message) {
    case WM_CREATE: {
        state = (FormState*)((CREATESTRUCTW*)lParam)->lpCreateParams;
        SetWindowLongPtrW(form, GWLP_USERDATA, (LONG_PTR)state);

        int y = S(20);
        for (const Field& field : *state->fields) {
            HWND label = CreateWindowExW(0, L"STATIC", Form::widen(field.label).c_str(),
                                         WS_CHILD | WS_VISIBLE, S(20), y + S(5), S(150), S(22),
                                         form, nullptr, appInstance, nullptr);
            HWND input;
            if (field.options.empty()) {
                input = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", Form::widen(field.value).c_str(),
                                        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                                        S(175), y, S(240), S(28), form, nullptr, appInstance, nullptr);
                SendMessageW(input, EM_SETLIMITTEXT, 60, 0);
            } else {
                input = CreateWindowExW(0, L"COMBOBOX", L"",
                                        WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                                        S(175), y, S(240), S(300), form, nullptr, appInstance, nullptr);
                int selected = 0;
                for (size_t i = 0; i < field.options.size(); i++) {
                    SendMessageW(input, CB_ADDSTRING, 0, (LPARAM)Form::widen(field.options[i]).c_str());
                    if (field.options[i] == field.value) selected = (int)i;
                }
                SendMessageW(input, CB_SETCURSEL, selected, 0);
            }
            SendMessageW(label, WM_SETFONT, (WPARAM)appFont, TRUE);
            SendMessageW(input, WM_SETFONT, (WPARAM)appFont, TRUE);
            state->inputs.push_back(input);
            y += S(42);
        }

        HWND ok = CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                  S(215), y + S(6), S(95), S(32), form, (HMENU)IDOK, appInstance, nullptr);
        HWND cancel = CreateWindowExW(0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                      S(320), y + S(6), S(95), S(32), form, (HMENU)IDCANCEL, appInstance, nullptr);
        SendMessageW(ok, WM_SETFONT, (WPARAM)appFont, TRUE);
        SendMessageW(cancel, WM_SETFONT, (WPARAM)appFont, TRUE);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) closeForm(form, state, true);
        else if (LOWORD(wParam) == IDCANCEL) closeForm(form, state, false);
        return 0;

    case WM_CLOSE:
        closeForm(form, state, false);
        return 0;

    case WM_CTLCOLORSTATIC:   // white background behind the labels
        SetBkColor((HDC)wParam, RGB(255, 255, 255));
        return (LRESULT)GetStockObject(WHITE_BRUSH);
    }
    return DefWindowProcW(form, message, wParam, lParam);
}

}  // namespace

namespace Form {

void setup(HINSTANCE instance, HFONT font, double scale) {
    appInstance = instance;
    appFont = font;
    appScale = scale;

    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = formProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    windowClass.lpszClassName = L"SmartBudgetForm";
    RegisterClassW(&windowClass);
}

bool ask(HWND parent, const std::string& title, std::vector<Field>& fields) {
    FormState state;
    state.fields = &fields;

    // window size from the number of fields, centered on the main window
    RECT size = {0, 0, S(435), S(20) + (int)fields.size() * S(42) + S(56)};
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRectEx(&size, style, FALSE, WS_EX_DLGMODALFRAME);
    int width = size.right - size.left, height = size.bottom - size.top;
    RECT owner;
    GetWindowRect(parent, &owner);
    int x = owner.left + (owner.right - owner.left - width) / 2;
    int y = owner.top + (owner.bottom - owner.top - height) / 3;

    HWND form = CreateWindowExW(WS_EX_DLGMODALFRAME, L"SmartBudgetForm", widen(title).c_str(), style,
                                x, y, width, height, parent, nullptr, appInstance, &state);
    ShowWindow(form, SW_SHOW);
    EnableWindow(parent, FALSE);   // "modal": the main window waits until the form closes
    if (!state.inputs.empty()) {
        SetFocus(state.inputs[0]);
        SendMessageW(state.inputs[0], EM_SETSEL, 0, -1);
    }

    MSG message;
    while (!state.done) {
        int result = GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0) {                       // program is closing
            PostQuitMessage((int)message.wParam);
            break;
        }
        if (!IsDialogMessageW(form, &message)) {  // Tab, Enter and Esc keys
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    SetForegroundWindow(parent);
    return state.ok;
}

bool confirm(HWND parent, const std::string& question) {
    return MessageBoxW(parent, widen(question).c_str(), L"SmartBudget", MB_YESNO | MB_ICONQUESTION) == IDYES;
}

void error(HWND parent, const std::string& message) {
    MessageBoxW(parent, widen(message).c_str(), L"SmartBudget - Error", MB_OK | MB_ICONERROR);
}

void warning(HWND parent, const std::string& message) {
    MessageBoxW(parent, widen(message).c_str(), L"SmartBudget - Warning", MB_OK | MB_ICONWARNING);
}

void info(HWND parent, const std::string& message) {
    MessageBoxW(parent, widen(message).c_str(), L"SmartBudget", MB_OK | MB_ICONINFORMATION);
}

std::wstring widen(const std::string& text) {
    if (text.empty()) return L"";
    int length = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0);
    std::wstring result(length, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), &result[0], length);
    return result;
}

std::string narrow(const std::wstring& text) {
    if (text.empty()) return "";
    int length = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string result(length, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), &result[0], length, nullptr, nullptr);
    return result;
}

}  // namespace Form
