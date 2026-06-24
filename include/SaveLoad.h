#pragma once
#include "Character.h"
#include "GameWorld.h"
#include <string>

class SaveLoad {
public:
    static bool saveGame(const Character* character, const GameWorld* world,
                         const std::string& filename = "save.dat");

    static bool loadGame(Character* character, GameWorld* world,
                         const std::string& filename = "save.dat");

    static bool saveExists(const std::string& filename = "save.dat");
};
