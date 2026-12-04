#include "WaitAction.h"
#include "Battle.h"
#include "Unit.h"

std::string WaitAction::getName() const{
    return "Wait";
}

std::vector<GridPosition> WaitAction::getValidTargets(const Battle& battle, size_t actorIndex) const {
    return std::vector<GridPosition> {battle.getUnit(actorIndex).getPosition()};
}

void WaitAction::execute(Battle& battle, size_t actorIndex, GridPosition) const{
    Unit& unit = battle.getUnit(actorIndex);
    unit.finishTurn();

    battle.addLogMessage(unit.getName() + " waits. ");
}

std::string WaitAction::getHint() const {
    return "Click the unit to end its turn";
}


int WaitAction::evaluate(const Battle&, size_t, GridPosition) const {
    return 1;
}