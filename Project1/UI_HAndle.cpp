#include "UI_Handle.hpp"
#include "Windows_window.hpp"

#ifdef PLATFORM_WINDOWS

int UI::init() {
	return RunWIN32App();
}

#endif