#pragma once

#ifdef _WIN32
#define PLATFORM_WINDOWS

#elif __linux__
#define PLATFORM_LINUX

#elif __APPLE__
#define PLATFORM_MACOS

#else
#error "Unsupported OS type ( WINDOWS / LINUX / MACOS only )"
#endif