#include "StunEffect.h"
#include "Battle.h"
#include "Unit.h"

StunEffect::StunEffect(int duration) : StatusEffect(duration)
{}

std::string StunEffect::getName() const {
    return "Stun";
}

Color StunEffect::getColor() const{
    return GOLD;
}

void StunEffect::onTurnStart(Unit& unit, Battle& battle) const {
    unit.finishTurn();

    battle.addLogMessage(unit.getName() + " is stunned and losses its turn");
}