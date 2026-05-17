#include "Config.hpp"

#include "AppState.hpp"

#include <fstream>
#include <sstream>

void SaveConfig()
{
    std::ofstream file("Config.txt");

    if (!file.is_open())
        return;

    file << g_appState.settings.username << "\n";

    file << g_appState.settings.server << "\n";

    file << g_appState.settings.fullscreen << "\n";

    file.close();
}

void LoadConfig()
{
    std::ifstream file("Config.txt");

    if (!file.is_open())
        return;

    std::getline(
        file,
        g_appState.settings.username);

    std::getline(
        file,
        g_appState.settings.server);

    file >> g_appState.settings.fullscreen;

    file.close();
}

void SaveRooms()
{
    std::ofstream file("Rooms.txt");

    if (!file.is_open())
        return;

    for (const auto& room : chatRooms)
    {
        file << "[ROOM]\n";

        file << room.roomName << "\n";

        file << (int)room.type << "\n";

        file << room.maxUsers << "\n";

        // SAVE IPS
        file << room.allowedIPs.size() << "\n";

        for (const auto& ip : room.allowedIPs)
        {
            file << ip << "\n";
        }

        // SAVE MESSAGES
        file << room.messages.size() << "\n";

        for (const auto& msg : room.messages)
        {
            file << msg.sender << "\n";

            file << msg.text << "\n";
        }
    }

    file.close();
}

void LoadRooms()
{
    chatRooms.clear();

    std::ifstream file("Rooms.txt");

    if (!file.is_open())
        return;

    std::string line;

    while (std::getline(file, line))
    {
        if (line != "[ROOM]")
            continue;

        ChatRoom room;

        // ROOM NAME
        std::getline(file, room.roomName);

        // TYPE
        std::getline(file, line);
        room.type = (ServerType)std::stoi(line);

        // MAX USERS
        std::getline(file, line);
        room.maxUsers = std::stoi(line);

        // LOAD IPS
        std::getline(file, line);

        int ipCount = std::stoi(line);

        for (int i = 0; i < ipCount; i++)
        {
            std::string ip;

            std::getline(file, ip);

            room.allowedIPs.push_back(ip);
        }

        // LOAD MESSAGES
        std::getline(file, line);

        int msgCount = std::stoi(line);

        for (int i = 0; i < msgCount; i++)
        {
            ChatMessage msg;

            std::getline(file, msg.sender);

            std::getline(file, msg.text);

            room.messages.push_back(msg);
        }

        chatRooms.push_back(room);
    }

    file.close();
}