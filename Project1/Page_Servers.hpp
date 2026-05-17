#pragma once

#include <Windows.h>

void InitializeServerPage(HWND hwnd);

void DestroyServerPage();

void ShowServerPage(bool show);

void DrawServersPage(HDC hdc);

void RefreshRoomList();

void RefreshChatMessages();

void CreateRoom(HWND hwnd);

void DeleteCurrentRoom();

void FindRoom(HWND hwnd);

void AddIPToCurrentRoom(HWND hwnd);

bool HandleServersClick(HWND hwnd, int mouseX, int mouseY);