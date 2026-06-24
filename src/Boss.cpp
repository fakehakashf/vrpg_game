#include "Boss.h"
#include "Character.h"
#include <algorithm>
#include <cstdio>

void Boss::attack() {
    printf("Dark Lord unleashes chaos for %d damage!\n", attack_stat);
}

int Boss::attackCharacter(Character* target) {
    if (!isAlive()) return 0;
    if (!target)    throw InvalidMoveException("No target!");
    if (!target->isAlive()) throw DeadCharacterException("Target is already dead!");

    checkPhase();

    // Phase 2: double strike
    if (phase == 2) {
        int dmg1 = std::max(1, attack_stat - target->getDefense() / 2);
        int dmg2 = std::max(1, (attack_stat / 2) - target->getDefense() / 3);
        target->takeDamage(dmg1 + dmg2);
        return dmg1 + dmg2;
    }

    int dmg = std::max(1, attack_stat - target->getDefense() / 2);
    target->takeDamage(dmg);
    return dmg;
}
