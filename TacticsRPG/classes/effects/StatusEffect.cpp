#include "StatusEffect.h"

StatusEffect::StatusEffect(int duration) : m_remainingTurns(duration)
 {}

void StatusEffect::tick(){
    if (m_remainingTurns > 0){
        m_remainingTurns--;
    }
}

bool StatusEffect::isFinished() const{
    return m_remainingTurns <= 0;
}

int StatusEffect::getRemainingTurns() const{
    return m_remainingTurns;
}