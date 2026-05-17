#include "Page_Settings.hpp"

#include "AppState.hpp"
#include "AppAction.hpp"

struct UIButton
{
    RECT rect;

    UICommand command;

    const wchar_t* text;
};

static UIButton g_settingButtons[] =
{
    {{220, 80, 400, 120}, UICommand::ChangeUsername, L"Username"},
    {{220, 130, 400, 170}, UICommand::ToggleFullscreen, L"Fullscreen"},
    {{220, 180, 400, 220}, UICommand::ChangeServer, L"Server"},
};

void DrawButton(HDC hdc, const UIButton& btn)
{
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(0, 0, 0));

    Rectangle(
        hdc,
        btn.rect.left,
        btn.rect.top,
        btn.rect.right,
        btn.rect.bottom);

    RECT textRect = btn.rect;

    DrawText(
        hdc,
        btn.text,
        -1,
        &textRect,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void DrawSettingsPage(HDC hdc)
{
    RECT clientRect;

    GetClientRect(GetActiveWindow(), &clientRect);

    int sidebarWidth = 220;

    RECT menuRect =
    {
        sidebarWidth,
        20,
        sidebarWidth + 220,
        clientRect.bottom - 20
    };

    RECT contentRect =
    {
        sidebarWidth + 240,
        20,
        clientRect.right - 20,
        clientRect.bottom - 20
    };

    Rectangle(
        hdc,
        menuRect.left,
        menuRect.top,
        menuRect.right,
        menuRect.bottom);

    Rectangle(
        hdc,
        contentRect.left,
        contentRect.top,
        contentRect.right,
        contentRect.bottom);

    DrawText(
        hdc,
        L"SETTINGS MENU",
        -1,
        &menuRect,
        DT_TOP | DT_CENTER);

    DrawText(
        hdc,
        L"SETTINGS CONTENT",
        -1,
        &contentRect,
        DT_TOP | DT_CENTER);

    for (const auto& btn : g_settingButtons)
    {
        DrawButton(hdc, btn);
    }

    // ---- SETTINGS INFO ----

    std::wstring username =
        L"Username: " +
        std::wstring(
            g_appState.settings.username.begin(),
            g_appState.settings.username.end());

    TextOut(
        hdc,
        sidebarWidth + 260,
        80,
        username.c_str(),
        static_cast<int>(username.size()));

    std::wstring server =
        L"Server: " +
        std::wstring(
            g_appState.settings.server.begin(),
            g_appState.settings.server.end());

    TextOut(
        hdc,
        sidebarWidth + 260,
        130,
        server.c_str(),
        static_cast<int>(server.size()));
}

bool HandleSettingsClick(int mouseX, int mouseY)
{
    POINT pt = { mouseX, mouseY };

    for (const auto& btn : g_settingButtons)
    {
        if (PtInRect(&btn.rect, pt))
        {
            DispatchUICommand(
                GetActiveWindow(),
                btn.command);

            return true;
        }
    }

    return false;
}