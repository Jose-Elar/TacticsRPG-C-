#pragma once

#include "StatusEffect.h"

class PoisonEffect : public StatusEffect {
public:
    PoisonEffect(int duration, int damagePerTurn);

    std::string getName() const override;
    Color getColor() const override;
    void onTurnStart(Unit& unit, Battle& battle) const override;

private:
    int m_damagePerTurn;
};