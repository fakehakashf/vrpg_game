#include "Healer.h"
#include "Enemy.h"
#include <algorithm>
#include <cstdio>

void Healer::attack() {
    printf("Healer strikes with staff for %d damage!\n", getAttack());
}

int Healer::attack(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Healer is dead and cannot attack!");
    if (!target)    throw InvalidMoveException("No target to attack!");

    int rawDmg = getAttack();
    int dmg = std::max(1, rawDmg - target->getDefense() / 2);
    target->takeDamage(dmg);
    return dmg;
}

int Healer::attack(Enemy* target, float multiplier) {
    if (!isAlive()) throw DeadCharacterException("Healer is dead!");
    if (!target)    throw InvalidMoveException("No target!");

    int rawDmg = (int)(getAttack() * multiplier);
    int dmg = std::max(1, rawDmg - target->getDefense() / 2);
    target->takeDamage(dmg);
    return dmg;
}

// Holy Light: costs 25 mana, heals self for large amount
int Healer::castSpell(Enemy* /*target*/) {
    if (!isAlive()) throw DeadCharacterException("Healer is dead!");
    if (mana < 25)  return -1;

    useMana(25);
    int healAmt = 40 + (level * 5);
    heal(healAmt);
    return healAmt; // positive = healed
}
