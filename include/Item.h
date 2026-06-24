#pragma once
#include <string>
#include <stdexcept>

// Custom exceptions
class InvalidMoveException : public std::exception {
    std::string msg;
public:
    explicit InvalidMoveException(const std::string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class DeadCharacterException : public std::exception {
    std::string msg;
public:
    explicit DeadCharacterException(const std::string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class EmptyInventoryException : public std::exception {
    std::string msg;
public:
    explicit EmptyInventoryException(const std::string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

enum class ItemType {
    WEAPON,
    ARMOR,
    POTION
};

// Abstract base class for all items
class Item {
protected:
    std::string name;
    std::string description;
    int value; // gold cost
    ItemType itemType;

public:
    Item(const std::string& name, const std::string& desc, int val, ItemType type)
        : name(name), description(desc), value(val), itemType(type) {}

    virtual ~Item() = default;

    // Pure virtual
    virtual std::string getItemClass() const = 0;
    virtual int getStatBonus() const = 0;

    // Getters
    const std::string& getName() const { return name; }
    const std::string& getDescription() const { return description; }
    int getValue() const { return value; }
    ItemType getItemType() const { return itemType; }
};
