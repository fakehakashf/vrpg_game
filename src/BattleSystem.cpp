#include "BattleSystem.h"
#include "Goblin.h"
#include "Dragon.h"
#include "Boss.h"
#include <cstdlib>

BattleSystem::BattleSystem()
    : player(nullptr), state(BattleState::PLAYER_TURN), turnCount(0) {}

void BattleSystem::addLog(const std::string& msg, bool isPlayer) {
    log.push_back({msg, isPlayer});
    if (log.size() > 8) log.erase(log.begin());
}

void BattleSystem::startBattle(Character* p, std::unique_ptr<Enemy> e) {
    player = p;
    enemy  = std::move(e);
    state  = BattleState::PLAYER_TURN;
    turnCount = 0;
    log.clear();
    addLog("Battle started! " + enemy->getName() + " appears!", true);
}

BattleState BattleSystem::processAction(BattleAction action) {
    if (!player || !enemy) return state;
    if (isBattleOver())    return state;
    if (state != BattleState::PLAYER_TURN) return state;

    try {
        switch (action) {
            case BattleAction::ATTACK: {
                int dmg = player->attack(enemy.get());
                addLog(player->getName() + " attacks for " + std::to_string(dmg) + " dmg!", true);
                break;
            }
            case BattleAction::SPELL: {
                int result = player->castSpell(enemy.get());
                if (result < 0) {
                    addLog("Not enough mana!", true);
                    return state; // don't advance turn
                }
                std::string cls = player->getClassName();
                std::string spellName = "Spell";
                if (cls == "Warrior") spellName = "Power Strike";
                else if (cls == "Mage") spellName = "Fireball";
                else if (cls == "Archer") spellName = "Multi-Shot";
                else if (cls == "Healer") spellName = "Holy Light";

                if (cls == "Healer") {
                    addLog(player->getName() + " casts " + spellName + "! Healed " + std::to_string(result) + " HP!", true);
                } else {
                    addLog(player->getName() + " casts " + spellName + " for " + std::to_string(result) + " dmg!", true);
                }
                break;
            }
            case BattleAction::ITEM: {
                bool used = player->usePotion();
                if (!used) {
                    addLog("No usable items!", true);
                    return state;
                }
                addLog(player->getName() + " used a potion!", true);
                break;
            }
            case BattleAction::RUN: {
                // 40% chance to run
                if (rand() % 100 < 40) {
                    addLog("You fled the battle!", true);
                    state = BattleState::RAN_AWAY;
                    return state;
                }
                addLog("Couldn't escape!", true);
                break;
            }
            default: break;
        }

        // Check if enemy is dead
        if (!enemy->isAlive()) {
            int exp  = enemy->getExpReward();
            int gold = enemy->getGoldReward();
            player->gainExperience(exp);
            player->addGold(gold);
            addLog(enemy->getName() + " defeated! +" + std::to_string(exp) + " EXP, +" + std::to_string(gold) + " Gold", true);
            state = BattleState::VICTORY;
            return state;
        }

        // Enemy turn
        enemyTurn();

    } catch (const DeadCharacterException& e) {
        addLog(std::string("Error: ") + e.what(), false);
    } catch (const InvalidMoveException& e) {
        addLog(std::string("Invalid: ") + e.what(), false);
    }

    return state;
}

void BattleSystem::enemyTurn() {
    if (!enemy->isAlive() || !player->isAlive()) return;
    state = BattleState::ENEMY_TURN;

    try {
        int dmg = enemy->attackCharacter(player);
        addLog(enemy->getName() + " attacks for " + std::to_string(dmg) + " dmg!", false);
    } catch (...) {}

    ++turnCount;

    if (!player->isAlive()) {
        addLog("You have been defeated...", false);
        state = BattleState::DEFEAT;
    } else {
        state = BattleState::PLAYER_TURN;
    }
}

void BattleSystem::reset() {
    player = nullptr;
    enemy.reset();
    state = BattleState::PLAYER_TURN;
    turnCount = 0;
    log.clear();
}
