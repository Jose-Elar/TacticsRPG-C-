#include "PoisonEffect.h"
#include "Battle.h"
#include "Unit.h"
#include <string>

PoisonEffect::PoisonEffect(int duration, int damagePerTurn) : StatusEffect (duration) , m_damagePerTurn(damagePerTurn)
{}

std::string PoisonEffect::getName() const{
    return "Poison";
}

Color PoisonEffect::getColor() const {
    return PURPLE;
}

void PoisonEffect::onTurnStart(Unit& unit, Battle& battle) const {
    unit.takeDamage(m_damagePerTurn);

    int turnsLeft = getRemainingTurns() - 1;

    battle.addLogMessage(unit.getName() + " takes " + std::to_string(m_damagePerTurn) + " poison damage (" + std::to_string(turnsLeft) + " turns left ) ");

    if (!unit.isAlive()){
        battle.addLogMessage(unit.getName() + "is defeated!");
    }
}