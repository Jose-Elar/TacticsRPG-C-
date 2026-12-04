#pragma once

#include <memory>
#include <string>
#include <vector>
#include "GridPosition.h"
#include "UnitStats.h"
#include "Action.h"
#include "StatusEffect.h"

class Grid;
class Battle;

enum class Team {
    PLAYER,
    ENEMY
};

class Unit {
    public:
        Unit(std::string name, Team team, GridPosition position, UnitStats stats);

        void update(float deltaTime);
        void draw(const Grid& grid) const ;

        void startMoving(std::vector<GridPosition> path);
        bool isMoving() const;

        bool hasMoved() const;
        bool hasFinishedTurn() const;
        void finishTurn();
        void resetTurn();

        void takeDamage(int amount);
        bool isAlive() const;
        int getHealth() const;
        int getMaxHealth() const;

        void addAction(std::unique_ptr<Action> action );
        size_t getActionCount() const;
        const Action& getAction(size_t index) const;

        void startCooldown(size_t actionIndex, int currentTurn);
        int getTurnsUntilReady(size_t actionIndex, int currentTurn) const;

        void addStatusEffect(std::unique_ptr<StatusEffect> effect );
        bool hasStatusEffect(const std::string& name) const;
        void processTurnStart(Battle& battle);

        const std::string& getName() const;
        Team getTeam() const;
        const GridPosition& getPosition() const;
        int getMovementRange() const;
        int getAttackPower() const;
        int getAttackRange() const;

        void setPosition(GridPosition newPosition);

    private:
        std::string m_name;
        Team m_team;
        GridPosition m_position;
        UnitStats m_stats;
        int m_health;

        std::vector<GridPosition> m_path;
        size_t m_pathStep;
        float m_moveProgress;

        bool m_hasMoved;
        bool m_hasActed;

        std::vector<std::unique_ptr<Action>> m_actions;
        std::vector<int> m_actionsReadyTurns;
        std::vector<std::unique_ptr<StatusEffect>> m_statusEffect;
};