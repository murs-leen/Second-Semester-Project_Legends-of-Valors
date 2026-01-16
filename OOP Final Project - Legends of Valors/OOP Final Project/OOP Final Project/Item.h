#pragma once
// 24F-0750_24F-0593_Item
#include "Constants.h"
#include <iostream>
#include <cstring>

class Item {
protected:
    char name[MAX_NAME_LEN];
    char type[MAX_NAME_LEN];
    int quantity;

public:
    Item();
    Item(const char* nm, const char* tp, int qty);
    Item(const Item& other);
    Item& operator=(const Item& other);
    virtual ~Item();

    virtual void showDetails() const;
    const char* getName() const;
    const char* getType() const;
    int getQuantity() const;
    void setQuantity(int q);
    void increaseQuantity(int q);
};

class Weapon : public Item {
    int damage;

public:
    Weapon();
    Weapon(const char* nm, int dmg, int qty = 1);
    virtual void showDetails() const override;
    int getDamage() const;
};

class Armor : public Item {
    int defense;

public:
    Armor();
    Armor(const char* nm, int def, int qty = 1);
    virtual void showDetails() const override;
    int getDefense() const;
};

class Consumable : public Item {
    int healAmount;
public:
    Consumable();
    Consumable(const char* nm, int heal, int qty = 1);
    virtual void showDetails() const override;
    int getHealAmount() const;
};