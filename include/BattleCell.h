#pragma once
#include "Cell.h"

class BattleCell : public Cell {
private:
    int enemyTier; // 0=Goblin, 1=Dragon, 2=Boss
public:
    BattleCell(int x, int y, int tier = 0)
        : Cell(x, y, tier == 2 ? CellType::BOSS : CellType::BATTLE),
          enemyTier(tier) {}

    int getEnemyTier() const { return enemyTier; }
    std::string getLabel() const override {
        return (enemyTier == 2) ? "B" : "!";
    }
};
