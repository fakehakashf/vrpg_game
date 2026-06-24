#pragma once
#include "Character.h"

class Archer : public Character {
public:
    Archer(const std::string& name = "Archer")
        : Character(name, 110, 70, 16, 9, 15) {}

    void attack() override;
    int  attack(Enemy* target) override;
    int  attack(Enemy* target, float multiplier) override;
    int  castSpell(Enemy* target) override; // Multi-Shot
    std::string getType() const override { return "Archer"; }
    std::string getClassName() const override { return "Archer"; }

    void levelUp() override {
        Character::levelUp();
        speed += 2; // Archers gain more speed
        attack_stat += 3;
    }
};
