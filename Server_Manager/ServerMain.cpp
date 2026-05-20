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
#include <mutex>

#pragma comment(lib, "ws2_32.lib")

namespace fs = std::filesystem;

struct ClientData
{
    SOCKET socket;

    std::string username;

    std::string ip;

    int uniqueId = 0;
};

std::vector<ClientData> clients;

std::mutex clientsMutex;

SOCKET g_serverSocket = INVALID_SOCKET;

std::atomic<bool> g_serverRunning = false;

std::atomic<bool> g_programRunning = true;

int g_nextClientId = 1;

const std::string ROOM_FOLDER = "Rooms/";

void Broadcast(const std::string& msg)
{
    std::lock_guard<std::mutex> lock(clientsMutex);

    std::string finalMsg =
        msg + "\n";

    for (auto& client : clients)
    {
        send(
            client.socket,
            finalMsg.c_str(),
            (int)finalMsg.size(),
            0);
    }
}

ClientData* FindClient(SOCKET socket)
{
    for (auto& client : clients)
    {
        if (client.socket == socket)
        {
            return &client;
        }
    }

    return nullptr;
}

std::string MakeUniqueUsername(
    const std::string& baseName)
{
    int count = 1;

    std::string finalName =
        baseName;

    bool unique = false;

    while (!unique)
    {
        unique = true;

        for (const auto& client : clients)
        {
            if (client.username == finalName)
            {
                unique = false;

                count++;

                finalName =
                    baseName +
                    "#" +
                    std::to_string(count);

                break;
            }
        }
    }

    return finalName;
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

    std::ofstream roomFile(
        roomPath + "/room.txt");

    roomFile
        << "NAME=" << roomName << "\n";

    roomFile
        << "HOST_IP=" << hostIP << "\n";

    roomFile
        << "MAX_USERS=8\n";

    roomFile.close();

    std::ofstream messages(
        roomPath + "/messages.txt");

    messages.close();

    std::cout
        << "[SERVER] Room created: "
        << roomName
        << "\n";
}

void DeleteRoomFiles(
    const std::string& roomName)
{
	std::string roomPath =
		ROOM_FOLDER + roomName;
	if (fs::exists(roomPath))
	{
		fs::remove_all(roomPath);
		std::cout
			<< "[SERVER] Room deleted: "
			<< roomName
			<< "\n";
	}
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
    SOCKET clientSocket,
    const std::string& packet,
    const std::string& clientIP)
{
    std::stringstream ss(packet);

    std::string cmd;

    std::getline(ss, cmd, '|');

    // =========================
    // LOGIN
    // =========================

    if (cmd == "LOGIN")
    {
        std::string username;

        std::getline(ss, username);

        ClientData* client =
            FindClient(clientSocket);

        if (!client)
            return;

        username =
            MakeUniqueUsername(username);

        client->username = username;

        send(
            clientSocket,
            ("LOGIN_OK|" + username + "\n").c_str(),
            (int)(username.size() + 10),
            0);

        std::cout
            << "[LOGIN] "
            << username
            << "\n";
    }

    // =========================
    // CREATE ROOM
    // =========================

    else if (cmd == "CREATE_ROOM")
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

    // =========================
    // DELETE ROOM
    // =========================

    else if (cmd == "DELETE_ROOM")
    {
        std::string roomName;

        std::getline(ss, roomName);

        if (RoomExists(roomName))
        {
            DeleteRoomFiles(roomName);

            Broadcast(
                "ROOM_DELETED|" +
                roomName);
        }
    }
    // =========================
    // CHAT MESSAGE
    // =========================

    else if (cmd == "MSG")
    {
        std::string roomName;

        std::string text;

        std::getline(ss, roomName, '|');

        std::getline(ss, text);

        ClientData* client =
            FindClient(clientSocket);

        if (!client)
            return;

        SaveMessage(
            roomName,
            client->username,
            text);

        Broadcast(
            "MSG|" +
            roomName +
            "|" +
            client->username +
            "|" +
            text);

        std::cout
            << "[" << roomName << "] "
            << client->username
            << ": "
            << text
            << "\n";
    }
    else {
		std::cout
			<< "[SERVER] Unknown command: "
			<< cmd
			<< "\n";
        std::cout
            << "[SERVER] List of Commands:\n"
            << "";
    }
}

void DisconectAllClients()
{
	std::lock_guard<std::mutex> lock(clientsMutex);
	for (auto& client : clients)
	{
		closesocket(client.socket);
	}
	clients.clear();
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

    std::string pending;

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
                HandlePacket(
                    client,
                    packet,
                    clientIP);
            }
        }
    }
}

bool StartServer()
{

    if (g_serverRunning)
    {
        std::cout
			<< "[SERVER] Already running.\n";

		return false;
    }

    EnsureRoomFolder();

    g_serverSocket =
        socket(AF_INET, SOCK_STREAM, 0);

	if (g_serverSocket == INVALID_SOCKET)
	{
		std::cout
			<< "[SERVER] Failed to create socket.\n";
		return false;
	}

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;

    serverAddr.sin_port = htons(54000);

    serverAddr.sin_addr.s_addr = INADDR_ANY;

	if (bind(g_serverSocket,
		(sockaddr*)&serverAddr,
		sizeof(serverAddr)) == SOCKET_ERROR)
	{
		std::cout
			<< "[SERVER] Failed to bind socket:\n"
			<< WSAGetLastError()
			<< "\n";
		closesocket(g_serverSocket);
		return false;
	}

	if (listen(g_serverSocket, SOMAXCONN) == SOCKET_ERROR)
	{
		std::cout
			<< "[SERVER] Failed to listen on socket:\n"
			<< WSAGetLastError()
			<< "\n";
		closesocket(g_serverSocket);
		return false;
	}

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
	if (!g_serverRunning)
	{
		std::cout
			<< "[SERVER] Not running.\n";
		return;
	}
	g_serverRunning = false;

	DisconectAllClients();

	shutdown(
		g_serverSocket,
		SD_BOTH);

	closesocket(g_serverSocket);

	g_serverSocket = INVALID_SOCKET;

	std::cout
		<< "[SERVER] Stopped.\n";
}

void AcceptLoop()
{
    while (g_programRunning)
    {
        sockaddr_in clientAddr{};

        int size = sizeof(clientAddr);

        SOCKET client =
            accept(
                g_serverSocket,
                (sockaddr*)&clientAddr,
                &size);

        if (client == INVALID_SOCKET)
            continue;

        ClientData data;

        data.socket = client;

        data.ip =
            GetClientIP(clientAddr);

        data.uniqueId =
            g_nextClientId++;

        {
            std::lock_guard<std::mutex> lock(clientsMutex);

            clients.push_back(data);
        }

        std::cout
            << "[SERVER] Client connected.\n";

        std::thread(
            ClientThread,
            client,
            clientAddr).detach();
    }
}

void ListClients() {
	std::lock_guard<std::mutex> lock(clientsMutex);
	std::cout
		<< "[SERVER] Connected Clients: "
		<< clients.size()
		<< "\n";
	for (const auto& client : clients)
	{
		std::cout
			<< " - "
			<< client.username
			<< " ("
			<< client.ip
			<< ")\n";
	}
}

void CommandLoop() {
    while (g_programRunning)
    {
        std::string cmd;
        std::getline(std::cin, cmd);
        if (cmd == "BOOT") StartServer();
        else if (cmd == "CLOSE") StopServer();
        else if (cmd == "CLOSEALL") {
            StopServer();

			g_programRunning = false;

            break;
		}
		else if (cmd == "LISTALL") ListClients();
        else {
            std::cout
                << "[SERVER] Unknown command: "
                << cmd
                << "\n";
            std::cout
                << "[SERVER] List of Commands:\n"
                << "BOOT - Start the server\n"
                << "CLOSE - Stop the server\n"
                << "CLOSEALL - Stop the server and exit the program\n";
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