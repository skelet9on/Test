#include "Page_Home.hpp"

#include "AppState.hpp"

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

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


    RECT leftRect =
    {
        contentX,
        100,
        contentX + (contentWidth / 2) - 10,
        clientRect.bottom - 40
    };


    RECT rightRect =
    {
        contentX + (contentWidth / 2) + 10,
        100,
        clientRect.right - 20,
        clientRect.bottom - 40
    };
    RECT rcLeft = leftRect;
    rcLeft.left += 10;
    rcLeft.top += 10;
    rcLeft.right -= 10;
    rcLeft.bottom -= 10;

    RECT rcRight = rightRect;
    rcRight.left += 10;
    rcRight.top += 10;
    rcRight.right -= 10;
    rcRight.bottom -= 10;

    DrawText(hdc,
        L"Welcome to Yellr\nYour all-in-one chat application!\nConnect instantly with everyone on your local network. Our lightweight C++ Win32 application lets you send messages quickly and securely to peers without any setup, no internet required. Simple, fast, and reliable LAN chat for work, gaming, or home networks.\n\n\n\n\n\n\n\n\n\n\n\nSource code of the project can be found on GitHub or by contacting us on platforms such as Discord and etc.",
        -1, &rcLeft, DT_WORDBREAK | DT_LEFT | DT_NOPREFIX);

    DrawText(hdc,
        L"Yellr Roadmap:\n\n"
        L"V 1.1 – Message Enhancements:\n"
        L"  - Message timestamps\n"
        L"  - Basic notification for new messages\n"
        L"\nV 1.3 – File Transfer:\n"
        L"  - Send small files over LAN\n"
        L"  - Drag & drop support in the chat window\n"
        L"\nV 1.4 – Images & Media:\n"
        L"  - Support for common formats: JPG, PNG, GIF\n"
        L"\nV 1.5 - Voice Channels:\n"
        L"  - Peer-to-peer voice chat (LAN only)",
        -1, &rcRight, DT_WORDBREAK | DT_LEFT | DT_NOPREFIX);

}
