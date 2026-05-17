#include "AppState.hpp"

AppState g_appState;

std::vector<ChatRoom> chatRooms;

int selectedRoom = -1;

std::string pendingChatMessage;

ServerType currentServerType = ServerType::Local;