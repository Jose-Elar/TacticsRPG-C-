#pragma once

#include<cstddef>
#include<optional>
#include "GridPosition.h"

class Battle;

namespace EnemyAI {

    struct Decision {
        size_t actionIndex;
        GridPosition target;
        int score;
    };


    std::optional<Decision> chooseAction (const Battle& battle, size_t unitIndex);
}