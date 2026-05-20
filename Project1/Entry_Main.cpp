#include "Platform.hpp"
#include "AppState.hpp"
#include "UI_Handle.hpp"
#include "Windows_window.hpp"
#include "Config.hpp"
#include "Network.hpp"
#include <iostream>

int main() 
{
	LoadConfig();

	LoadRooms();
	
	Platform::init();

    bool connected =
        Connect(
            "127.0.0.1",
            54000);
    StartRecv();

    std::string cmd;

    if (connected)
    {
        std::cout
            << "Connected to server.\n";
    }
    else
    {
        std::cout
            << "FAILED to connect.\n";
    }

	UI::init();

    while (Connected())
    {
        std::getline(std::cin, cmd);

        if (cmd == "exit") break;

        SendToServer(cmd);
    }

	Platform::shutdown();

	return 0;
}
