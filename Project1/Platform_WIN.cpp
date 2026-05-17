#include "Platform.hpp"

#ifdef PLATFORM_WINDOWS
#define WIN32_LEAN_AND_MEAN
#include <WinSock2.h>
#include <Windows.h>
#pragma comment(lib, "ws2_32.lib")

void Platform::init() {
	WSADATA wsa;
	WSAStartup(MAKEWORD(2, 2), &wsa);
}

void Platform::shutdown() {
	WSACleanup();
}

#endif

