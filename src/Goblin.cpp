#include "Goblin.h"
#include "Character.h"
#include <algorithm>
#include <cstdio>

void Goblin::attack() {
    printf("Goblin scratches for %d damage!\n", attack_stat);
}

int Goblin::attackCharacter(Character* target) {
    if (!isAlive()) return 0;
    if (!target)    throw InvalidMoveException("No target!");
    if (!target->isAlive()) throw DeadCharacterException("Target is already dead!");

    int dmg = std::max(1, attack_stat - target->getDefense() / 2);
    target->takeDamage(dmg);
    return dmg;
}
