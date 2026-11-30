#pragma once

#include <cstddef>
#include <deque>
#include <string>

class CombatLog {
public:
    void add(std:: string message);
    void draw(int x, int y,  size_t visibleLines) const;

private:
    static constexpr size_t MAX_MESSAGES = 50;
    
    std::deque<std::string> m_messages;
};