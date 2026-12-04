#include "EnemyAI.h"
#include "Battle.h"
#include "Unit.h"
#include "Action.h"
#include <vector>

namespace EnemyAI {

    std::optional<Decision> chooseAction (const Battle& battle, size_t unitIndex) {

        const Unit& unit = battle.getUnit(unitIndex);
        std::optional<Decision> best;

        for (size_t i = 0; i < unit.getActionCount() ; i++ ){
            if (!battle.canUseAction(unitIndex, i)){
                continue;
            }

            const Action& action = unit.getAction(i);
            std::vector<GridPosition> targets = action.getValidTargets(battle, unitIndex);

            for ( const GridPosition& target : targets ) {

                int score = action.evaluate(battle, unitIndex, target);

                if (!best.has_value() || score > best->score) {
                    best = Decision{ i, target, score };
                }
            }
        }

        return best;

    }

}