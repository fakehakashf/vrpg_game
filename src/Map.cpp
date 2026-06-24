#include "Map.h"

Map::Map(int w, int h) : width(w), height(h), playerX(0), playerY(0) {
    grid.resize(h, std::vector<std::shared_ptr<Cell>>(w));
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            grid[y][x] = std::make_shared<Cell>(x, y, CellType::EMPTY);
}

void Map::initDefaultMap() {
    // Row 0
    grid[0][0] = std::make_shared<Cell>(0, 0, CellType::START);
    grid[0][1] = std::make_shared<BattleCell>(1, 0, 0);
    grid[0][2] = std::make_shared<Cell>(2, 0, CellType::EMPTY);
    grid[0][3] = std::make_shared<BattleCell>(3, 0, 0);
    grid[0][4] = std::make_shared<ShopCell>(4, 0);
    grid[0][5] = std::make_shared<Cell>(5, 0, CellType::EMPTY);

    // Row 1
    grid[1][0] = std::make_shared<Cell>(0, 1, CellType::EMPTY);
    grid[1][1] = std::make_shared<Cell>(1, 1, CellType::BLOCKED);
    grid[1][2] = std::make_shared<BattleCell>(2, 1, 1);
    grid[1][3] = std::make_shared<Cell>(3, 1, CellType::EMPTY);
    grid[1][4] = std::make_shared<Cell>(4, 1, CellType::BLOCKED);
    grid[1][5] = std::make_shared<BattleCell>(5, 1, 0);

    // Row 2
    grid[2][0] = std::make_shared<SaveCell>(0, 2);
    grid[2][1] = std::make_shared<BattleCell>(1, 2, 0);
    grid[2][2] = std::make_shared<Cell>(2, 2, CellType::EMPTY);
    grid[2][3] = std::make_shared<ShopCell>(3, 2);
    grid[2][4] = std::make_shared<BattleCell>(4, 2, 1);
    grid[2][5] = std::make_shared<Cell>(5, 2, CellType::EMPTY);

    // Row 3
    grid[3][0] = std::make_shared<BattleCell>(0, 3, 0);
    grid[3][1] = std::make_shared<Cell>(1, 3, CellType::EMPTY);
    grid[3][2] = std::make_shared<Cell>(2, 3, CellType::BLOCKED);
    grid[3][3] = std::make_shared<BattleCell>(3, 3, 1);
    grid[3][4] = std::make_shared<Cell>(4, 3, CellType::EMPTY);
    grid[3][5] = std::make_shared<SaveCell>(5, 3);

    // Row 4
    grid[4][0] = std::make_shared<Cell>(0, 4, CellType::EMPTY);
    grid[4][1] = std::make_shared<ShopCell>(1, 4);
    grid[4][2] = std::make_shared<BattleCell>(2, 4, 1);
    grid[4][3] = std::make_shared<Cell>(3, 4, CellType::EMPTY);
    grid[4][4] = std::make_shared<Cell>(4, 4, CellType::BLOCKED);
    grid[4][5] = std::make_shared<BattleCell>(5, 4, 0);

    // Row 5
    grid[5][0] = std::make_shared<BattleCell>(0, 5, 1);
    grid[5][1] = std::make_shared<Cell>(1, 5, CellType::EMPTY);
    grid[5][2] = std::make_shared<BattleCell>(2, 5, 0);
    grid[5][3] = std::make_shared<Cell>(3, 5, CellType::EMPTY);
    grid[5][4] = std::make_shared<BattleCell>(4, 5, 1);
    grid[5][5] = std::make_shared<BattleCell>(5, 5, 2); // Boss

    playerX = 0;
    playerY = 0;
    grid[0][0]->setVisited(true);
}

std::shared_ptr<Cell> Map::getCell(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return nullptr;
    return grid[y][x];
}

bool Map::isValidMove(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return false;
    auto cell = grid[y][x];
    return cell && cell->getType() != CellType::BLOCKED;
}

bool Map::movePlayer(int dx, int dy) {
    int nx = playerX + dx;
    int ny = playerY + dy;
    if (!isValidMove(nx, ny)) return false;
    playerX = nx;
    playerY = ny;
    grid[ny][nx]->setVisited(true);
    return true;
}
