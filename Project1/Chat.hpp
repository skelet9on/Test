#pragma once

#include <string>
#include <vector>

enum class ServerType
{
    Local,
    Dedicated
};

struct ChatMessage
{
    std::string sender;

    std::string text;
};

struct ChatRoom
{
    std::string roomName;

    ServerType type = ServerType::Local;

    int maxUsers = 8;

    std::vector<std::string> allowedIPs;

    std::vector<ChatMessage> messages;
};