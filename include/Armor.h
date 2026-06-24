#pragma once
#include "Item.h"

class Armor : public Item {
protected:
    int defenseBonus;
    std::string armorClass; // Shield, Robe

public:
    Armor(const std::string& name, const std::string& desc, int val,
          int defBonus, const std::string& aClass)
        : Item(name, desc, val, ItemType::ARMOR),
          defenseBonus(defBonus), armorClass(aClass) {}

    std::string getItemClass() const override { return "Armor"; }
    int getStatBonus() const override { return defenseBonus; }
    int getDefenseBonus() const { return defenseBonus; }
    const std::string& getArmorClass() const { return armorClass; }
};

class Shield : public Armor {
public:
    Shield(const std::string& name = "Wooden Shield", int defBonus = 8, int val = 45)
        : Armor(name, "A sturdy wooden shield.", val, defBonus, "Shield") {}
    std::string getItemClass() const override { return "Shield"; }
};

class Robe : public Armor {
public:
    Robe(const std::string& name = "Mage Robe", int defBonus = 5, int val = 35)
        : Armor(name, "A robe that enhances magical defense.", val, defBonus, "Robe") {}
    std::string getItemClass() const override { return "Robe"; }
};
