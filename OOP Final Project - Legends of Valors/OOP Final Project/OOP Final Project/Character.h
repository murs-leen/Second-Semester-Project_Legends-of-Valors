#pragma once
// 24F-0750_24F-0593_Character
#include <iostream>
#include <cstring>
#include "Constants.h"

class Character {
protected:
    char name[MAX_NAME_LEN];
    int health;
    int maxHealth;
    int mana;
    int maxMana;
    int attackPower;
    int defensePower;
    int level;
    int experience;

public:
    Character();
    Character(const char* nm, int hp, int mp, int atk, int def);
    virtual ~Character();

    virtual void showStats() const;
    const char* getName() const;
    int getHealth() const;
    int getMana() const;
    int getAttackPower() const;
    int getDefensePower() const;
    int getLevel() const;
    int getExperience() const;

    virtual void takeDamage(int dmg);
    virtual void heal(int amount);
    virtual bool isAlive() const; 
};

// Enemy
class Enemy : public Character {
public:
    Enemy();
    Enemy(const char* nm, int hp, int mp, int atk, int def, int lvl);
    virtual ~Enemy();

    virtual void showStats() const override; // redundant function
    virtual int calculateDamage();
};

// Goblin
class Goblin : public Enemy {
public:
    Goblin(int playerLevel);
};

// Dragon
class Dragon : public Enemy {
public:
    Dragon(int playerLevel);
};

// Boss
class Boss : public Enemy {
    int phase;

public:
    Boss(int playerLevel);
    void nextPhase();
    int getPhase() const;
};