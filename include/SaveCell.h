#pragma once
#include "Cell.h"

class SaveCell : public Cell {
public:
    SaveCell(int x, int y) : Cell(x, y, CellType::SAVE) {}
    std::string getLabel() const override { return "S"; }
};
