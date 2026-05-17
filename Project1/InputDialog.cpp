#include "InputDialog.hpp"

#include <Windows.h>

static std::string g_result;

static std::string g_defaultValue;

LRESULT CALLBACK InputProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    static HWND hEdit;

    switch (msg)
    {
    case WM_CREATE:
    {
        CreateWindowW(
            L"STATIC",
            L"Enter value:",
            WS_VISIBLE | WS_CHILD,
            10,
            10,
            260,
            20,
            hwnd,
            NULL,
            NULL,
            NULL);

        std::wstring current =
            std::wstring(
                g_result.begin(),
                g_result.end());

        hEdit = CreateWindowW(
            L"EDIT",
            current.c_str(),
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_AUTOHSCROLL,
            10,
            40,
            260,
            25,
            hwnd,
            NULL,
            NULL,
            NULL);

        CreateWindowW(
            L"BUTTON",
            L"OK",
            WS_VISIBLE | WS_CHILD,
            100,
            80,
            80,
            30,
            hwnd,
            (HMENU)1,
            NULL,
            NULL);

        CreateWindowW(
            L"BUTTON",
            L"Default",
            WS_VISIBLE | WS_CHILD,
            190,
            80,
            80,
            30,
            hwnd,
            (HMENU)2,
            NULL,
            NULL);

        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == 1)
        {
            wchar_t buffer[256];

            GetWindowTextW(
                hEdit,
                buffer,
                256);

            std::wstring ws(buffer);

            g_result =
                std::string(
                    ws.begin(),
                    ws.end());

            DestroyWindow(hwnd);
        }

        else if (LOWORD(wParam) == 2)
        {
            g_result = g_defaultValue;

            DestroyWindow(hwnd);
        }

        break;
    }

    case WM_DESTROY:
    {
        break;
    }
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

std::string ShowInputDialog(
    HINSTANCE hInstance,
    HWND parent,
    const wchar_t* title,
    const std::string& currentText,
    const std::string& defaultValue)
{
    g_result.clear();

    g_result = currentText;
	g_defaultValue = defaultValue;

    const wchar_t CLASS_NAME[] = L"InputDialogClass";

    WNDCLASS wc{};
    wc.lpfnWndProc = InputProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowExW(
        WS_EX_DLGMODALFRAME,
        CLASS_NAME,
        title,
        WS_OVERLAPPED |
        WS_CAPTION |
        WS_SYSMENU,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        300,
        160,
        parent,
        NULL,
        hInstance,
        NULL);

    ShowWindow(hwnd, SW_SHOW);

    MSG msg{};

    while (IsWindow(hwnd) &&
        GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return g_result;
}