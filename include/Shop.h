#pragma once
#include "Character.h"
#include "Item.h"
#include <vector>
#include <memory>
#include <string>

struct ShopItem {
    std::shared_ptr<Item> item;
    int price;
    bool sold;
};

class Shop {
private:
    std::vector<ShopItem> stock;
    std::string shopName;

public:
    Shop();
    void initStock();

    bool buyItem(int index, Character* buyer);
    const std::vector<ShopItem>& getStock() const { return stock; }
    const std::string& getName() const { return shopName; }
    int getStockSize() const { return (int)stock.size(); }
};
