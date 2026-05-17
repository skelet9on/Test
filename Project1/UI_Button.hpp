#pragma once
#include <Windows.h>
#include <string>

struct UIButton {
    RECT rect;

    int id;

    std::wstring text;
};