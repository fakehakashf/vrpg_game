#include "Dragon.h"
#include "Character.h"
#include <algorithm>
#include <cstdio>

void Dragon::attack() {
    printf("Dragon breathes fire for %d damage!\n", attack_stat);
}

int Dragon::attackCharacter(Character* target) {
    if (!isAlive()) return 0;
    if (!target)    throw InvalidMoveException("No target!");
    if (!target->isAlive()) throw DeadCharacterException("Target is already dead!");

    // Dragon fire partially bypasses armor
    int dmg = std::max(1, attack_stat - target->getDefense() / 3);
    target->takeDamage(dmg);
    return dmg;
}
