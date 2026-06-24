#include "SaveLoad.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"
#include "Healer.h"
#include <fstream>
#include <stdexcept>

bool SaveLoad::saveGame(const Character* character, const GameWorld* world,
                        const std::string& filename) {
    try {
        std::ofstream out(filename, std::ios::binary);
        if (!out.is_open()) return false;

        // Write character type
        std::string ctype = character->getClassName();
        int len = (int)ctype.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(ctype.c_str(), len);

        // Write character name
        std::string cname = character->getName();
        int nlen = (int)cname.size();
        out.write(reinterpret_cast<const char*>(&nlen), sizeof(int));
        out.write(cname.c_str(), nlen);

        // Write stats
        int hp      = character->getHp();
        int maxHp   = character->getMaxHp();
        int mana    = character->getMana();
        int maxMana = character->getMaxMana();
        int level   = character->getLevel();
        int exp     = character->getExperience();
        int gold    = character->getGold();
        int atk     = character->getBaseAttack();
        int def     = character->getBaseDefense();
        int spd     = character->getSpeed();

        out.write(reinterpret_cast<const char*>(&hp),      sizeof(int));
        out.write(reinterpret_cast<const char*>(&maxHp),   sizeof(int));
        out.write(reinterpret_cast<const char*>(&mana),    sizeof(int));
        out.write(reinterpret_cast<const char*>(&maxMana), sizeof(int));
        out.write(reinterpret_cast<const char*>(&level),   sizeof(int));
        out.write(reinterpret_cast<const char*>(&exp),     sizeof(int));
        out.write(reinterpret_cast<const char*>(&gold),    sizeof(int));
        out.write(reinterpret_cast<const char*>(&atk),     sizeof(int));
        out.write(reinterpret_cast<const char*>(&def),     sizeof(int));
        out.write(reinterpret_cast<const char*>(&spd),     sizeof(int));

        // Write world stage
        int stage = world->getStage();
        out.write(reinterpret_cast<const char*>(&stage), sizeof(int));

        // Write player map position
        int px = world->getMap()->getPlayerX();
        int py = world->getMap()->getPlayerY();
        out.write(reinterpret_cast<const char*>(&px), sizeof(int));
        out.write(reinterpret_cast<const char*>(&py), sizeof(int));

        out.close();
        return true;
    } catch (...) {
        return false;
    }
}

bool SaveLoad::loadGame(Character* character, GameWorld* world,
                        const std::string& filename) {
    try {
        std::ifstream in(filename, std::ios::binary);
        if (!in.is_open()) return false;

        // Read and discard class type (already constructed)
        int len = 0;
        in.read(reinterpret_cast<char*>(&len), sizeof(int));
        std::string ctype(len, ' ');
        in.read(&ctype[0], len);

        // Read name
        int nlen = 0;
        in.read(reinterpret_cast<char*>(&nlen), sizeof(int));
        std::string cname(nlen, ' ');
        in.read(&cname[0], nlen);
        character->setName(cname);

        // Read stats
        int hp, maxHp, mana, maxMana, level, exp, gold, atk, def, spd;
        in.read(reinterpret_cast<char*>(&hp),      sizeof(int));
        in.read(reinterpret_cast<char*>(&maxHp),   sizeof(int));
        in.read(reinterpret_cast<char*>(&mana),    sizeof(int));
        in.read(reinterpret_cast<char*>(&maxMana), sizeof(int));
        in.read(reinterpret_cast<char*>(&level),   sizeof(int));
        in.read(reinterpret_cast<char*>(&exp),     sizeof(int));
        in.read(reinterpret_cast<char*>(&gold),    sizeof(int));
        in.read(reinterpret_cast<char*>(&atk),     sizeof(int));
        in.read(reinterpret_cast<char*>(&def),     sizeof(int));
        in.read(reinterpret_cast<char*>(&spd),     sizeof(int));

        character->setMaxHp(maxHp);
        character->setHp(hp);
        character->setMana(mana);
        for (int i = 1; i < level; ++i) character->levelUp();
        character->addGold(gold - character->getGold());

        // Read world
        int stage = 1;
        in.read(reinterpret_cast<char*>(&stage), sizeof(int));
        while (world->getStage() < stage) world->nextStage();

        int px, py;
        in.read(reinterpret_cast<char*>(&px), sizeof(int));
        in.read(reinterpret_cast<char*>(&py), sizeof(int));

        // Move player to saved position
        Map* map = world->getMap();
        int cx = map->getPlayerX();
        int cy = map->getPlayerY();
        while (cx != px) { map->movePlayer(px > cx ? 1 : -1, 0); cx = map->getPlayerX(); }
        while (cy != py) { map->movePlayer(0, py > cy ? 1 : -1); cy = map->getPlayerY(); }

        in.close();
        return true;
    } catch (...) {
        return false;
    }
}

bool SaveLoad::saveExists(const std::string& filename) {
    std::ifstream f(filename);
    return f.good();
}
