#include "Network.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

static SOCKET sock = INVALID_SOCKET;
static bool connected = false;

bool Connected()
{
    return connected;
}

bool Connect(const std::string& ip, int port)
{
    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        connected = false;
        return false;
    }

    connected = true;
    return true;
}

void SendToServer(const std::string& msg)
{
    if (!connected) return;

    send(sock, msg.c_str(), (int)msg.size(), 0);
}

void RecvLoop()
{
    char buffer[1024];

    while (connected)
    {
        ZeroMemory(buffer, 1024);

        int bytes = recv(sock, buffer, 1024, 0);

        if (bytes <= 0)
        {
            connected = false;
            std::cout << "SERVER DISCONNECTED\n";
            break;
        }

        std::cout << "MSG: " << std::string(buffer, bytes) << "\n";
    }
}

void StartRecv()
{
    std::thread(RecvLoop).detach();
}