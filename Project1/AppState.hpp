#pragma once

#include <string>
#include <vector>

#include "Chat.hpp"

enum class AppPage
{
    Home,
    Settings,
    Servers
};

struct AppSettings
{
    std::string username = "Guest";

    std::string password;

    std::string server = "localhost";

    bool fullscreen = false;
};

struct WindowState
{
    bool fullscreen = false;
};

struct AppState
{
    AppPage currentPage = AppPage::Home;

    AppSettings settings;

    WindowState window;
};

extern AppState g_appState;

extern std::vector<ChatRoom> chatRooms;

extern int selectedRoom;

extern std::string pendingChatMessage;

extern ServerType currentServerType;