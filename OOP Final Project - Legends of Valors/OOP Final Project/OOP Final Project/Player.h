#pragma once
// 24F-0750_24F-0593_Player
#include "Character.h"
#include "Item.h"
#include <iostream>
#include <fstream>

class Player : public Character {
    char playerClass[MAX_NAME_LEN];
    Item* inventory[MAX_INVENTORY]; // aggregation
    int inventoryCount;
    int gold;

public:
    Player();
    Player(const char* nm, const char* cls);
    ~Player();

    void saveGame(const char* filename) const;                                                      
    void initializeStats();
    void showStats() const override;
    void showInventory() const;
    void addItem(Item* item);
    void buyItem(Item* item);
    bool combat(Enemy& enemy);
    void gainExperience(int xp);
    void levelUp();
};