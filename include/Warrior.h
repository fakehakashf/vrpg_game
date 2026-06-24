#pragma once
#include "Character.h"

class Warrior : public Character {
public:
    Warrior(const std::string& name = "Warrior")
        : Character(name, 150, 50, 18, 14, 8) {}

    void attack() override;
    int  attack(Enemy* target) override;
    int  attack(Enemy* target, float multiplier) override;
    int  castSpell(Enemy* target) override; // Power Strike
    std::string getType() const override { return "Warrior"; }
    std::string getClassName() const override { return "Warrior"; }

    void levelUp() override {
        Character::levelUp();
        attack_stat += 4; // Warriors gain more attack
        defense += 3;
    }
};
