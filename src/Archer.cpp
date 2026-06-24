#include "Archer.h"
#include "Enemy.h"
#include <algorithm>
#include <cstdio>

void Archer::attack() {
    printf("Archer fires an arrow for %d damage!\n", getAttack());
}

int Archer::attack(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Archer is dead and cannot attack!");
    if (!target)    throw InvalidMoveException("No target to attack!");

    // Archer has a 20% crit chance based on speed
    int rawDmg = getAttack();
    bool crit = (rand() % 100) < (speed * 2);
    if (crit) rawDmg = (int)(rawDmg * 1.5f);

    int dmg = std::max(1, rawDmg - target->getDefense() / 3);
    target->takeDamage(dmg);
    return dmg;
}

int Archer::attack(Enemy* target, float multiplier) {
    if (!isAlive()) throw DeadCharacterException("Archer is dead!");
    if (!target)    throw InvalidMoveException("No target!");

    int rawDmg = (int)(getAttack() * multiplier);
    int dmg = std::max(1, rawDmg - target->getDefense() / 3);
    target->takeDamage(dmg);
    return dmg;
}

// Multi-Shot: costs 25 mana, hits 3 times for 0.6x each
int Archer::castSpell(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Archer is dead!");
    if (!target)    throw InvalidMoveException("No target!");
    if (mana < 25)  return -1;

    useMana(25);
    int total = 0;
    for (int i = 0; i < 3; ++i) {
        int dmg = std::max(1, (int)(getAttack() * 0.6f) - target->getDefense() / 4);
        target->takeDamage(dmg);
        total += dmg;
        if (!target->isAlive()) break;
    }
    return total;
}
