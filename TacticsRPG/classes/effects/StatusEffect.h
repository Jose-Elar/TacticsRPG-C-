#pragma once

#include <string>
#include "raylib.h"

class Unit;
class Battle;

class StatusEffect{
public:
    explicit StatusEffect( int duration );
    virtual ~StatusEffect() = default;

    virtual std::string getName() const = 0;
    virtual Color getColor() const = 0;
    virtual void onTurnStart(Unit& unit, Battle& battle ) const = 0;

    void tick();
    bool isFinished() const;
    int getRemainingTurns() const;

private:
    int m_remainingTurns;
};