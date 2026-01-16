//#pragma once
//#define _CRT_SECURE_NO_WARNINGS
//
//#include <iostream>
//#include <cstring>
//#include <cstdlib>
//#include <ctime>
//#include <fstream>
//
//// 24F0750_24F0593-Game.h
//
//using namespace std;
//
//const int MAX_NAME_LEN = 30;
//const int MAX_INVENTORY = 20;
//const int MAP_ROWS = 3;
//const int MAP_COLS = 3;
//
//// Forward declarations for classes
//class Item;
//class Player;
//class Enemy;
//class Map;
//
//
//// Item Class and Derived Classes
//class Item {
//protected:
//    char name[MAX_NAME_LEN];
//    char type[MAX_NAME_LEN];
//    int quantity;
//public:
//    Item();
//    Item(const char* nm, const char* tp, int qty);
//    Item(const Item& other);
//
//    Item& operator=(const Item& other);
//
//    virtual ~Item() {}
//    virtual void showDetails() const;
//
//    const char* getName() const { return name; }
//    const char* getType() const { return type; }
//    int getQuantity() const { return quantity; }
//    void setQuantity(int q) { quantity = q; }
//    void increaseQuantity(int q) { quantity += q; }
//};
//
//class Weapon : public Item {
//    int damage;
//public:
//    Weapon();
//    Weapon(const char* nm, int dmg, int qty = 1);
//
//    virtual void showDetails() const override;
//
//    int getDamage() const { return damage; }
//};
//
//class Armor : public Item {
//    int defense;
//public:
//    Armor();
//
//    Armor(const char* nm, int def, int qty = 1);
//
//    virtual void showDetails() const override;
//    int getDefense() const { return defense; }
//};
//
//class Consumable : public Item {
//    int healAmount;
//public:
//    Consumable();
//    Consumable(const char* nm, int heal, int qty = 1);
//    virtual void showDetails() const override;
//    int getHealAmount() const { return healAmount; }
//};
//
//
//// Character Class and Enemy, Player derived classes
//
//class Character {
//protected:
//    char name[MAX_NAME_LEN];
//    int health;
//    int maxHealth;
//    int mana;
//    int maxMana;
//    int attackPower;
//    int defensePower;
//    int level;
//    int experience;
//public:
//    Character();
//    Character(const char* nm, int hp, int mp, int atk, int def);
//
//    virtual ~Character() {}
//    virtual void showStats() const;
//
//    const char* getName() const { return name; }
//    int getHealth() const { return health; }
//    int getMana() const { return mana; }
//    int getAttackPower() const { return attackPower; }
//    int getDefensePower() const { return defensePower; }
//    int getLevel() const { return level; }
//    int getExperience() const { return experience; }
//
//    virtual void takeDamage(int dmg);
//    virtual void heal(int amount);
//    virtual bool isAlive() const;
//};
//
//class Enemy : public Character {
//public:
//    Enemy();
//    Enemy(const char* nm, int hp, int mp, int atk, int def, int lvl);
//
//    virtual ~Enemy() {}
//    virtual void showStats() const override;
//    virtual int calculateDamage();
//};
//
//class Goblin : public Enemy {
//public:
//    Goblin(int playerLevel);
//};
//
//class Dragon : public Enemy {
//public:
//    Dragon(int playerLevel);
//};
//
//class Boss : public Enemy {
//    int phase;
//public:
//    Boss(int playerLevel);
//
//    void nextPhase();
//    int getPhase() const { return phase; }
//};
//
//class Player : public Character {
//    char playerClass[MAX_NAME_LEN];
//    Item* inventory[MAX_INVENTORY];
//    int inventoryCount;
//    int gold;
//public:
//    Player();
//    Player(const char* nm, const char* cls);
//    ~Player();
//
//    void initializeStats();
//    void initializeSkills();
//
//    const char* getPlayerClass() const { return playerClass; }
//    void showStats() const override;
//    void showInventory() const;
//    int findItemIndex(const char* itemName) const;
//    void addItem(Item* item);
//    void removeItem(const char* itemName);
//    void useConsumable(const char* itemName);
//    void gainXP(int amount);
//    void levelUp();
//
//    struct Skill {
//        char name[MAX_NAME_LEN];
//        int manaCost;
//        int damage;
//        int cooldown;
//        int currentCooldown;
//
//        Skill();
//        Skill(const char* nm, int mpCost, int dmg, int cd);
//
//        bool canUse() const;
//        void use();
//        void cooldownTick();
//    };
//
//    Skill playerSkills[3];
//
//    void reduceCooldowns();
//    bool combat(Player& player, Enemy& enemy);
//    void saveGame(const char* filename) const;
//    bool loadGame(const char* filename);
//    bool spendGold(int amount);
//    void earnGold(int amount);
//    int getGold() const { return gold; }
//};
//
//
//// Arena Class
//
//class Area {
//    char name[MAX_NAME_LEN];
//    bool locked;
//    bool visited;
//public:
//    Area();
//    Area(const char* nm, bool lock = false);
//    void describe() const;
//    const char* getName() const { return name; }
//    bool isLocked() const { return locked; }
//    void unlock() { locked = false; }
//    bool isVisited() const { return visited; }
//    void visit() { visited = true; }
//};
//
//class Map {
//    Area areas[MAP_ROWS][MAP_COLS];
//    int playerRow, playerCol;
//public:
//    Map();
//    void showCurrentLocation() const;
//    bool moveNorth();
//    bool moveSouth();
//    bool moveEast();
//    bool moveWest();
//    void explore();
//};
//
//
//// Game functions
//void showMainMenu();
//void playerCreation(Player& player);