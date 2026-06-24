#pragma once
#include "Person.h"
#include "Item.h"
#include "Inventory.h"
#include "Weapon.h"
#include "Armor.h"
#include "Potion.h"
#include <string>
#include <memory>

// Forward declaration
class Enemy;

// Abstract Character base class
class Character : public Person {
protected:
    int mana;
    int maxMana;
    int attack_stat;
    int defense;
    int speed;
    int level;
    int experience;
    int gold;
    int expToNextLevel;

    std::shared_ptr<Weapon> equippedWeapon;
    std::shared_ptr<Armor>  equippedArmor;

    Inventory<Item> inventory;

public:
    Character(const std::string& name, int maxHp, int maxMana,
              int atk, int def, int spd)
        : Person(name, maxHp),
          mana(maxMana), maxMana(maxMana),
          attack_stat(atk), defense(def), speed(spd),
          level(1), experience(0), gold(100), expToNextLevel(100),
          inventory(20) {}

    virtual ~Character() = default;

    // Pure virtual — polymorphic attack
    virtual void attack() = 0;
    virtual int  attack(Enemy* target) = 0;
    virtual int  attack(Enemy* target, float multiplier) = 0;
    virtual int  castSpell(Enemy* target) = 0;
    virtual std::string getType() const = 0;
    virtual std::string getClassName() const = 0;

    // Operator > compares levels
    bool operator>(const Character& other) const { return level > other.level; }
    bool operator<(const Character& other) const { return level < other.level; }

    // Operator + adds item to inventory
    Character& operator+(std::shared_ptr<Item> item) {
        inventory.addItem(item);
        return *this;
    }

    // Level up system
    void gainExperience(int exp) {
        experience += exp;
        while (experience >= expToNextLevel) {
            experience -= expToNextLevel;
            levelUp();
        }
    }

    virtual void levelUp() {
        level++;
        expToNextLevel = level * 100;
        maxHp += 15;
        hp = maxHp;
        maxMana += 10;
        mana = maxMana;
        attack_stat += 3;
        defense += 2;
        speed += 1;
    }

    // Equip methods
    void equipWeapon(std::shared_ptr<Weapon> w) { equippedWeapon = w; }
    void equipArmor(std::shared_ptr<Armor> a)   { equippedArmor = a; }

    // Getters
    int getMana() const { return mana; }
    int getMaxMana() const { return maxMana; }
    int getAttack() const {
        int bonus = equippedWeapon ? equippedWeapon->getAttackBonus() : 0;
        return attack_stat + bonus;
    }
    int getDefense() const {
        int bonus = equippedArmor ? equippedArmor->getDefenseBonus() : 0;
        return defense + bonus;
    }
    int getSpeed() const { return speed; }
    int getLevel() const { return level; }
    int getExperience() const { return experience; }
    int getExpToNextLevel() const { return expToNextLevel; }
    int getGold() const { return gold; }
    std::shared_ptr<Weapon> getEquippedWeapon() const { return equippedWeapon; }
    std::shared_ptr<Armor>  getEquippedArmor()  const { return equippedArmor; }
    Inventory<Item>& getInventory() { return inventory; }
    const Inventory<Item>& getInventory() const { return inventory; }
    int getBaseAttack() const { return attack_stat; }
    int getBaseDefense() const { return defense; }

    // Setters
    void setMana(int m) { mana = (m < 0) ? 0 : (m > maxMana ? maxMana : m); }
    void addGold(int g) { gold += g; }
    bool spendGold(int g) {
        if (gold < g) return false;
        gold -= g;
        return true;
    }

    void useMana(int amount) {
        mana -= amount;
        if (mana < 0) mana = 0;
    }

    bool usePotion() {
        for (int i = 0; i < inventory.size(); ++i) {
            auto item = inventory.getItem(i);
            if (item->getItemType() == ItemType::POTION) {
                auto potion = std::dynamic_pointer_cast<Potion>(item);
                if (potion) {
                    if (potion->getPotionClass() == "HealthPotion") {
                        heal(potion->getRestoreAmount());
                    } else {
                        setMana(mana + potion->getRestoreAmount());
                    }
                    inventory.removeItem(i);
                    return true;
                }
            }
        }
        return false;
    }
};
