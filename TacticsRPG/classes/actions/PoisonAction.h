#pragma once

#include "AttackAction.h"

class PoisonAction : public AttackAction{
public:
    std::string getName() const override;
    std::string getHint() const override;
    int getCooldown() const override;

    void execute(Battle& battle, size_t actorIndex, GridPosition target) const override;
    void drawPreview(const Battle& battle, size_t actorIndex, GridPosition hoveredTile) const override;

    int evaluate(const Battle& battle, size_t actorIndex, GridPosition target) const override;

private:
    static constexpr int DURATION = 3;
    static constexpr int DAMAGE_PER_TURN = 3; 
    static constexpr int COOLDOWN = 2;
};