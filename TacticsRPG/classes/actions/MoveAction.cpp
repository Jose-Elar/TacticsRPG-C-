#include "MoveAction.h"
#include "Battle.h"
#include "Grid.h"
#include "Pathfinding.h"
#include "Unit.h"
#include "raylib.h"

//Extra Methods to evaluate paths

static constexpr int NO_PATH = 1000;

// How many steps from from to one specific unit?
static int pathDistance( const Battle& battle, size_t actorIndex, size_t targetIndex, GridPosition from)
{
    std::vector<GridPosition> blocked;

    for(size_t i = 0 ; i < battle.getUnitCount(); i++){
        const Unit& unit = battle.getUnit(i);

        if (i != actorIndex && i != targetIndex && unit.isAlive()){
            blocked.push_back(unit.getPosition());
        }
    }
    std::vector<GridPosition> path = Pathfinding::findPath(battle.getGrid(), from, battle.getUnit(targetIndex).getPosition(), blocked);

    return path.empty() ? NO_PATH : static_cast<int>(path.size());
}

//How many steps from from to the closest opponent? It calls pathDistance once per opponent and keeps the smallest
static int nearestOpponentDistance (const Battle& battle, size_t actorIndex, GridPosition from) {

    const Unit& actor = battle.getUnit(actorIndex);
    int nearest = NO_PATH;

    for (size_t i = 0 ; i < battle.getUnitCount(); i++){
        const Unit& other = battle.getUnit(i);
        if (!other.isAlive() || other.getTeam() == actor.getTeam()){
            continue;
        }
        nearest = std::min(nearest, pathDistance(battle, actorIndex, i, from));
    }


    return nearest;
}



std::string MoveAction::getName() const {
    return "Move"; //HardCoded for the moment
}

bool MoveAction:: isAvailable(const Unit& unit) const {
    return !unit.hasMoved();
}

std::vector<GridPosition> MoveAction::getValidTargets(const Battle& battle, size_t actorIndex) const {
    const Unit& unit = battle.getUnit(actorIndex);
    return Pathfinding::findReachableTiles(battle.getGrid(),unit.getPosition(),unit.getMovementRange(),battle.getUnitPositions());
}

void MoveAction::execute(Battle& battle, size_t actorIndex, GridPosition target) const {
    Unit& unit = battle.getUnit(actorIndex);
    unit.startMoving(Pathfinding::findPath(battle.getGrid(),unit.getPosition(),target,battle.getUnitPositions()));

    battle.addLogMessage(unit.getName() + " moves. ");
}

void MoveAction::drawPreview(const Battle& battle, size_t actorIndex, GridPosition hoveredTile) const{
    const Unit& unit = battle.getUnit(actorIndex);
    const Grid& grid = battle.getGrid();

    std::vector<GridPosition> path = Pathfinding::findPath(grid, unit.getPosition(),hoveredTile,battle.getUnitPositions());

    if(path.empty()) {return;}

    Vector2 previous = grid.tileCenter(unit.getPosition());
    for(const GridPosition& step : path){
        Vector2 current = grid.tileCenter(step);
        DrawLineEx(previous,current,6.0f,DARKBLUE);
        previous = current;
    }
    DrawCircleV(previous,8.0f,DARKBLUE);
}

std::string MoveAction::getHint() const{
    return "Click a blue tile to move there";
}

int MoveAction::evaluate(const Battle& battle, size_t actorIndex, GridPosition target) const {
    const Unit& actor = battle.getUnit(actorIndex);

    int before = nearestOpponentDistance(battle, actorIndex, actor.getPosition());
    int after = nearestOpponentDistance(battle, actorIndex, target);

    if (after >= before) {
        return 0;
    }

    int score = 10 + (before - after);

    if (after <= actor.getAttackRange()) {
        score += 20;
    }

    return score;
}