#pragma once

#include "StatusEffect.h"

class StunEffect : public StatusEffect {
public:
    explicit StunEffect(int duration);

    std::string getName() const override;
    Color getColor() const override;
    void onTurnStart(Unit& unit, Battle& battle) const override;
};