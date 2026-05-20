#include "MenuBar.hpp"
#include "AppState.hpp"

void CreateMainMenu(HWND hwnd) {
	HMENU hMenuBar = CreateMenu();
	HMENU hNavigation = CreatePopupMenu();

	AppendMenu(
		hNavigation,
		MF_STRING,
		MENU_HOME,
		L"Home");
	
	AppendMenu(
		hNavigation,
		MF_STRING,
		MENU_SETTINGS,
		L"Settings");

	AppendMenu(
		hNavigation,
		MF_STRING,
		MENU_SERVERS,
		L"Servers");

	AppendMenu(
		hMenuBar,
		MF_POPUP,
		(UINT_PTR)hNavigation,
		L"Navigation");

	HMENU hHelp = CreatePopupMenu();

	AppendMenu(
		hHelp,
		MF_STRING,
		MENU_HELP_HOST,
		L"How to host?");

	AppendMenu(
		hHelp,
		MF_STRING,
		MENU_HELP_ABOUT,
		L"About");

	AppendMenu(
		hMenuBar,
		MF_POPUP,
		(UINT_PTR)hHelp,
		L"Help");

	AppendMenu(
		hMenuBar,
		MF_STRING,
		MENU_EXIT,
		L"Exit");

	SetMenu(
		hwnd,
		hMenuBar);
}