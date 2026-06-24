#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "Item.h"

// Template inventory that can store any Item subtype
template<typename T>
class Inventory {
private:
    std::vector<std::shared_ptr<T>> items;
    int capacity;

public:
    explicit Inventory(int cap = 20) : capacity(cap) {}

    // Operator + to add item to inventory
    Inventory<T>& operator+(std::shared_ptr<T> item) {
        addItem(item);
        return *this;
    }

    bool addItem(std::shared_ptr<T> item) {
        if ((int)items.size() >= capacity) return false;
        items.push_back(item);
        return true;
    }

    bool removeItem(int index) {
        if (index < 0 || index >= (int)items.size()) return false;
        items.erase(items.begin() + index);
        return true;
    }

    std::shared_ptr<T> getItem(int index) const {
        if (index < 0 || index >= (int)items.size()) {
            throw EmptyInventoryException("Invalid inventory index: " + std::to_string(index));
        }
        return items[index];
    }

    int size() const { return (int)items.size(); }
    bool isEmpty() const { return items.empty(); }
    int getCapacity() const { return capacity; }

    const std::vector<std::shared_ptr<T>>& getItems() const { return items; }

    void clear() { items.clear(); }
};
