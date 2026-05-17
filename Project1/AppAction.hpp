#pragma once
#include <Windows.h>

enum class UICommand {
    OpenHome,
    OpenSettings,
    OpenServers,

    ChangeUsername,
    ChangeServer,

    ToggleFullscreen,
    Exit
};

void DispatchUICommand(HWND hwnd, UICommand cmd);