#include "Page_Servers.hpp"

#include "AppState.hpp"

#include "InputDialog.hpp"

#include "Config.hpp"

#include "Network.hpp"

#include <Windows.h>

#define IDC_ROOM_LIST      2001
#define IDC_CHAT_VIEW      2002
#define IDC_CHAT_INPUT     2003
#define IDC_SEND_BUTTON    2004
#define IDC_CREATE_BUTTON  2005
#define IDC_DELETE_BUTTON  2006
#define IDC_FIND_BUTTON    2007
#define IDC_ADD_IP_BUTTON  2008

static HWND g_roomList = NULL;

static HWND g_chatView = NULL;

static HWND g_chatInput = NULL;

static HWND g_sendButton = NULL;

static HWND g_createButton = NULL;

static HWND g_deleteButton = NULL;

static HWND g_findButton = NULL;

static HWND g_addIPButton = NULL;

static bool g_initialized = false;

void ShowServerPage(bool show)
{
    int cmd =
        show ? SW_SHOW : SW_HIDE;

    ShowWindow(g_roomList, cmd);

    ShowWindow(g_chatView, cmd);

    ShowWindow(g_chatInput, cmd);

    ShowWindow(g_sendButton, cmd);

    ShowWindow(g_createButton, cmd);

    ShowWindow(g_deleteButton, cmd);

    ShowWindow(g_findButton, cmd);

    ShowWindow(g_addIPButton, cmd);
}

void RefreshRoomList()
{
    SendMessageW(
        g_roomList,
        LB_RESETCONTENT,
        0,
        0);

    for (const auto& room :
        chatRooms)
    {
        std::wstring ws =
            std::wstring(
                room.roomName.begin(),
                room.roomName.end());

        SendMessageW(
            g_roomList,
            LB_ADDSTRING,
            0,
            (LPARAM)ws.c_str());
    }
}

void RefreshChatMessages()
{
    SetWindowTextW(
        g_chatView,
        L"");

    if (selectedRoom < 0)
        return;

    std::wstring output;

    for (const auto& msg :
        chatRooms[selectedRoom].messages)
    {
        std::string line =
            msg.sender +
            ": " +
            msg.text +
            "\r\n";

        output +=
            std::wstring(
                line.begin(),
                line.end());
    }

    SetWindowTextW(
        g_chatView,
        output.c_str());
}

void CreateRoom(HWND hwnd)
{
    std::string roomName =
        ShowInputDialog(
            GetModuleHandle(NULL),
            hwnd,
            L"Create Room",
            "",
            "MyRoom");

    if (roomName.empty())
        return;

    ChatRoom room;

    room.roomName = roomName;

    room.type = ServerType::Local;

    chatRooms.push_back(room);
    SendToServer(
        "CREATE_ROOM|" +
        roomName);

    SaveRooms();

    RefreshRoomList();
}

void DeleteCurrentRoom()
{
    if (selectedRoom < 0)
        return;

    chatRooms.erase(
        chatRooms.begin() +
        selectedRoom);

    selectedRoom = -1;

    SaveRooms();

    RefreshRoomList();

    RefreshChatMessages();
}

void FindRoom(HWND hwnd)
{
    std::string roomName =
        ShowInputDialog(
            GetModuleHandle(NULL),
            hwnd,
            L"Find Room",
            "",
            "");

    if (roomName.empty())
        return;

    for (size_t i = 0;
        i < chatRooms.size();
        i++)
    {
        if (chatRooms[i].roomName ==
            roomName)
        {
            selectedRoom = (int)i;

            RefreshChatMessages();

            break;
        }
    }
}

void AddIPToCurrentRoom(HWND hwnd)
{
    if (selectedRoom < 0)
        return;

    std::string ip =
        ShowInputDialog(
            GetModuleHandle(NULL),
            hwnd,
            L"Add User IP",
            "",
            "192.168.0.1");

    if (ip.empty())
        return;

    chatRooms[selectedRoom]
        .allowedIPs
            .push_back(ip);
        SendToServer(
            "ADD_IP|" +
            ip);
}

void InitializeServerPage(HWND hwnd)
{
    if (g_initialized)
        return;

    g_roomList =
        CreateWindowW(
            L"LISTBOX",
            NULL,
            WS_CHILD |
            WS_BORDER |
            WS_VSCROLL |
            LBS_NOTIFY,
            220,
            50,
            250,
            500,
            hwnd,
            (HMENU)IDC_ROOM_LIST,
            NULL,
            NULL);

    g_chatView =
        CreateWindowW(
            L"EDIT",
            NULL,
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_AUTOVSCROLL |
            ES_READONLY |
            WS_VSCROLL,
            500,
            50,
            450,
            450,
            hwnd,
            (HMENU)IDC_CHAT_VIEW,
            NULL,
            NULL);

    g_chatInput =
        CreateWindowW(
            L"EDIT",
            NULL,
            WS_CHILD |
            WS_BORDER |
            ES_AUTOHSCROLL,
            500,
            520,
            350,
            30,
            hwnd,
            (HMENU)IDC_CHAT_INPUT,
            NULL,
            NULL);

    g_sendButton =
        CreateWindowW(
            L"BUTTON",
            L"Send",
            WS_CHILD | WS_VISIBLE,
            860,
            520,
            90,
            30,
            hwnd,
            (HMENU)IDC_SEND_BUTTON,
            NULL,
            NULL);

    g_createButton =
        CreateWindowW(
            L"BUTTON",
            L"Create",
            WS_CHILD | WS_VISIBLE,
            220,
            570,
            75,
            30,
            hwnd,
            (HMENU)IDC_CREATE_BUTTON,
            NULL,
            NULL);

    g_deleteButton =
        CreateWindowW(
            L"BUTTON",
            L"Delete",
            WS_CHILD | WS_VISIBLE,
            305,
            570,
            75,
            30,
            hwnd,
            (HMENU)IDC_DELETE_BUTTON,
            NULL,
            NULL);

    g_findButton =
        CreateWindowW(
            L"BUTTON",
            L"Find",
            WS_CHILD | WS_VISIBLE,
            390,
            570,
            75,
            30,
            hwnd,
            (HMENU)IDC_FIND_BUTTON,
            NULL,
            NULL);

    g_addIPButton =
        CreateWindowW(
            L"BUTTON",
            L"Add By IP",
            WS_CHILD | WS_VISIBLE,
            500,
            570,
            120,
            30,
            hwnd,
            (HMENU)IDC_ADD_IP_BUTTON,
            NULL,
            NULL);

    g_initialized = true;

    ShowServerPage(false);

    RefreshRoomList();
}

void DestroyServerPage()
{
    DestroyWindow(g_roomList);

    DestroyWindow(g_chatView);

    DestroyWindow(g_chatInput);

    DestroyWindow(g_sendButton);

    DestroyWindow(g_createButton);

    DestroyWindow(g_deleteButton);

    DestroyWindow(g_findButton);

    DestroyWindow(g_addIPButton);
}

void DrawServersPage(HDC hdc)
{
    SetBkMode(hdc, TRANSPARENT);

    SetTextColor(
        hdc,
        RGB(0, 0, 0));

    TextOutW(
        hdc,
        220,
        20,
        L"Rooms",
        5);

    TextOutW(
        hdc,
        500,
        20,
        L"Chat",
        4);
}

bool HandleServersClick(HWND hwnd, int mouseX, int mouseY)
{
    return false;
}