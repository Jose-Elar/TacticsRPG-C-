#include "PoisonAction.h"
#include "Battle.h"
#include "Constants.h"
#include "Grid.h"
#include "PoisonEffect.h"
#include "Unit.h"
#include "raylib.h"
#include <memory>
#include <optional>
#include <string>

//No constructor needed when default works

std::string PoisonAction::getName() const {
    return "Poison";
}

std::string PoisonAction::getHint() const{
    return "Click an enemy in range to poison it";
}

int PoisonAction::getCooldown() const {
    return COOLDOWN;
}

void PoisonAction::execute(Battle& battle, size_t actorIndex, GridPosition target) const {
    std::optional<size_t> targetIndex = battle.findUnitAt(target);

    if(!targetIndex.has_value()){
        return;
    }

    Unit& attacker = battle.getUnit(actorIndex); 
    Unit& defender = battle.getUnit(*targetIndex);

    defender.addStatusEffect(std::make_unique<PoisonEffect>(DURATION,DAMAGE_PER_TURN));
    attacker.finishTurn();

    battle.addLogMessage(attacker.getName() + " poisons " + defender.getName() + " ( " + std::to_string(DAMAGE_PER_TURN) + " damage for " + std::to_string(DURATION) + " turns).");
}

void PoisonAction::drawPreview(const Battle& battle, size_t , GridPosition hoveredTile) const { //size_t no name cause its not used and would give warming
    const char* text = TextFormat("Poison %d x %d turns ", DAMAGE_PER_TURN, DURATION);
    int textWidth = MeasureText(text,18);

    Vector2 center = battle.getGrid().tileCenter(hoveredTile);
    DrawText(text, static_cast<int>(center.x) - textWidth /2, static_cast<int>(center.y) - GameConfig::TILE_SIZE, 18,PURPLE);
}

int PoisonAction::evaluate(const Battle& battle, size_t, GridPosition target) const {
    std::optional<size_t> targetIndex = battle.findUnitAt(target);

    if (!targetIndex.has_value()){
        return 0;
    }

    const Unit& defender = battle.getUnit(*targetIndex);

    if (defender.hasStatusEffect("Poison")){
        return 5; 
    }

    if (defender.getHealth() <= DAMAGE_PER_TURN * DURATION){
        return 20; 
    }

    return 60;

}