#include "Button.h"

namespace UI {

    bool isHovered( Rectangle bounds ){
        return CheckCollisionPointRec(GetMousePosition(), bounds);
    }

    void drawButton(Rectangle bounds, const char* label, ButtonState state){
       Color background = LIGHTGRAY;
       Color textColor = DARKGRAY;

       switch (state){

        case ButtonState::NORMAL:
            background = LIGHTGRAY;
            textColor = DARKGRAY;
            break;
        case ButtonState::HOVERED:
            background = SKYBLUE;
            textColor = DARKBLUE;
            break;
        case ButtonState::SELECTED:
            background = DARKBLUE;
            textColor = RAYWHITE;
            break;
        case ButtonState::DISABLED:
            background = Fade(LIGHTGRAY,0.5f);
            textColor = GRAY;
            break;
       }

       DrawRectangleRec(bounds, background);
       DrawRectangleLinesEx(bounds, 1.0f, DARKGRAY);

       constexpr int fontSize = 18;
       int textWithd = MeasureText(label,fontSize);
       int textX = static_cast<int>(bounds.x + (bounds.width - static_cast<float>(textWithd)) / 2.0f); //Calculate the spot for the text to be centered
       int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(fontSize)) / 2.0f);
       DrawText(label,textX,textY,fontSize,textColor);
        
    }
}
