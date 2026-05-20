#include <winsock2.h>
#include <ws2tcpip.h>

#include "Network.hpp"

#include "AppState.hpp"
#include "Config.hpp"
#include "Page_Servers.hpp"

#include <thread>
#include <iostream>
#include <sstream>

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

    inet_pton(
        AF_INET,
        ip.c_str(),
        &addr.sin_addr);

    if (connect(
        sock,
        (sockaddr*)&addr,
        sizeof(addr)) == SOCKET_ERROR)
    {
        connected = false;

        return false;
    }

    connected = true;

    // =========================
    // LOGIN AFTER CONNECT
    // =========================

    SendToServer(
        "LOGIN|" +
        g_appState.settings.username);

    return true;
}

void SendToServer(const std::string& msg)
{
    if (!connected)
        return;

    std::string finalMsg =
        msg + "\n";

    send(
        sock,
        finalMsg.c_str(),
        (int)finalMsg.size(),
        0);
}

void HandlePacket(const std::string& packet)
{
    std::stringstream ss(packet);

    std::string cmd;

    std::getline(ss, cmd, '|');

    // =========================
    // LOGIN OK
    // =========================

    if (cmd == "LOGIN_OK")
    {
        std::string username;

        std::getline(ss, username);

        g_appState.settings.username =
            username;

        SaveConfig();

        std::cout
            << "Logged as: "
            << username
            << "\n";
    }

    // =========================
    // ROOM CREATED
    // =========================

    else if (cmd == "ROOM_CREATED")
    {
        std::string roomName;

        std::getline(ss, roomName);

        bool exists = false;

        for (const auto& room : chatRooms)
        {
            if (room.roomName == roomName)
            {
                exists = true;
                break;
            }
        }

        if (!exists)
        {
            ChatRoom room;

            room.roomName = roomName;

            room.type = ServerType::Dedicated;

            chatRooms.push_back(room);

            RefreshRoomList();

            SaveRooms();
        }
    }

    // =========================
	//  ROOM DELETED
    // =========================

	else if (cmd == "ROOM_DELETED")
	{
		std::string roomName;
		std::getline(ss, roomName);
		for (size_t i = 0;
			i < chatRooms.size();
			i++)
		{
			if (chatRooms[i].roomName ==
				roomName)
			{
				chatRooms.erase(
					chatRooms.begin() + i);
				SaveRooms();
                RefreshRoomList();
				RefreshChatMessages();
				break;
			}
		}
	}

    // =========================
    // CHAT MESSAGE
    // =========================

    else if (cmd == "MSG")
    {
        std::string roomName;

        std::string sender;

        std::string text;

        std::getline(ss, roomName, '|');

        std::getline(ss, sender, '|');

        std::getline(ss, text);

        for (auto& room : chatRooms)
        {
            if (room.roomName == roomName)
            {
                ChatMessage msg;

                msg.sender = sender;

                msg.text = text;

                room.messages.push_back(msg);

                RefreshChatMessages();

                SaveRooms();

                break;
            }
        }

        std::cout
            << "[" << roomName << "] "
            << sender
            << ": "
            << text
            << "\n";
    }
}

void RecvLoop()
{
    char buffer[1024];

    std::string pending;

    while (connected)
    {
        ZeroMemory(buffer, 1024);

        int bytes =
            recv(
                sock,
                buffer,
                1024,
                0);

        if (bytes <= 0)
        {
            connected = false;

            std::cout
                << "Disconnected.\n";

            break;
        }

        pending +=
            std::string(buffer, bytes);

        size_t pos;

        while ((pos = pending.find('\n')) != std::string::npos)
        {
            std::string packet =
                pending.substr(0, pos);

            pending.erase(0, pos + 1);

            if (!packet.empty())
            {
                HandlePacket(packet);
            }
        }
    }
}

void StartRecv()
{
    std::thread(RecvLoop).detach();
}