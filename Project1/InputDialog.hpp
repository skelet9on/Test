#pragma once
#include <Windows.h>
#include <string>

std::string ShowInputDialog(
    HINSTANCE hInstance,
    HWND parent,
    const wchar_t* title,
    const std::string& currentText,
    const std::string& defaultValue);