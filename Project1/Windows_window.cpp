#include "Windows_window.hpp"

#include "AppAction.hpp"
#include "AppState.hpp"

#include "Page_Home.hpp"
#include "Page_Settings.hpp"
#include "Page_Servers.hpp"

#include "Config.hpp"
#include "Network.hpp"

#include <Windows.h>

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

#define ID_EXIT 301

#define IDC_ROOM_LIST      2001
#define IDC_CHAT_VIEW      2002
#define IDC_CHAT_INPUT     2003
#define IDC_SEND_BUTTON    2004
#define IDC_CREATE_BUTTON  2005
#define IDC_DELETE_BUTTON  2006
#define IDC_FIND_BUTTON    2007
#define IDC_ADD_IP_BUTTON  2008

struct SidebarButton
{
    RECT rect;

    UICommand command;

    const wchar_t* text;
};

static SidebarButton g_sidebarButtons[] =
{
    {{0, 0, 200, 50}, UICommand::OpenHome, L"Home"},
    {{0, 50, 200, 100}, UICommand::OpenSettings, L"Settings"},
    {{0, 100, 200, 150}, UICommand::OpenServers, L"Servers"},
};

void DrawSidebar(HDC hdc);

void DrawContent(HDC hdc);

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case MENU_HOME:
			g_appState.currentPage =
				AppPage::Home;

            InvalidateRect(hwnd, nullptr, TRUE);

            UpdateWindow(hwnd);

			SetFocus(hwnd);

            break;
        case MENU_SETTINGS:
			g_appState.currentPage =
				AppPage::Settings;

            InvalidateRect(hwnd, nullptr, TRUE);

            UpdateWindow(hwnd);

            SetFocus(hwnd);

            break;
		case MENU_SERVERS:
			g_appState.currentPage =
				AppPage::Servers;

			RefreshRoomList();
            RefreshChatMessages();

            InvalidateRect(hwnd, nullptr, TRUE);

            UpdateWindow(hwnd);

            SetFocus(hwnd);

			break;
		case MENU_HELP_HOST:
		{
			MessageBox(
				hwnd,
				L"1. Start Server_Manager.exe\n"
				L"2. Open port 5400\n"
                L"3. Connect using server's host IP",
                L"Hosting Help",
				MB_OK);
			break;
		}
		case MENU_HELP_ABOUT:
		{
			MessageBox(
				hwnd,
				L"LAN Chat Project\n"
				L"Win32 + TCP",
				L"About Yellr",
				MB_OK);
			break;
		}
		case MENU_EXIT:
        {
            PostQuitMessage(0);
            break;
        }
        case ID_EXIT:
        {
            DispatchUICommand(
                hwnd,
                UICommand::Exit);

            break;
        }

        // =========================
        // CREATE ROOM
        // =========================

        case IDC_CREATE_BUTTON:
        {
            CreateRoom(hwnd);

            break;
        }

        // =========================
        // DELETE ROOM
        // =========================

        case IDC_DELETE_BUTTON:
        {
            DeleteCurrentRoom();

            break;
        }

        // =========================
        // FIND ROOM
        // =========================

        case IDC_FIND_BUTTON:
        {
            FindRoom(hwnd);

            break;
        }

        // =========================
        // ADD IP
        // =========================

        case IDC_ADD_IP_BUTTON:
        {
            AddIPToCurrentRoom(hwnd);

            break;
        }

        // =========================
        // SEND MESSAGE
        // =========================

        case IDC_SEND_BUTTON:
        {
            if (selectedRoom >= 0)
            {
                if (!Connected())
                {
                    MessageBoxW(
                        hwnd,
                        L"Connection to the main server lost.",
                        L"Disconnected",
                        MB_OK | MB_ICONERROR);

                    break;
                }
                wchar_t buffer[512];

                GetWindowTextW(
                    GetDlgItem(
                        hwnd,
                        IDC_CHAT_INPUT),
                    buffer,
                    512);

                std::wstring ws(buffer);

                std::string text =
                    std::string(
                        ws.begin(),
                        ws.end());

                if (!text.empty())
                {
                    ChatMessage msg;

                    msg.sender =
                        g_appState
                        .settings
                        .username;

                    msg.text = text;
                    SendToServer(
                        "MSG|" +
						chatRooms[selectedRoom].roomName +
                        "|" +
                        msg.text);

                    SetWindowTextW(
                        GetDlgItem(
                            hwnd,
                            IDC_CHAT_INPUT),
                        L"");
                }
            }

            break;
        }

        // =========================
        // ROOM SELECTION
        // =========================

        case IDC_ROOM_LIST:
        {
            if (HIWORD(wParam) ==
                LBN_SELCHANGE)
            {
                int index =
                    (int)SendMessageW(
                        (HWND)lParam,
                        LB_GETCURSEL,
                        0,
                        0);

                selectedRoom = index;

                RefreshChatMessages();
            }

            break;
        }
        }

        return 0;
    }

    // =========================
    // ENTER TO SEND
    // =========================

    case WM_KEYDOWN:
    {
        if (g_appState.currentPage ==
            AppPage::Servers)
        {
            if (wParam == VK_RETURN)
            {
                SendMessage(
                    hwnd,
                    WM_COMMAND,
                    IDC_SEND_BUTTON,
                    0);
            }
        }

        return 0;
    }

    // =========================
    // MOUSE INPUT
    // =========================

    case WM_LBUTTONDOWN:
    {
        int x = LOWORD(lParam);

        int y = HIWORD(lParam);

        POINT pt =
        {
            x,
            y
        };

        // =========================
        // SIDEBAR BUTTONS
        // =========================

        for (const auto& btn :
            g_sidebarButtons)
        {
            if (PtInRect(
                &btn.rect,
                pt))
            {
                // Hide server controls first
                ShowServerPage(false);

                DispatchUICommand(
                    hwnd,
                    btn.command);

                // Re-show server page if needed
                if (btn.command ==
                    UICommand::OpenServers)
                {
                    InitializeServerPage(hwnd);

                    ShowServerPage(true);
                }

                InvalidateRect(
                    hwnd,
                    NULL,
                    TRUE);

                return 0;
            }
        }

        // =========================
        // SETTINGS PAGE CLICKS
        // =========================

        switch (g_appState.currentPage)
        {
        case AppPage::Settings:
        {
            HandleSettingsClick(x, y);

            break;
        }

        case AppPage::Servers:
        {
            HandleServersClick(
                hwnd,
                x,
                y);

            break;
        }
        }

        return 0;
    }

    // =========================
    // DRAWING
    // =========================

    case WM_PAINT:
    {
        PAINTSTRUCT ps;

        HDC hdc =
            BeginPaint(
                hwnd,
                &ps);

        FillRect(
            hdc,
            &ps.rcPaint,
            (HBRUSH)(
                COLOR_WINDOW + 1));

        DrawSidebar(hdc);

        DrawContent(hdc);

        EndPaint(
            hwnd,
            &ps);

        return 0;
    }

    // =========================
    // CLEANUP
    // =========================

    case WM_DESTROY:
    {
        DestroyServerPage();

        PostQuitMessage(0);

        return 0;
    }
    }

    return DefWindowProc(
        hwnd,
        msg,
        wParam,
        lParam);
}

// =====================================
// SIDEBAR DRAWING
// =====================================

void DrawSidebar(HDC hdc)
{
    RECT sidebar =
    {
        0,
        0,
        200,
        800
    };

    HBRUSH brush =
        CreateSolidBrush(
            RGB(40, 40, 40));

    FillRect(
        hdc,
        &sidebar,
        brush);

    DeleteObject(brush);

    SetBkMode(
        hdc,
        TRANSPARENT);

    SetTextColor(
        hdc,
        RGB(0, 0, 0));

    for (const auto& btn :
        g_sidebarButtons)
    {
        Rectangle(
            hdc,
            btn.rect.left,
            btn.rect.top,
            btn.rect.right,
            btn.rect.bottom);

        DrawTextW(
            hdc,
            btn.text,
            -1,
            (RECT*)&btn.rect,
            DT_CENTER |
            DT_VCENTER |
            DT_SINGLELINE);
    }
}

// =====================================
// PAGE CONTENT
// =====================================

void DrawContent(HDC hdc)
{
    switch (g_appState.currentPage)
    {
    case AppPage::Home:
    {
        DrawHomePage(hdc);

        break;
    }

    case AppPage::Settings:
    {
        DrawSettingsPage(hdc);

        break;
    }

    case AppPage::Servers:
    {
        DrawServersPage(hdc);

        break;
    }
    }
}

// =====================================
// APPLICATION START
// =====================================

int RunWIN32App()
{
    HINSTANCE hInstance =
        GetModuleHandle(NULL);

    const wchar_t CLASS_NAME[] =
        L"MyWindow";

    WNDCLASS wc{};

    wc.lpfnWndProc =
        WindowProc;

    wc.hInstance =
        hInstance;

    wc.lpszClassName =
        CLASS_NAME;

    wc.hCursor =
        LoadCursor(
            NULL,
            IDC_ARROW);

    wc.hbrBackground =
        (HBRUSH)(
            COLOR_WINDOW + 1);

    RegisterClass(&wc);

    HWND hwnd =
        CreateWindowExW(
            0,
            CLASS_NAME,
            L"Yellr V 1.0.6",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            1000,
            700,
            NULL,
            NULL,
            hInstance,
            NULL);

    if (!hwnd)
    {
        return -1;
    }

    InitializeServerPage(hwnd);

	CreateMainMenu(hwnd);

    ShowWindow(
        hwnd,
        SW_SHOW);

    UpdateWindow(hwnd);

    MSG msg{};


    while (GetMessage(
        &msg,
        NULL,
        0,
        0))
    {
        TranslateMessage(&msg);

        DispatchMessage(&msg);
    }

}