#include "Player.h"
#include <cstring>
#include <ctime>
// 24F-0750_24F-0593_Player
using namespace std;

Player::Player() : Character() {
    strcpy_s(playerClass, sizeof(playerClass), "Unknown");
    inventoryCount = 0;
    gold = 100;
    for (int i = 0; i < MAX_INVENTORY; i++) inventory[i] = nullptr;
}

Player::Player(const char* nm, const char* cls) : Character() {
    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0'; // To ensure that the last character of the name is \0

    strncpy_s(playerClass, sizeof(playerClass), cls, MAX_NAME_LEN - 1);
    playerClass[MAX_NAME_LEN - 1] = '\0'; // To ensure that the last character of the name is \0

    inventoryCount = 0;
    gold = 100;
    for (int i = 0; i < MAX_INVENTORY; i++) inventory[i] = nullptr;
    initializeStats();
}


Player::~Player() {
    for (int i = 0; i < inventoryCount; i++) {
        delete inventory[i];
        inventory[i] = nullptr; // Removing the dangling pointers
    }
}

void Player::saveGame(const char* filename) const {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Failed to open file for saving.\n";
        return;
    }

    outFile << name << "\n";
    outFile << playerClass << "\n";
    outFile << health << " " << maxHealth << "\n";
    outFile << mana << " " << maxMana << "\n";
    outFile << attackPower << " " << defensePower << "\n";
    outFile << level << " " << experience << "\n";
    outFile << gold << "\n";

    outFile << inventoryCount << "\n";
    for (int i = 0; i < inventoryCount; i++) {
        outFile << inventory[i]->getName() << "\n";
        outFile << inventory[i]->getType() << "\n";
        outFile << inventory[i]->getQuantity() << "\n";             
    }                       

    outFile.close();
    cout << "Game saved successfully in plain text format.\n";
}

void Player::initializeStats() {
    if (strcmp(playerClass, "Warrior") == 0) {
        maxHealth = health = 180;
        maxMana = mana = 30;
        attackPower = 15;
        defensePower = 10;
    }
    else if (strcmp(playerClass, "Mage") == 0) {
        maxHealth = health = 100;
        maxMana = mana = 120;
        attackPower = 10;
        defensePower = 5;
    }
    else if (strcmp(playerClass, "Rogue") == 0) {
        maxHealth = health = 130;
        maxMana = mana = 60;
        attackPower = 12;
        defensePower = 7;
    }
    else {
        maxHealth = health = 120;
        maxMana = mana = 50;
        attackPower = 10;
        defensePower = 5;
    }
    level = 1;
    experience = 0;
}

void Player::showStats() const {
    cout << "=== Player Stats ===" << endl;
    cout << "Name: " << name << " Class: " << playerClass << endl;
    cout << "HP: " << health << "/" << maxHealth << " Mana: " << mana << "/" << maxMana << endl;
    cout << "Attack: " << attackPower << " Defense: " << defensePower << endl;
    cout << "Level: " << level << " XP: " << experience << "\n";
    cout << "Gold: " << gold << endl;
    showInventory();
}

void Player::showInventory() const {
    cout << "--- Inventory (" << inventoryCount << "/" << MAX_INVENTORY << ") ---" << endl;
    if (inventoryCount == 0) {
        cout << "Inventory is empty.\n";
        return;
    }
    for (int i = 0; i < inventoryCount; i++) {
        if (inventory[i] != nullptr) {
            cout << i + 1 << ". ";
            inventory[i]->showDetails();
        }
    }
}

void Player::addItem(Item* item) {
    if (inventoryCount >= MAX_INVENTORY) {
        cout << "Inventory full! Cannot add item.\n";
        delete item;
        return;
    }
    inventory[inventoryCount++] = item;
    cout << "Added " << item->getName() << " to inventory.\n";
}

void Player::buyItem(Item* item) {
    int itemCost = item->getQuantity(); 
    if (gold < itemCost) {
        cout << "Not enough gold to buy " << item->getName() << "!\n";
        delete item;
        return;
    }
    gold -= itemCost;
    addItem(item);
}

bool Player::combat(Enemy& enemy) {
    cout << "\n--- Battle Start ---\n";
    enemy.showStats();

    while (isAlive() && enemy.isAlive()) {
        cout << "\nYour turn. Choose action:\n1. Attack\n2. Defend\nChoice: ";
        int action;
        cin >> action;

        if (action == 1) {
            int damage = attackPower + (rand() % 6);
            enemy.takeDamage(damage);
            cout << "You dealt " << damage << " damage to " << enemy.getName() << "!\n";
        }
        else if (action == 2) {
            cout << "You brace yourself and reduce incoming damage.\n";
            defensePower += 5; 
        }

        if (enemy.isAlive()) {
            int enemyDamage = enemy.calculateDamage();
            takeDamage(enemyDamage);
            cout << enemy.getName() << " dealt " << enemyDamage << " damage to you!\n";
        }
    }

    if (isAlive()) {
        cout << "\nYou defeated " << enemy.getName() << "!\n";
        gainExperience(50 + (enemy.getLevel() * 10));
        return true;
    }
    else {
        cout << "\nYou were defeated by " << enemy.getName() << ".\n";
        return false;
    }
}

void Player::gainExperience(int xp) {
    experience += xp;
    cout << "You gained " << xp << " XP!\n";
    while (experience >= 100) {
        levelUp();
    }
}

void Player::levelUp() {
    experience -= 100;
    level++;
    maxHealth += 20;
    maxMana += 10;
    attackPower += 5;
    defensePower += 3;
    health = maxHealth;
    mana = maxMana;
    cout << "Congratulations! You leveled up to Level " << level << "!\n";
    cout << "Stats increased: +20 HP, +10 Mana, +5 Attack, +3 Defense\n";
}