#pragma once
#include <string>

enum class CellType {
    EMPTY,
    BATTLE,
    SHOP,
    SAVE,
    BLOCKED,
    START,
    BOSS
};

class Cell {
protected:
    CellType cellType;
    bool visited;
    int x, y;

public:
    Cell(int x, int y, CellType type = CellType::EMPTY)
        : cellType(type), visited(false), x(x), y(y) {}

    virtual ~Cell() = default;

    CellType getType() const { return cellType; }
    bool isVisited() const { return visited; }
    void setVisited(bool v) { visited = v; }
    int getX() const { return x; }
    int getY() const { return y; }

    virtual std::string getLabel() const {
        switch (cellType) {
            case CellType::EMPTY:   return ".";
            case CellType::BATTLE:  return "!";
            case CellType::SHOP:    return "$";
            case CellType::SAVE:    return "S";
            case CellType::BLOCKED: return "#";
            case CellType::START:   return "@";
            case CellType::BOSS:    return "B";
            default: return "?";
        }
    }
};
