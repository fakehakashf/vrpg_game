#pragma once
#include "Character.h"
#include "Enemy.h"
#include <string>
#include <vector>
#include <memory>

enum class BattleAction {
    ATTACK,
    SPELL,
    ITEM,
    RUN,
    NONE
};

enum class BattleState {
    PLAYER_TURN,
    ENEMY_TURN,
    VICTORY,
    DEFEAT,
    RAN_AWAY
};

struct BattleLog {
    std::string message;
    bool isPlayerAction;
};

class BattleSystem {
private:
    Character* player;
    std::unique_ptr<Enemy> enemy;
    BattleState state;
    std::vector<BattleLog> log;
    int turnCount;

    void addLog(const std::string& msg, bool isPlayer = true);

public:
    BattleSystem();

    void startBattle(Character* p, std::unique_ptr<Enemy> e);

    BattleState processAction(BattleAction action);
    void enemyTurn();

    BattleState getState() const { return state; }
    const std::vector<BattleLog>& getLog() const { return log; }
    Enemy* getEnemy() const { return enemy.get(); }
    int getTurnCount() const { return turnCount; }
    bool isBattleOver() const {
        return state == BattleState::VICTORY ||
               state == BattleState::DEFEAT  ||
               state == BattleState::RAN_AWAY;
    }

    void reset();
};
