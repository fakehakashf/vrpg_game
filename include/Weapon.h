#pragma once
#include "Item.h"

class Weapon : public Item {
protected:
    int attackBonus;
    std::string weaponClass; // Sword, Bow, Staff

public:
    Weapon(const std::string& name, const std::string& desc, int val,
           int atkBonus, const std::string& wClass)
        : Item(name, desc, val, ItemType::WEAPON),
          attackBonus(atkBonus), weaponClass(wClass) {}

    std::string getItemClass() const override { return "Weapon"; }
    int getStatBonus() const override { return attackBonus; }
    int getAttackBonus() const { return attackBonus; }
    const std::string& getWeaponClass() const { return weaponClass; }
};

class Sword : public Weapon {
public:
    Sword(const std::string& name = "Iron Sword", int atkBonus = 10, int val = 50)
        : Weapon(name, "A sturdy iron sword.", val, atkBonus, "Sword") {}
    std::string getItemClass() const override { return "Sword"; }
};

class Bow : public Weapon {
public:
    Bow(const std::string& name = "Wooden Bow", int atkBonus = 8, int val = 40)
        : Weapon(name, "A reliable wooden bow.", val, atkBonus, "Bow") {}
    std::string getItemClass() const override { return "Bow"; }
};

class Staff : public Weapon {
public:
    Staff(const std::string& name = "Oak Staff", int atkBonus = 12, int val = 60)
        : Weapon(name, "A staff imbued with magic.", val, atkBonus, "Staff") {}
    std::string getItemClass() const override { return "Staff"; }
};
