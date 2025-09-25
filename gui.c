#include <windows.h>
#include <stdio.h>

#define ID_EDIT 1
#define ID_BTN0 10
#define ID_BTN1 11
#define ID_BTN2 12
#define ID_BTN3 13
#define ID_BTN4 14
#define ID_BTN5 15
#define ID_BTN6 16
#define ID_BTN7 17
#define ID_BTN8 18
#define ID_BTN9 19
#define ID_BTN_ADD 20
#define ID_BTN_SUB 21
#define ID_BTN_MUL 22
#define ID_BTN_DIV 23
#define ID_BTN_EQ  24
#define ID_BTN_CLR 25

HWND hEdit;
char buffer[256];
double num1 = 0, num2 = 0;
char op = 0;

void AppendText(HWND hwnd, const char* text) {
    strcat(buffer, text);
    SetWindowText(hwnd, buffer);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        hEdit = CreateWindow("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_RIGHT,
            20, 20, 240, 30, hwnd, (HMENU)ID_EDIT, NULL, NULL);

        int x = 20, y = 60, id = ID_BTN1;
        for (int i = 1; i <= 9; i++) {
            char text[2];
            sprintf(text, "%d", i);
            CreateWindow("BUTTON", text, WS_CHILD | WS_VISIBLE,
                x, y, 50, 50, hwnd, (HMENU)(ID_BTN0 + i), NULL, NULL);
            x += 60;
            if (i % 3 == 0) { x = 20; y += 60; }
        }
        CreateWindow("BUTTON", "0", WS_CHILD | WS_VISIBLE,
            80, y, 50, 50, hwnd, (HMENU)ID_BTN0, NULL, NULL);

        CreateWindow("BUTTON", "+", WS_CHILD | WS_VISIBLE,
            200, 60, 50, 50, hwnd, (HMENU)ID_BTN_ADD, NULL, NULL);
        CreateWindow("BUTTON", "-", WS_CHILD | WS_VISIBLE,
            200, 120, 50, 50, hwnd, (HMENU)ID_BTN_SUB, NULL, NULL);
        CreateWindow("BUTTON", "*", WS_CHILD | WS_VISIBLE,
            200, 180, 50, 50, hwnd, (HMENU)ID_BTN_MUL, NULL, NULL);
        CreateWindow("BUTTON", "/", WS_CHILD | WS_VISIBLE,
            200, 240, 50, 50, hwnd, (HMENU)ID_BTN_DIV, NULL, NULL);
        CreateWindow("BUTTON", "=", WS_CHILD | WS_VISIBLE,
            140, 240, 50, 50, hwnd, (HMENU)ID_BTN_EQ, NULL, NULL);
        CreateWindow("BUTTON", "C", WS_CHILD | WS_VISIBLE,
            20, 240, 50, 50, hwnd, (HMENU)ID_BTN_CLR, NULL, NULL);
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) >= ID_BTN0 && LOWORD(wParam) <= ID_BTN9) {
            char digit[2];
            sprintf(digit, "%d", LOWORD(wParam) - ID_BTN0);
            AppendText(hEdit, digit);
        }
        else if (LOWORD(wParam) == ID_BTN_ADD || LOWORD(wParam) == ID_BTN_SUB ||
            LOWORD(wParam) == ID_BTN_MUL || LOWORD(wParam) == ID_BTN_DIV) {
            num1 = atof(buffer);
            buffer[0] = '\0';
            SetWindowText(hEdit, buffer);
            if (LOWORD(wParam) == ID_BTN_ADD) op = '+';
            if (LOWORD(wParam) == ID_BTN_SUB) op = '-';
            if (LOWORD(wParam) == ID_BTN_MUL) op = '*';
            if (LOWORD(wParam) == ID_BTN_DIV) op = '/';
        }
        else if (LOWORD(wParam) == ID_BTN_EQ) {
            num2 = atof(buffer);
            double result = 0;
            if (op == '+') result = num1 + num2;
            if (op == '-') result = num1 - num2;
            if (op == '*') result = num1 * num2;
            if (op == '/') {
    if (num2 != 0) {
        result = num1 / num2;
    } else {
        MessageBox(hwnd, "Error: Division by Zero!", "Math Error", MB_OK | MB_ICONERROR);
        buffer[0] = '\0';   // clear the display
        SetWindowText(hEdit, buffer);
        num1 = num2 = 0; 
        op = 0;
        return 0;  // stop further processing
    }
}

            sprintf(buffer, "%g", result);
            SetWindowText(hEdit, buffer);
        }
        else if (LOWORD(wParam) == ID_BTN_CLR) {
            buffer[0] = '\0';
            SetWindowText(hEdit, buffer);
            num1 = num2 = 0; op = 0;
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow) {

    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CalcClass";

    RegisterClass(&wc);

    HWND hwnd = CreateWindow("CalcClass", "Basic Calculator",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 300, 400,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}
