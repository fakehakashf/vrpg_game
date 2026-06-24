#pragma once
#include "Cell.h"
#include "BattleCell.h"
#include "ShopCell.h"
#include "SaveCell.h"
#include <vector>
#include <memory>

class Map {
private:
    int width, height;
    std::vector<std::vector<std::shared_ptr<Cell>>> grid;
    int playerX, playerY;

public:
    Map(int w = 6, int h = 6);

    void initDefaultMap();

    std::shared_ptr<Cell> getCell(int x, int y) const;
    bool isValidMove(int x, int y) const;
    bool movePlayer(int dx, int dy);

    int getPlayerX() const { return playerX; }
    int getPlayerY() const { return playerY; }
    int getWidth()   const { return width; }
    int getHeight()  const { return height; }
};
