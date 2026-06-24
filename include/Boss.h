#pragma once
#include "Enemy.h"

class Boss : public Enemy {
private:
    int phase; // Boss has 2 phases
public:
    Boss()
        : Enemy("Dark Lord", 400, 40, 20, 300, 150, 10), phase(1) {}
    void attack() override;
    int  attackCharacter(Character* target) override;
    std::string getType() const override { return "Boss"; }
    int getPhase() const { return phase; }
    void checkPhase() { if (hp < maxHp / 2 && phase == 1) { phase = 2; attack_stat += 15; } }
};
