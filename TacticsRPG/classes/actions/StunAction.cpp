#include "StunAction.h"
#include "Battle.h"
#include "Constants.h"
#include "Grid.h"
#include "StunEffect.h"
#include "Unit.h"
#include "raylib.h"
#include <memory>
#include <optional>
#include <string>


std::string StunAction::getName() const{
    return "Stun";
}

std::string StunAction::getHint() const {
    return "Click an adjacent enemy to stun it";
}

int StunAction::getCooldown() const {
    return COOLDOWN;
}

void StunAction::execute(Battle& battle, size_t actorIndex, GridPosition target) const {
    std::optional<size_t> targetIndex = battle.findUnitAt(target);
    if (!targetIndex.has_value()){
        return;
    }

    Unit& attacker = battle.getUnit(actorIndex);
    Unit& defender = battle.getUnit(*targetIndex);

    defender.addStatusEffect(std::make_unique<StunEffect>(DURATION));
    attacker.finishTurn();

    battle.addLogMessage(attacker.getName() + " stuns " + defender.getName() + "!");

}

void StunAction::drawPreview(const Battle& battle, size_t, GridPosition hoveredTile) const {
    const char* text = TextFormat("Stun %d turn", DURATION);
    int textWidth = MeasureText(text,18);
    Vector2 center = battle.getGrid().tileCenter(hoveredTile);

    DrawText(text,static_cast<int>(center.x) - textWidth / 2, static_cast<int>(center.y) - GameConfig::TILE_SIZE,18,GOLD);
}

int StunAction::evaluate(const Battle& battle, size_t , GridPosition target) const {
    std::optional<size_t> targetIndex = battle.findUnitAt(target);

    if (!targetIndex.has_value()){
        return 0;
    }

    const Unit& defender = battle.getUnit(*targetIndex);

    if (defender.hasStatusEffect("Stun")){
        return 5;
    }

    return 50 + defender.getAttackPower() * 2; //Prioritize stunning units with higher attack power
}