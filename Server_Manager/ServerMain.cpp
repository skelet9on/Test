#include <winsock2.h>
#include <ws2tcpip.h>

#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>

#pragma comment(lib, "ws2_32.lib")

namespace fs = std::filesystem;

std::vector<SOCKET> clients;

SOCKET g_serverSocket = INVALID_SOCKET;

std::atomic<bool> g_serverRunning = false;

std::atomic<bool> g_programRunning = true;

const std::string ROOM_FOLDER = "Rooms/";

void Broadcast(const std::string& msg)
{
    for (SOCKET client : clients)
    {
        send(
            client,
            msg.c_str(),
            (int)msg.size(),
            0);
    }
}

void EnsureRoomFolder()
{
    if (!fs::exists(ROOM_FOLDER))
    {
        fs::create_directory(ROOM_FOLDER);
    }
}

bool RoomExists(const std::string& roomName)
{
    return fs::exists(
        ROOM_FOLDER + roomName);
}

void CreateRoomFiles(
    const std::string& roomName,
    const std::string& hostIP)
{
    std::string roomPath =
        ROOM_FOLDER + roomName;

    fs::create_directory(roomPath);

    // ROOM INFO
    std::ofstream roomFile(
        roomPath + "/room.txt");

    roomFile
        << "NAME=" << roomName << "\n";

    roomFile
        << "HOST_IP=" << hostIP << "\n";

    roomFile
        << "MAX_USERS=8\n";

    roomFile.close();

    // EMPTY MESSAGE FILE
    std::ofstream messages(
        roomPath + "/messages.txt");

    messages.close();

    std::cout
        << "[SERVER] Room created: "
        << roomName
        << "\n";
}

std::string GetRoomHostIP(
    const std::string& roomName)
{
    std::ifstream file(
        ROOM_FOLDER +
        roomName +
        "/room.txt");

    std::string line;

    while (std::getline(file, line))
    {
        if (line.find("HOST_IP=") == 0)
        {
            return line.substr(8);
        }
    }

    return "";
}

void DeleteRoom(const std::string& roomName)
{
    std::string roomPath =
        ROOM_FOLDER + roomName;

    if (!fs::exists(roomPath))
    {
        std::cout
            << "[SERVER] Room does not exist.\n";

        return;
    }

    std::error_code ec;

    uintmax_t removed =
        fs::remove_all(roomPath, ec);

    if (ec)
    {
        std::cout
            << "[SERVER] Failed to delete room: "
            << ec.message()
            << "\n";

        return;
    }

    std::cout
        << "[SERVER] Room deleted. Removed "
        << removed
        << " files/folders.\n";
}

void SaveMessage(
    const std::string& roomName,
    const std::string& sender,
    const std::string& text)
{
    std::ofstream file(
        ROOM_FOLDER +
        roomName +
        "/messages.txt",
        std::ios::app);

    file
        << sender
        << "|"
        << text
        << "\n";

    file.close();
}

std::string GetClientIP(sockaddr_in& addr)
{
    char ip[INET_ADDRSTRLEN];

    inet_ntop(
        AF_INET,
        &addr.sin_addr,
        ip,
        sizeof(ip));

    return ip;
}

void HandlePacket(
    const std::string& packet,
    const std::string& clientIP)
{
    std::stringstream ss(packet);

    std::string cmd;

    std::getline(ss, cmd, '|');

    // =====================
    // CREATE ROOM
    // =====================

    if (cmd == "CREATE_ROOM")
    {
        std::string roomName;

        std::getline(ss, roomName);

        if (!RoomExists(roomName))
        {
            CreateRoomFiles(
                roomName,
                clientIP);

            Broadcast(
                "ROOM_CREATED|" +
                roomName);
        }
    }

    // =====================
    // DELETE ROOM
    // =====================

    else if (cmd == "DELETE_ROOM")
    {
        std::string roomName;

        std::getline(ss, roomName);

        if (!RoomExists(roomName))
            return;

        std::string hostIP =
            GetRoomHostIP(roomName);

        if (hostIP == clientIP)
        {
            DeleteRoom(roomName);

            Broadcast(
                "ROOM_DELETED|" +
                roomName);
        }
        else
        {
            std::cout
                << "[SERVER] Deletion denied.\n";
        }
    }

    // =====================
    // CHAT MESSAGE
    // =====================

    else if (cmd == "MSG")
    {
        std::string roomName;

        std::string sender;

        std::string text;

        std::getline(ss, roomName, '|');

        std::getline(ss, sender, '|');

        std::getline(ss, text);

        SaveMessage(
            roomName,
            sender,
            text);

        Broadcast(packet);

        std::cout
            << "[" << roomName << "] "
            << sender
            << ": "
            << text
            << "\n";
    }
}

void ClientThread(
    SOCKET client,
    sockaddr_in clientAddr)
{
    std::string clientIP =
        GetClientIP(clientAddr);

    std::cout
        << "[SERVER] Client IP: "
        << clientIP
        << "\n";

    char buffer[1024];

    while (g_serverRunning)
    {
        ZeroMemory(buffer, 1024);

        int bytes =
            recv(
                client,
                buffer,
                1024,
                0);

        if (bytes <= 0)
        {
            std::cout
                << "[SERVER] Client disconnected.\n";

            closesocket(client);

            break;
        }

        std::string msg(buffer, bytes);

        HandlePacket(
            msg,
            clientIP);
    }
}

bool StartServer()
{
    if (g_serverRunning)
        return false;

    EnsureRoomFolder();

    g_serverSocket =
        socket(AF_INET, SOCK_STREAM, 0);

    BOOL opt = TRUE;

    setsockopt(
        g_serverSocket,
        SOL_SOCKET,
        SO_REUSEADDR,
        (char*)&opt,
        sizeof(opt));

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;

    serverAddr.sin_port = htons(54000);

    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(
        g_serverSocket,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr));

    listen(
        g_serverSocket,
        SOMAXCONN);

    g_serverRunning = true;

    std::cout
        << "[SERVER] Booted.\n";

    return true;
}

void StopServer()
{
    g_serverRunning = false;

    closesocket(g_serverSocket);

    for (SOCKET client : clients)
    {
        closesocket(client);
    }

    clients.clear();

    std::cout
        << "[SERVER] Closed.\n";
}

void AcceptLoop()
{
    while (g_programRunning)
    {
        if (!g_serverRunning)
        {
            Sleep(100);

            continue;
        }

        sockaddr_in clientAddr{};

        int size = sizeof(clientAddr);

        SOCKET client =
            accept(
                g_serverSocket,
                (sockaddr*)&clientAddr,
                &size);

        if (client == INVALID_SOCKET)
            continue;

        clients.push_back(client);

        std::cout
            << "[SERVER] Client connected.\n";

        std::thread(
            ClientThread,
            client,
            clientAddr).detach();
    }
}

void ListRooms()
{
    std::cout
        << "==== ROOMS ====\n";

    for (const auto& entry :
        fs::directory_iterator(ROOM_FOLDER))
    {
        std::cout
            << entry.path().filename().string()
            << "\n";
    }
}

void CommandLoop()
{
    while (g_programRunning)
    {
        std::string cmd;

        std::getline(std::cin, cmd);

        if (cmd == "BOOT")
        {
            StartServer();
        }

        else if (cmd == "CLOSE")
        {
            StopServer();
        }

        else if (cmd == "CLOSEALL")
        {
            StopServer();

            g_programRunning = false;

            break;
        }

        else if (cmd == "LISTROOMS")
        {
            ListRooms();
        }

        else if (cmd.find("CREATEROOM ") == 0)
        {
            std::string roomName =
                cmd.substr(11);

            CreateRoomFiles(
                roomName,
                "SERVER");
        }

        else if (cmd.find("DELETEROOM ") == 0)
        {
            std::string roomName =
                cmd.substr(11);

            DeleteRoom(roomName);
        }
    }
}

int main()
{
    WSADATA wsa;

    WSAStartup(
        MAKEWORD(2, 2),
        &wsa);

    StartServer();

    std::thread(
        AcceptLoop).detach();

    CommandLoop();

    WSACleanup();

    return 0;
}