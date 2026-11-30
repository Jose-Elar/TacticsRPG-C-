#pragma once

#include "raylib.h"

namespace UI{

    enum class ButtonState{
        NORMAL,
        HOVERED,
        SELECTED,
        DISABLED
    };

    bool isHovered(Rectangle bounds);
    void drawButton(Rectangle bounds, const char* label, ButtonState state);
}