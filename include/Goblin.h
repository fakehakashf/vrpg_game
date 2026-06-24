#pragma once
#include "Enemy.h"

class Goblin : public Enemy {
public:
    Goblin()
        : Enemy("Goblin", 50, 10, 4, 30, 15, 1) {}
    void attack() override;
    int  attackCharacter(Character* target) override;
    std::string getType() const override { return "Goblin"; }
};
