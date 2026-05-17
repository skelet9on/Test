#include "Page_Home.hpp"

#include "AppState.hpp"

void DrawSectionBox(
    HDC hdc,
    RECT rect,
    const wchar_t* text)
{
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(0, 0, 0));

    Rectangle(
        hdc,
        rect.left,
        rect.top,
        rect.right,
        rect.bottom);

    RECT textRect = rect;

    DrawText(
        hdc,
        text,
        -1,
        &textRect,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void DrawHomePage(HDC hdc)
{
    RECT clientRect;

    GetClientRect(GetActiveWindow(), &clientRect);

    int sidebarWidth = 200;

    int contentX = sidebarWidth + 20;

    int contentWidth =
        clientRect.right - contentX - 20;

    // ---- ACCOUNT INFO (TOP RIGHT) ----

    std::wstring username =
        L"User: " +
        std::wstring(
            g_appState.settings.username.begin(),
            g_appState.settings.username.end());

    RECT accountRect =
    {
        clientRect.right - 250,
        20,
        clientRect.right - 20,
        60
    };

    Rectangle(
        hdc,
        accountRect.left,
        accountRect.top,
        accountRect.right,
        accountRect.bottom);

    DrawText(
        hdc,
        username.c_str(),
        -1,
        &accountRect,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // ---- LEFT PANEL ----

    RECT leftRect =
    {
        contentX,
        100,
        contentX + (contentWidth / 2) - 10,
        clientRect.bottom - 40
    };

    // ---- RIGHT PANEL ----

    RECT rightRect =
    {
        contentX + (contentWidth / 2) + 10,
        100,
        clientRect.right - 20,
        clientRect.bottom - 40
    };

    DrawSectionBox(hdc, leftRect, L"Info1");

    DrawSectionBox(hdc, rightRect, L"Info2");
}