#pragma once
#include <string>

bool Connect(const std::string& ip, int port);

void SendToServer(const std::string& msg);

void StartRecv();

bool Connected();