#pragma once
#include <string>

// Abstract base class for all living entities in the game
class Person {
protected:
    std::string name;
    int hp;
    int maxHp;

public:
    Person(const std::string& name, int maxHp)
        : name(name), hp(maxHp), maxHp(maxHp) {}

    virtual ~Person() = default;

    // Pure virtual — must be implemented by all derived classes
    virtual void attack() = 0;
    virtual std::string getType() const = 0;

    // Getters
    const std::string& getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    bool isAlive() const { return hp > 0; }

    // Setters
    void setName(const std::string& n) { name = n; }
    void setHp(int h) { hp = (h < 0) ? 0 : (h > maxHp ? maxHp : h); }
    void setMaxHp(int mh) { maxHp = mh; if (hp > maxHp) hp = maxHp; }

    void takeDamage(int dmg) {
        hp -= dmg;
        if (hp < 0) hp = 0;
    }

    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }
};
