#pragma once
#include "Cell.h"

class ShopCell : public Cell {
public:
    ShopCell(int x, int y) : Cell(x, y, CellType::SHOP) {}
    std::string getLabel() const override { return "$"; }
};
