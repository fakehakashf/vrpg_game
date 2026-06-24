#pragma once
#include "Enemy.h"

class Dragon : public Enemy {
public:
    Dragon()
        : Enemy("Dragon", 200, 28, 15, 120, 60, 5) {}
    void attack() override;
    int  attackCharacter(Character* target) override;
    std::string getType() const override { return "Dragon"; }
};
