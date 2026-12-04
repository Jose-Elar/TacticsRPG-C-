#include "Battle.h"
#include "Button.h"
#include "Constants.h"
#include "Pathfinding.h"
#include "PoisonAction.h"
#include "StunAction.h"
#include "EnemyAI.h"

#include "raylib.h"
#include <memory>
#include <string>
#include <utility>

// HUD BUTTONS VARIABLES
static constexpr int PANEL_Y = GameConfig::GRID_ROWS * GameConfig::TILE_SIZE;
static constexpr float BUTTON_ROW_Y = static_cast<float>(PANEL_Y + 68);
static constexpr float BUTTON_WIDTH = 120.0f;
static constexpr float BUTTON_HEIGHT = 34.0f;
static constexpr float BUTTON_GAP = 10.0f;
static constexpr float END_TURN_WIDTH = 160.0f;

static Rectangle actionButtonBounds(size_t index)
{
    float x = 10.0f + static_cast<float>(index) * (BUTTON_WIDTH + BUTTON_GAP);
    return Rectangle{x, BUTTON_ROW_Y, BUTTON_WIDTH, BUTTON_HEIGHT};
}

static Rectangle endTurnButtonBounds()
{
    float x = static_cast<float>(GameConfig::WINDOW_WIDTH) - END_TURN_WIDTH - 10.0f;
    return Rectangle{x, BUTTON_ROW_Y, END_TURN_WIDTH, BUTTON_HEIGHT};
}

Battle::Battle()
    : m_grid(GameConfig::GRID_COLUMNS, GameConfig::GRID_ROWS),
      m_units(),
      m_currentTeam(Team::PLAYER),
      m_turnNumber(1),
      m_winner(),
      m_selectedUnit(),
      m_selectedAction(),
      m_validTargets(),
      m_hoveredTile(),
      m_unitsMoving(false),
      m_aiTimer(0.0f),
      m_log()
{
    // Initialize units
    m_units.emplace_back("Knight", Team::PLAYER, GridPosition{2, 4}, UnitStats{.maxHealth = 30, .movementRange = 4, .attackPower = 8, .attackRange = 1});
    m_units.back().addAction(std::make_unique<StunAction>());

    m_units.emplace_back("Archer", Team::PLAYER, GridPosition{2, 6}, UnitStats{.maxHealth = 20, .movementRange = 5, .attackPower = 6, .attackRange = 3});
    m_units.back().addAction(std::make_unique<PoisonAction>());

    m_units.emplace_back("Goblin", Team::ENEMY, GridPosition{12, 4}, UnitStats{.maxHealth = 18, .movementRange = 4, .attackPower = 5, .attackRange = 1});
    m_units.back().addAction(std::make_unique<PoisonAction>());

    m_units.emplace_back("Orc", Team::ENEMY, GridPosition{12, 6}, UnitStats{.maxHealth = 32, .movementRange = 3, .attackPower = 9, .attackRange = 1});
    m_units.back().addAction(std::make_unique<StunAction>());

    addLogMessage("Battle Start! Turn 1: Player Phase");
}

// FrameStages

void Battle::handleInput()
{

    // 1. Refresh frame state information
    Vector2 mouse = GetMousePosition();
    m_hoveredTile = m_grid.tileAt(mouse);
    m_unitsMoving = isAnyUnitMoving();

    // 2. Block input if unit moving or battle over
    if (m_unitsMoving || m_winner.has_value() || m_currentTeam == Team::ENEMY)
    {
        return;
    }

    // 3 Keyboard Shortcuts
    if (IsKeyPressed(KEY_SPACE))
    {
        endTurn();
        return;
    }

    if (m_selectedUnit.has_value())
    {
        const Unit &unit = m_units[*m_selectedUnit];
        for (size_t i = 0; i < unit.getActionCount() && i < 9; i++)
        {
            if (IsKeyPressed(KEY_ONE + static_cast<int>(i)))
            {
                chooseAction(i);
            }
        }
    }

    // 4.Requires Click

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }

    // 5.Panel Buttons
    if (CheckCollisionPointRec(mouse, endTurnButtonBounds()))
    {
        endTurn();
        return;
    }

    if (m_selectedUnit.has_value())
    {
        const Unit &unit = m_units[*m_selectedUnit];
        for (size_t i = 0; i < unit.getActionCount(); i++)
        {
            if (CheckCollisionPointRec(mouse, actionButtonBounds(i)))
            {
                chooseAction(i);
                return;
            }
        }
    }

    // 6.Clicks on Map
    if (!m_hoveredTile.has_value())
    {
        return;
    }

    if (m_selectedAction.has_value() && Pathfinding::containsPosition(m_validTargets, *m_hoveredTile))
    {
        executeSelectedAction(*m_hoveredTile);
        return;
    }

    std::optional<size_t> clickedUnit = findUnitAt(*m_hoveredTile);
    if (clickedUnit.has_value() && canSelect(*clickedUnit))
    {
        selectUnit(*clickedUnit);
    }
    else
    {
        clearSelection();
    }
}

void Battle::update(float deltaTime)
{
    for (Unit &unit : m_units)
    {
        unit.update(deltaTime);
    }

    if (m_winner.has_value() || isAnyUnitMoving())
    {
        return;
    }

    checkForWinner();

    if (m_winner.has_value())
    {
        clearSelection();
        return;
    }

    if (hasTeamFinished(m_currentTeam))
    {
        endTurn();
        return;
    }

    if (m_currentTeam == Team::ENEMY)
    {
        m_aiTimer -= deltaTime;
        if (m_aiTimer <= 0.0f)
        {
            runEnemyStep();
            m_aiTimer = GameConfig::AI_STEP_DELAY;
        }
    }
}

void Battle::draw() const
{
    drawWorld();
    drawUI();
    if (m_winner.has_value())
    {
        drawGameOver();
    }
}

bool Battle::isOver() const
{
    return m_winner.has_value();
}

// Used by Actions
const Grid &Battle::getGrid() const
{
    return m_grid;
}

size_t Battle::getUnitCount() const
{
    return m_units.size();
}

const Unit &Battle::getUnit(size_t unitIndex) const
{
    return m_units[unitIndex];
}

Unit &Battle::getUnit(size_t unitIndex)
{
    return m_units[unitIndex];
}

std::vector<GridPosition> Battle::getUnitPositions() const
{
    std::vector<GridPosition> positions;
    for (const Unit &unit : m_units)
    {
        if (unit.isAlive())
        {
            positions.push_back(unit.getPosition());
        }
    }
    return positions;
}

// Helper Functions
std::optional<size_t> Battle::findUnitAt(GridPosition position) const
{
    for (size_t i = 0; i < m_units.size(); ++i)
    {
        if (m_units[i].isAlive() && m_units[i].getPosition() == position)
        {
            return i;
        }
    }
    return std::nullopt;
}

// Log Messagues
void Battle::addLogMessage(std::string message)
{
    m_log.add(std::move(message));
}

bool Battle::isAnyUnitMoving() const
{
    for (const Unit &unit : m_units)
    {
        if (unit.isMoving())
        {
            return true;
        }
    }
    return false;
}

bool Battle::canSelect(size_t unitIndex) const
{
    const Unit &unit = m_units[unitIndex];
    return unit.isAlive() && unit.getTeam() == m_currentTeam && !unit.hasFinishedTurn();
}

bool Battle::canUseAction(size_t unitIndex, size_t actionIndex) const
{
    const Unit &unit = m_units[unitIndex];
    const Action &action = unit.getAction(actionIndex);
    return unit.getTurnsUntilReady(actionIndex, m_turnNumber) == 0 && action.isAvailable(unit) && !action.getValidTargets(*this, unitIndex).empty();
}

bool Battle::hasTeamFinished(Team team) const
{
    for (const Unit &unit : m_units)
    {
        if (unit.isAlive() && unit.getTeam() == team && !unit.hasFinishedTurn())
        {
            return false;
        }
    }
    return true;
}

bool Battle::hasLivingUnits(Team team) const
{
    for (const Unit &unit : m_units)
    {
        if (unit.isAlive() && unit.getTeam() == team)
        {
            return true;
        }
    }
    return false;
}

// Actions

void Battle::selectUnit(size_t unitIndex)
{
    m_selectedUnit = unitIndex;
    m_selectedAction.reset();
    m_validTargets.clear();

    const Unit &unit = m_units[unitIndex];
    for (size_t i = 0; i < unit.getActionCount(); i++)
    {
        if (canUseAction(unitIndex, i))
        {
            chooseAction(i);
            return;
        }
    }
}

void Battle::chooseAction(size_t actionIndex)
{
    if (!canUseAction(*m_selectedUnit, actionIndex))
    {
        return;
    }

    const Action &action = m_units[*m_selectedUnit].getAction(actionIndex);
    m_selectedAction = actionIndex;
    m_validTargets = action.getValidTargets(*this, *m_selectedUnit);
}

void Battle::executeSelectedAction(GridPosition target)
{
    size_t unitIndex = *m_selectedUnit;
    size_t actionIndex = *m_selectedAction;

    clearSelection();
    performAction(unitIndex, actionIndex, target);
}

void Battle::performAction(size_t unitIndex, size_t actionIndex, GridPosition target)
{
    const Action &action = m_units[unitIndex].getAction(actionIndex);
    action.execute(*this, unitIndex, target);
    m_units[unitIndex].startCooldown(actionIndex, m_turnNumber);
}

void Battle::runEnemyStep()
{
    for (size_t i = 0; i < m_units.size(); i++)
    {
        if (!canSelect(i))
        {
            continue;
        }

        std::optional<EnemyAI::Decision> decision = EnemyAI::chooseAction(*this, i);
        if (decision.has_value())
        {
            performAction(i, decision->actionIndex, decision->target);
        }
        else
        {
            m_units[i].finishTurn();
        }
        return;
    }
}

void Battle::clearSelection()
{
    m_selectedUnit.reset();
    m_selectedAction.reset();
    m_validTargets.clear();
}

void Battle::endTurn()
{
    clearSelection();

    for (Unit &unit : m_units)
    {
        unit.resetTurn();
    }

    if (m_currentTeam == Team::PLAYER)
    {
        m_currentTeam = Team::ENEMY;
    }
    else
    {
        m_currentTeam = Team::PLAYER;
        m_turnNumber++;
    }

    std::string phase = (m_currentTeam == Team::PLAYER) ? "Player Phase" : "Enemy Phase";
    addLogMessage("Turn " + std::to_string(m_turnNumber) + ": " + phase);

    startPhase();
    m_aiTimer = GameConfig::AI_STEP_DELAY;
}

void Battle::startPhase()
{
    for (Unit &unit : m_units)
    {
        if (unit.isAlive() && unit.getTeam() == m_currentTeam)
        {
            unit.processTurnStart(*this);
        }
    }
}

void Battle::checkForWinner()
{
    if (!hasLivingUnits(Team::ENEMY))
    {
        m_winner = Team::PLAYER;
        addLogMessage("Victory! All Enemies Defeated");
    }
    else if (!hasLivingUnits(Team::PLAYER))
    {
        m_winner = Team::ENEMY;
        addLogMessage("Defeat. All your units have been defeated");
    }
}

// Draw

void Battle::drawWorld() const
{
    m_grid.draw();

    for (const GridPosition &tile : m_validTargets)
    {
        m_grid.drawHighlightedTile(tile, SKYBLUE);
    }

    if (m_hoveredTile.has_value())
    {
        Color highlightColor = m_grid.isWalkable(*m_hoveredTile) ? YELLOW : RED;
        m_grid.drawHighlightedTile(*m_hoveredTile, highlightColor);
    }

    if (m_selectedUnit.has_value())
    {
        m_grid.drawHighlightedTile(m_units[*m_selectedUnit].getPosition(), YELLOW);
    }

    for (const Unit &unit : m_units)
    {
        if (unit.isAlive())
        {
            unit.draw(m_grid);
        }
    }

    if (m_selectedUnit.has_value() && m_selectedAction.has_value() && m_hoveredTile.has_value() && Pathfinding::containsPosition(m_validTargets, *m_hoveredTile))
    {
        const Action &action = m_units[*m_selectedUnit].getAction(*m_selectedAction);
        action.drawPreview(*this, *m_selectedUnit, *m_hoveredTile);
    }
}

void Battle::drawUI() const
{
    constexpr int rightColumnX = GameConfig::WINDOW_WIDTH - 200;

    // Row 1: turn and tile
    const char *phaseName = (m_currentTeam == Team::PLAYER) ? "Player phase" : "Enemy phase";
    Color phaseColor = (m_currentTeam == Team::PLAYER) ? BLUE : MAROON;
    DrawText(TextFormat("Turn %d - %s", m_turnNumber, phaseName), 10, PANEL_Y + 10, 20, phaseColor);

    if (m_hoveredTile.has_value())
    {
        DrawText(TextFormat("Tile: %d, %d", m_hoveredTile->x, m_hoveredTile->y),
                 rightColumnX, PANEL_Y + 10, 20, DARKGRAY);
    }
    else
    {
        DrawText("Tile: none", rightColumnX, PANEL_Y + 10, 20, DARKGRAY);
    }

    // Row 2: selected unit and hint
    if (m_selectedUnit.has_value())
    {
        const Unit &unit = m_units[*m_selectedUnit];

        if (m_selectedAction.has_value())
        {
            const Action &action = unit.getAction(*m_selectedAction);
            DrawText(TextFormat("%s (%d/%d HP): %s", unit.getName().c_str(), unit.getHealth(), unit.getMaxHealth(), action.getHint().c_str()), 10, PANEL_Y + 40, 20, DARKGRAY);
        }
        else
        {
            DrawText(TextFormat("%s (%d/%d HP)", unit.getName().c_str(), unit.getHealth(), unit.getMaxHealth()), 10, PANEL_Y + 40, 20, DARKGRAY);
        }
    }
    else if (m_currentTeam == Team::ENEMY && !m_winner.has_value())
    {
        DrawText("Enemy turn...", 10, PANEL_Y + 40, 20, MAROON);
    }
    else if (m_unitsMoving)
    {
        DrawText("Moving...", 10, PANEL_Y + 40, 20, DARKGRAY);
    }
    else
    {
        DrawText("Click one of your units to select it", 10, PANEL_Y + 40, 20, DARKGRAY);
    }

    // Row 3: action buttons
    if (m_selectedUnit.has_value())
    {
        const Unit &unit = m_units[*m_selectedUnit];

        for (size_t i = 0; i < unit.getActionCount(); i++)
        {
            Rectangle bounds = actionButtonBounds(i);

            UI::ButtonState state = UI::ButtonState::NORMAL;
            if (!canUseAction(*m_selectedUnit, i))
            {
                state = UI::ButtonState::DISABLED;
            }
            else if (m_selectedAction == i)
            {
                state = UI::ButtonState::SELECTED;
            }
            else if (UI::isHovered(bounds))
            {
                state = UI::ButtonState::HOVERED;
            }

            int turnsLeft = unit.getTurnsUntilReady(i, m_turnNumber);
            const char *label = (turnsLeft > 0)
                                    ? TextFormat("%d  %s (%d)", static_cast<int>(i + 1), unit.getAction(i).getName().c_str(), turnsLeft)
                                    : TextFormat("%d  %s", static_cast<int>(i + 1), unit.getAction(i).getName().c_str());
            UI::drawButton(bounds, label, state);
        }
    }

    // End Turn button
    Rectangle endTurnBounds = endTurnButtonBounds();
    UI::ButtonState endTurnState = UI::ButtonState::NORMAL;
    if (m_unitsMoving || m_winner.has_value() || m_currentTeam == Team::ENEMY)
    {
        endTurnState = UI::ButtonState::DISABLED;
    }
    else if (UI::isHovered(endTurnBounds))
    {
        endTurnState = UI::ButtonState::HOVERED;
    }
    UI::drawButton(endTurnBounds, "End Turn (Space)", endTurnState);

    // Combat log
    m_log.draw(10, PANEL_Y + 112, 4);
}

void Battle::drawGameOver() const
{
    constexpr int mapHeight = GameConfig::GRID_ROWS * GameConfig::TILE_SIZE;

    DrawRectangle(0, 0, GameConfig::WINDOW_WIDTH, mapHeight, Fade(BLACK, 0.5f));

    const char *title = (*m_winner == Team::PLAYER) ? "Victory!" : "Defeat";
    Color titelColor = (*m_winner == Team::PLAYER) ? SKYBLUE : RED;
    int titleWidth = MeasureText(title, 60);
    DrawText(title, (GameConfig::WINDOW_WIDTH - titleWidth) / 2, mapHeight / 2 - 50, 60, titelColor);

    const char *hint = "Press R to play again";
    int hintWidth = MeasureText(hint, 24);
    DrawText(hint, (GameConfig::WINDOW_WIDTH - hintWidth) / 2, mapHeight / 2 + 20, 24, RAYWHITE);
}