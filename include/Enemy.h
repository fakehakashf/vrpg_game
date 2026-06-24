#pragma once
#include "Person.h"
#include <string>

class Character;

// Abstract base for all enemies
class Enemy : public Person {
protected:
    int attack_stat;
    int defense;
    int expReward;
    int goldReward;
    int level;

public:
    Enemy(const std::string& name, int maxHp, int atk, int def,
          int exp, int gold, int lvl = 1)
        : Person(name, maxHp),
          attack_stat(atk), defense(def),
          expReward(exp), goldReward(gold), level(lvl) {}

    virtual ~Enemy() = default;

    // Pure virtual
    virtual void attack() = 0;
    virtual int  attackCharacter(Character* target) = 0;
    virtual std::string getType() const = 0;

    // Getters
    int getAttack() const { return attack_stat; }
    int getDefense() const { return defense; }
    int getExpReward() const { return expReward; }
    int getGoldReward() const { return goldReward; }
    int getLevel() const { return level; }
};
