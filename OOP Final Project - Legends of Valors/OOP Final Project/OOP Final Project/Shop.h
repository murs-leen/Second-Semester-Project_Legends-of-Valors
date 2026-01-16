#pragma once
// 24F-0750_24F-0593_Shop
#include "Player.h"

class Shop {
    Item* availableItems[2]; 

public:
    Shop();
    ~Shop();

    void displayItems() const; 
    Item* getItem(int index) const; 

};

void visitShop(Player& player);