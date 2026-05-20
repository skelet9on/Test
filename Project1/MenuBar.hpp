#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

enum MenuCommands {
	MENU_HOME = 1000,
	MENU_SETTINGS,
	MENU_SERVERS,
	MENU_HELP_HOST,
	MENU_HELP_ABOUT,
	MENU_EXIT
};


void CreateMainMenu(HWND hwnd);