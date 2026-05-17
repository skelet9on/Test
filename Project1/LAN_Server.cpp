#include "LAN_Server.hpp"

#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

static SOCKET g_serverSocket;

void StartLANServer()
{
    g_serverSocket =
        socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};

    addr.sin_family = AF_INET;

    addr.sin_port = htons(54000);

    addr.sin_addr.s_addr = INADDR_ANY;

    bind(
        g_serverSocket,
        (sockaddr*)&addr,
        sizeof(addr));

    listen(g_serverSocket, SOMAXCONN);
}

void StopLANServer()
{
    closesocket(g_serverSocket);
}