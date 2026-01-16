#include <iostream>
#include "Shop.h"
// 24F-0750_24F-0593_Shop
using namespace std;

// Shop 
Shop::Shop() {
    availableItems[0] = new Weapon("Sword", 15, 50); 
    availableItems[1] = new Consumable("Health Potion", 20, 30); 
}

Shop::~Shop() {
    for (int i = 0; i < 2; i++) {
        delete availableItems[i]; 
        availableItems[i] = nullptr; 
    }
}

void Shop::displayItems() const {
    for (int i = 0; i < 2; i++) {
        cout << i + 1 << ". ";
        availableItems[i]->showDetails();
    }
}

Item* Shop::getItem(int index) const {
    if (index < 1 || index > 2) return nullptr; 
    return availableItems[index - 1]; 
}

void visitShop(Player& player) {
    Shop shop;
    shop.displayItems(); 
    cout << "Enter the number of the item you want to buy, or 0 to exit: ";
    int choice;
    cin >> choice;

    if (choice == 0) return; 
    Item* item = shop.getItem(choice);
    if (item) {
        player.buyItem(new Item(*item)); 
    }
    else {
        cout << "Invalid choice.\n"; 
    }
}