#include "AppAction.hpp"

#include "AppState.hpp"

#include "InputDialog.hpp"

#include "Config.hpp"

#include <Windows.h>

static RECT g_windowRect{};

static DWORD g_windowStyle{};

static void ToggleFullscreen(HWND hwnd)
{
    if (!g_appState.window.fullscreen)
    {
        g_windowStyle =
            GetWindowLong(hwnd, GWL_STYLE);

        GetWindowRect(hwnd, &g_windowRect);

        SetWindowLong(
            hwnd,
            GWL_STYLE,
            WS_POPUP | WS_VISIBLE);

        int width =
            GetSystemMetrics(SM_CXSCREEN);

        int height =
            GetSystemMetrics(SM_CYSCREEN);

        SetWindowPos(
            hwnd,
            HWND_TOP,
            0,
            0,
            width,
            height,
            SWP_FRAMECHANGED);

        g_appState.window.fullscreen = true;
    }
    else
    {
        SetWindowLong(
            hwnd,
            GWL_STYLE,
            g_windowStyle);

        SetWindowPos(
            hwnd,
            NULL,
            g_windowRect.left,
            g_windowRect.top,
            g_windowRect.right - g_windowRect.left,
            g_windowRect.bottom - g_windowRect.top,
            SWP_FRAMECHANGED);

        g_appState.window.fullscreen = false;
    }

    InvalidateRect(hwnd, NULL, TRUE);
}

void DispatchUICommand(HWND hwnd, UICommand cmd)
{
    switch (cmd)
    {
    case UICommand::OpenHome:
        g_appState.currentPage = AppPage::Home;
        InvalidateRect(hwnd, NULL, TRUE);
        break;

    case UICommand::OpenSettings:
        g_appState.currentPage = AppPage::Settings;
        InvalidateRect(hwnd, NULL, TRUE);
        break;

    case UICommand::OpenServers:
        g_appState.currentPage = AppPage::Servers;
        InvalidateRect(hwnd, NULL, TRUE);
        break;

    case UICommand::ChangeUsername:
    {
        std::string result =
            ShowInputDialog(
                GetModuleHandle(NULL),
                hwnd,
                L"Change Username",
                g_appState.settings.username,
                "Guest");

        if (!result.empty())
        {
            g_appState.settings.username = result;

            SaveConfig();
        }

        InvalidateRect(hwnd, NULL, TRUE);
        break;
    }

    case UICommand::ChangeServer:
    {
        std::string result =
            ShowInputDialog(
                GetModuleHandle(NULL),
                hwnd,
                L"Change Server",
                g_appState.settings.server,
                "192.128.100.1");

        if (!result.empty())
        {
            g_appState.settings.server = result;

            SaveConfig();
        }

        InvalidateRect(hwnd, NULL, TRUE);
        break;
    }

    case UICommand::ToggleFullscreen:
		SaveConfig();
        ToggleFullscreen(hwnd);
        break;

    case UICommand::Exit:
        DestroyWindow(hwnd);
        break;
    }
}