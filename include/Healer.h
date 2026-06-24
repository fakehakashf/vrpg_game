#pragma once
#include "Character.h"

class Healer : public Character {
public:
    Healer(const std::string& name = "Healer")
        : Character(name, 100, 110, 10, 10, 9) {}

    void attack() override;
    int  attack(Enemy* target) override;
    int  attack(Enemy* target, float multiplier) override;
    int  castSpell(Enemy* target) override; // Heal self
    std::string getType() const override { return "Healer"; }
    std::string getClassName() const override { return "Healer"; }

    void levelUp() override {
        Character::levelUp();
        maxHp += 10;
        hp = maxHp;
        maxMana += 12;
        mana = maxMana;
    }
};
