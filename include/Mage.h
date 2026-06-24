#pragma once
#include "Character.h"

class Mage : public Character {
public:
    Mage(const std::string& name = "Mage")
        : Character(name, 90, 130, 22, 6, 10) {}

    void attack() override;
    int  attack(Enemy* target) override;
    int  attack(Enemy* target, float multiplier) override;
    int  castSpell(Enemy* target) override; // Fireball
    std::string getType() const override { return "Mage"; }
    std::string getClassName() const override { return "Mage"; }

    void levelUp() override {
        Character::levelUp();
        attack_stat += 5; // Mages gain more spell power
        maxMana += 15;
        mana = maxMana;
    }
};
