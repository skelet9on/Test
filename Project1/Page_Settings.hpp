#pragma once

#include <Windows.h>

void DrawSettingsPage(HDC hdc);

bool HandleSettingsClick(int mouseX, int mouseY);

bool HandleServersChar(HWND hwnd, WPARAM wParam);

bool HandleServersKeyDown(HWND hwnd, WPARAM wParam);