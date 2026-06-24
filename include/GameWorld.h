#pragma once
#include "Map.h"
#include <memory>

class GameWorld {
private:
    std::unique_ptr<Map> map;
    int stageNumber;

public:
    GameWorld() : stageNumber(1) {
        map = std::make_unique<Map>(6, 6);
        map->initDefaultMap();
    }

    Map* getMap() { return map.get(); }
    const Map* getMap() const { return map.get(); }
    int getStage() const { return stageNumber; }

    void nextStage() {
        stageNumber++;
        map = std::make_unique<Map>(6, 6);
        map->initDefaultMap();
    }
};
