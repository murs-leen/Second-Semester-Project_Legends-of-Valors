#include "Item.h"
#include <iostream>
#include <cstring>
// 24F-0750_24F-0593_Item
using namespace std;

// Item 
Item::Item() : quantity(0) {
    name[0] = '\0';
    type[0] = '\0';
}

Item::Item(const char* nm, const char* tp, int qty) : quantity(qty) {
    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1); //strcpy_s(name,sizeof(name),nm,
    name[MAX_NAME_LEN - 1] = '\0';
    strncpy_s(type, sizeof(type), tp, MAX_NAME_LEN - 1);
    type[MAX_NAME_LEN - 1] = '\0';
}
Item::Item(const Item& other) : quantity(other.quantity) { // copy constructor
    strncpy_s(name, sizeof(name), other.name, MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0';
    strncpy_s(type, sizeof(type), other.type, MAX_NAME_LEN - 1);
    type[MAX_NAME_LEN - 1] = '\0';
}
Item& Item::operator=(const Item& other) {
    if (this != &other) {
        strncpy_s(name, sizeof(name), other.name, MAX_NAME_LEN - 1);
        name[MAX_NAME_LEN - 1] = '\0';
        strncpy_s(type, sizeof(type), other.type, MAX_NAME_LEN - 1);
        type[MAX_NAME_LEN - 1] = '\0';
        quantity = other.quantity;
    }
    return *this;
}

Item::~Item() {}

void Item::showDetails() const {
    cout << name << " (x" << quantity << ") - Type: " << type << endl;
}

const char* Item::getName() const { 
    return name; 
}
const char* Item::getType() const { 
    return type; 
}
int Item::getQuantity() const { 
    return quantity; 
}
void Item::setQuantity(int q) {
    quantity = q; 
}
void Item::increaseQuantity(int q) {
    quantity += q; 
}

// Weapon 
Weapon::Weapon() : Item(), damage(0) {
    strncpy_s(type, sizeof(type), "Weapon", MAX_NAME_LEN - 1);
    type[MAX_NAME_LEN - 1] = '\0';
}

Weapon::Weapon(const char* nm, int dmg, int qty) : Item(nm, "Weapon", qty), damage(dmg) {}

void Weapon::showDetails() const {
    cout << "[Weapon] " << name << " Damage: " << damage << " Qty: " << quantity << endl;
}

int Weapon::getDamage() const { return damage; }

// Armor 
Armor::Armor() : Item(), defense(0) {
    strncpy_s(type, sizeof(type), "Armor", MAX_NAME_LEN - 1);
    type[MAX_NAME_LEN - 1] = '\0';
}

Armor::Armor(const char* nm, int def, int qty) : Item(nm, "Armor", qty), defense(def) {}

void Armor::showDetails() const {
    cout << "[Armor] " << name << " Defense: " << defense << " Qty: " << quantity << endl;
}

int Armor::getDefense() const { 
    return defense; 
}

// Consumable 
Consumable::Consumable() : Item(), healAmount(0) {
    strncpy_s(type, sizeof(type), "Consumable", MAX_NAME_LEN - 1);
    type[MAX_NAME_LEN - 1] = '\0';
}

Consumable::Consumable(const char* nm, int heal, int qty) : Item(nm, "Consumable", qty), healAmount(heal) {}

void Consumable::showDetails() const {
    cout << "[Consumable] " << name << " Heals: " << healAmount << " Qty: " << quantity << endl;
}

int Consumable::getHealAmount() const { 
    return healAmount; 
}