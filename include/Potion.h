#pragma once
#include "Item.h"

class Potion : public Item {
protected:
    int restoreAmount;
    std::string potionClass; // HealthPotion, ManaPotion

public:
    Potion(const std::string& name, const std::string& desc, int val,
           int restore, const std::string& pClass)
        : Item(name, desc, val, ItemType::POTION),
          restoreAmount(restore), potionClass(pClass) {}

    std::string getItemClass() const override { return "Potion"; }
    int getStatBonus() const override { return restoreAmount; }
    int getRestoreAmount() const { return restoreAmount; }
    const std::string& getPotionClass() const { return potionClass; }
};

class HealthPotion : public Potion {
public:
    HealthPotion(const std::string& name = "Health Potion", int restore = 30, int val = 20)
        : Potion(name, "Restores HP.", val, restore, "HealthPotion") {}
    std::string getItemClass() const override { return "HealthPotion"; }
};

class ManaPotion : public Potion {
public:
    ManaPotion(const std::string& name = "Mana Potion", int restore = 25, int val = 25)
        : Potion(name, "Restores Mana.", val, restore, "ManaPotion") {}
    std::string getItemClass() const override { return "ManaPotion"; }
};
