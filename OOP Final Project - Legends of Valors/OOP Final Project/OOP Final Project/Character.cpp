#include "Character.h"
#include <iostream>
#include <ctime>
#include <cstring>
// 24F-0750_24F-0593_Character
using namespace std;

// Character
Character::Character() { // player states..
    name[0] = '\0';
    health = maxHealth = 100;
    mana = maxMana = 50;
    attackPower = 10;
    defensePower = 5;
    level = 1;
    experience = 0;
}

Character::Character(const char* nm, int hp, int mp, int atk, int def) {
    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0';
    health = maxHealth = hp;
    mana = maxMana = mp;
    attackPower = atk;
    defensePower = def;
    level = 1;
    experience = 0;
}

int Character::getLevel() const {
    return level;
}

const char* Character::getName() const {
    return name;
}

int Character::getHealth() const {
    return health;
}

int Character::getMana() const {
    return mana;
}

int Character::getAttackPower() const {
    return attackPower;
}

int Character::getDefensePower() const {
    return defensePower;
}

int Character::getExperience() const {
    return experience;
}

Character::~Character() {}

void Character::showStats() const {
    cout << "Name: " << name << "\nHP: " << health << "/" << maxHealth << "\nMana: " << mana << "/" << maxMana << endl;
    cout << "Attack: " << attackPower << " Defense: " << defensePower << endl;
    cout << "Level: " << level << " XP: " << experience << endl;
}

// how character recieve damage when attacked in the game...
void Character::takeDamage(int dmg) { 
    int damageTaken = dmg - defensePower;
    if (damageTaken < 0) damageTaken = 0;
    health -= damageTaken;
    if (health < 0) health = 0;
    cout << name << " takes " << damageTaken << " damage! (HP left: " << health << ")" << endl;
}

void Character::heal(int amount) {
    health += amount;
    if (health > maxHealth) health = maxHealth; // MAX HEALTH = 100
    cout << name << " heals " << amount << " HP. (HP: " << health << "/" << maxHealth << ")" << endl;
}

bool Character::isAlive() const {
    return health > 0;
}

// Enemy 
Enemy::Enemy() : Character() {}

Enemy::Enemy(const char* nm, int hp, int mp, int atk, int def, int lvl)
    : Character(nm, hp, mp, atk, def) {
    level = lvl;
}

Enemy::~Enemy() {}

void Enemy::showStats() const {
    cout << "--- Enemy Stats ---" << endl;
    cout << "Name: " << name << endl;
    cout << "HP: " << health << "/" << maxHealth << endl;
    cout << "Attack: " << attackPower << " Defense: " << defensePower << endl;
    cout << "Level: " << level << endl;
}

int Enemy::calculateDamage() {
    return attackPower + (rand() % 5);
}

// Goblin 
Goblin::Goblin(int playerLevel) {
    strncpy_s(name, sizeof(name), "Goblin", MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0';
    level = playerLevel;
    maxHealth = health = 50 + 10 * playerLevel;
    maxMana = mana = 10;
    attackPower = 8 + 2 * playerLevel;
    defensePower = 3 + playerLevel;
}

// Dragon
Dragon::Dragon(int playerLevel) {
    strncpy_s(name, sizeof(name), "Dragon", MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0';
    level = playerLevel + 3;
    maxHealth = health = 200 + 30 * playerLevel;
    maxMana = mana = 80;
    attackPower = 20 + 5 * playerLevel;
    defensePower = 15 + 3 * playerLevel;
}

// Boss 
Boss::Boss(int playerLevel) : Enemy() {
    strncpy_s(name, sizeof(name), "Final Boss", MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0';
    level = playerLevel + 5;
    maxHealth = health = 300 + 50 * playerLevel;
    maxMana = mana = 150;
    attackPower = 35 + 7 * playerLevel;
    defensePower = 20 + 5 * playerLevel;
    phase = 1; 
}

void Boss::nextPhase() {
    if (phase < 3) {
        phase++;
        attackPower += 10;
        defensePower += 5;
        maxHealth += 100;
        health = maxHealth;
        cout << "Boss transforms into phase " << phase << "! Its power increases!" << endl;
    }
}
                                                                                                             
int Boss::getPhase() const {
    return phase;
}