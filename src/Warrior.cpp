#include "Warrior.h"
#include "Enemy.h"
#include <algorithm>
#include <cstdio>

void Warrior::attack() {
    printf("Warrior swings sword for %d damage!\n", getAttack());
}

int Warrior::attack(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Warrior is dead and cannot attack!");
    if (!target)    throw InvalidMoveException("No target to attack!");

    int rawDmg = getAttack();
    int dmg = std::max(1, rawDmg - target->getDefense() / 2);
    target->takeDamage(dmg);
    return dmg;
}

int Warrior::attack(Enemy* target, float multiplier) {
    if (!isAlive()) throw DeadCharacterException("Warrior is dead and cannot attack!");
    if (!target)    throw InvalidMoveException("No target to attack!");

    int rawDmg = (int)(getAttack() * multiplier);
    int dmg = std::max(1, rawDmg - target->getDefense() / 2);
    target->takeDamage(dmg);
    return dmg;
}

// Power Strike: costs 20 mana, deals 2x damage
int Warrior::castSpell(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Warrior is dead!");
    if (!target)    throw InvalidMoveException("No target!");
    if (mana < 20)  return -1; // not enough mana

    useMana(20);
    return attack(target, 2.0f);
}
