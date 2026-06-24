#include "Mage.h"
#include "Enemy.h"
#include <algorithm>
#include <cstdio>

void Mage::attack() {
    printf("Mage casts a magic bolt for %d damage!\n", getAttack());
}

int Mage::attack(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Mage is dead and cannot attack!");
    if (!target)    throw InvalidMoveException("No target to attack!");

    // Magic ignores half of enemy defense
    int rawDmg = getAttack();
    int dmg = std::max(1, rawDmg - target->getDefense() / 4);
    target->takeDamage(dmg);
    return dmg;
}

int Mage::attack(Enemy* target, float multiplier) {
    if (!isAlive()) throw DeadCharacterException("Mage is dead!");
    if (!target)    throw InvalidMoveException("No target!");

    int rawDmg = (int)(getAttack() * multiplier);
    int dmg = std::max(1, rawDmg - target->getDefense() / 4);
    target->takeDamage(dmg);
    return dmg;
}

// Fireball: costs 30 mana, deals 2.5x damage ignoring defense
int Mage::castSpell(Enemy* target) {
    if (!isAlive()) throw DeadCharacterException("Mage is dead!");
    if (!target)    throw InvalidMoveException("No target!");
    if (mana < 30)  return -1;

    useMana(30);
    int dmg = std::max(1, (int)(getAttack() * 2.5f));
    target->takeDamage(dmg);
    return dmg;
}
