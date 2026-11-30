#include "CombatLog.h"
#include "raylib.h"
#include <utility>

void CombatLog::add(std::string message){
    m_messages.push_back(std::move(message));

    if( m_messages.size() > MAX_MESSAGES){
        m_messages.pop_front();
    }
}

void CombatLog::draw(int x, int y, size_t visibleLines) const {
    constexpr int fontSize = 18;
    constexpr int lineHeight = 20;

    DrawText("Combat Log: ",x ,y ,fontSize, GRAY);

    size_t first = 0;

    if(m_messages.size() > visibleLines) {
        first = m_messages.size() - visibleLines;
    }

    int lineY = y + lineHeight;
    for(size_t i = first ; i < m_messages.size(); i++){
        Color color = ( i == m_messages.size() - 1 ) ? BLACK : DARKGRAY;
        DrawText(m_messages[i].c_str(), x , lineY, fontSize, color);
        lineY += lineHeight;
    }
}