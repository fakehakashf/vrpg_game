#include "Shop.h"
#include "Weapon.h"
#include "Armor.h"
#include "Potion.h"

Shop::Shop() : shopName("The Wanderer's Shop") {
    initStock();
}

void Shop::initStock() {
    stock.clear();

    stock.push_back({ std::make_shared<Sword>("Iron Sword",    12, 50),  50,  false });
    stock.push_back({ std::make_shared<Sword>("Steel Sword",   20, 100), 100, false });
    stock.push_back({ std::make_shared<Bow>("Wooden Bow",      10, 40),  40,  false });
    stock.push_back({ std::make_shared<Bow>("Elven Bow",       18, 90),  90,  false });
    stock.push_back({ std::make_shared<Staff>("Oak Staff",     14, 55),  55,  false });
    stock.push_back({ std::make_shared<Staff>("Crystal Staff", 25, 120), 120, false });
    stock.push_back({ std::make_shared<Shield>("Wood Shield",  8,  45),  45,  false });
    stock.push_back({ std::make_shared<Shield>("Iron Shield",  15, 80),  80,  false });
    stock.push_back({ std::make_shared<Robe>("Silk Robe",      6,  35),  35,  false });
    stock.push_back({ std::make_shared<Robe>("Arcane Robe",    12, 75),  75,  false });
    stock.push_back({ std::make_shared<HealthPotion>("Health Potion", 30, 20), 20, false });
    stock.push_back({ std::make_shared<HealthPotion>("Mega Potion",   60, 40), 40, false });
    stock.push_back({ std::make_shared<ManaPotion>("Mana Potion",    25, 25),  25, false });
    stock.push_back({ std::make_shared<ManaPotion>("Elixir",         50, 50),  50, false });
}

bool Shop::buyItem(int index, Character* buyer) {
    if (index < 0 || index >= (int)stock.size()) return false;
    auto& si = stock[index];
    if (si.sold) return false;
    if (!buyer->spendGold(si.price)) return false;

    // Add to inventory or equip
    auto item = si.item;
    if (item->getItemType() == ItemType::WEAPON) {
        auto w = std::dynamic_pointer_cast<Weapon>(item);
        if (w) buyer->equipWeapon(w);
    } else if (item->getItemType() == ItemType::ARMOR) {
        auto a = std::dynamic_pointer_cast<Armor>(item);
        if (a) buyer->equipArmor(a);
    } else {
        buyer->getInventory().addItem(item);
    }

    si.sold = true;
    return true;
}
