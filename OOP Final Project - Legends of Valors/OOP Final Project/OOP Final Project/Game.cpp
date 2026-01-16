//#include "Game.h"
//
//// 24F0750_24F0593-Game.cpp
//
//// Item Class and Derived Classes
//Item::Item() : quantity(0) {
//    name[0] = '\0';
//    type[0] = '\0';
//}
//
//Item::Item(const char* nm, const char* tp, int qty) : quantity(qty) {
//    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    strncpy_s(type, sizeof(type), tp, MAX_NAME_LEN - 1);
//    type[MAX_NAME_LEN - 1] = '\0';
//}
//
//Item::Item(const Item& other) : quantity(other.quantity) {
//    strncpy_s(name, sizeof(name), other.name, MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    strncpy_s(type, sizeof(type), other.type, MAX_NAME_LEN - 1);
//    type[MAX_NAME_LEN - 1] = '\0';
//}
//
//Item& Item::operator=(const Item& other) {
//    if (this != &other) {
//        strncpy_s(name, sizeof(name), other.name, MAX_NAME_LEN - 1);
//        name[MAX_NAME_LEN - 1] = '\0';
//        strncpy_s(type, sizeof(type), other.type, MAX_NAME_LEN - 1);
//        type[MAX_NAME_LEN - 1] = '\0';
//        quantity = other.quantity;
//    }
//    return *this;
//}
//
//void Item::showDetails() const {
//    cout << name << " (x" << quantity << ") - Type: " << type << endl;
//}
//
//Weapon::Weapon() : Item(), damage(0) {
//    strcpy_s(type, sizeof(type), "Weapon"); 
//}
//Weapon::Weapon(const char* nm, int dmg, int qty) : Item(nm, "Weapon", qty), damage(dmg) {}
//void Weapon::showDetails() const {
//    cout << "[Weapon] " << name << " Damage: " << damage << " Qty: " << quantity << endl;
//}
//
//Armor::Armor() : Item(), defense(0) { 
//    strcpy_s(type, sizeof(type), "Armor");
//}
//Armor::Armor(const char* nm, int def, int qty) : Item(nm, "Armor", qty), defense(def) {}
//void Armor::showDetails() const {
//    cout << "[Armor] " << name << " Defense: " << defense << " Qty: " << quantity << endl;
//}
//
//Consumable::Consumable() : Item(), healAmount(0) { 
//    strcpy_s(type, sizeof(type), "Consumable"); 
//}
//Consumable::Consumable(const char* nm, int heal, int qty) : Item(nm, "Consumable", qty), healAmount(heal) {}
//void Consumable::showDetails() const {
//    cout << "[Consumable] " << name << " Heals: " << healAmount << " Qty: " << quantity << endl;
//}
//
//// Character Class and Enemy, Player derived classes
//
//Character::Character() {
//    name[0] = '\0'; health = 100; maxHealth = 100; mana = 50; maxMana = 50;
//    attackPower = 10; defensePower = 5; level = 1; experience = 0;
//}
//
//Character::Character(const char* nm, int hp, int mp, int atk, int def) {
//    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    health = maxHealth = hp;
//    mana = maxMana = mp;
//    attackPower = atk;
//    defensePower = def;
//    level = 1;
//    experience = 0;
//}
//
//void Character::showStats() const {
//    cout << "Name: " << name << "\nHP: " << health << "/" << maxHealth << "\nMana: " << mana << "/" << maxMana << endl;
//    cout << "Attack: " << attackPower << " Defense: " << defensePower << endl;
//    cout << "Level: " << level << " XP: " << experience << endl;
//}
//
//void Character::takeDamage(int dmg) {
//    int damageTaken = dmg - defensePower;
//    if (damageTaken < 0) damageTaken = 0;
//    health -= damageTaken;
//    if (health < 0) health = 0;
//    cout << name << " takes " << damageTaken << " damage! (HP left: " << health << ")" << endl;
//}
//
//void Character::heal(int amount) {
//    health += amount;
//    if (health > maxHealth) health = maxHealth;
//    cout << name << " heals " << amount << " HP. (HP: " << health << ")" << endl;
//}
//
//bool Character::isAlive() const {
//    return health > 0;
//}
//
//Enemy::Enemy() : Character() {}
//Enemy::Enemy(const char* nm, int hp, int mp, int atk, int def, int lvl)
//    : Character(nm, hp, mp, atk, def) {
//    level = lvl;
//}
//
//void Enemy::showStats() const {
//    cout << "--- Enemy Stats ---" << endl;
//    cout << "Name: " << name << endl;
//    cout << "HP: " << health << "/" << maxHealth << endl;
//    cout << "Attack: " << attackPower << " Defense: " << defensePower << endl;
//    cout << "Level: " << level << endl;
//}
//
//int Enemy::calculateDamage() {
//    return attackPower + (rand() % 5);
//}
//
//Goblin::Goblin(int playerLevel) {
//    strncpy_s(name, sizeof(name), "Goblin", MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    level = playerLevel;
//    maxHealth = health = 50 + 10 * playerLevel;
//    maxMana = mana = 10;
//    attackPower = 8 + 2 * playerLevel;
//    defensePower = 3 + playerLevel;
//}
//
//Dragon::Dragon(int playerLevel) {
//    strncpy_s(name, sizeof(name), "Dragon", MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    level = playerLevel + 3;
//    maxHealth = health = 200 + 30 * playerLevel;
//    maxMana = mana = 80;
//    attackPower = 20 + 5 * playerLevel;
//    defensePower = 15 + 3 * playerLevel;
//}
//
//Boss::Boss(int playerLevel) : phase(1) {
//    strncpy_s(name, sizeof(name), "Final Boss", MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    level = playerLevel + 5;
//    maxHealth = health = 300 + 50 * playerLevel;
//    maxMana = mana = 150;
//    attackPower = 35 + 7 * playerLevel;
//    defensePower = 20 + 5 * playerLevel;
//}
//
//void Boss::nextPhase() {
//    if (phase < 3) {
//        phase++;
//        attackPower += 10;
//        defensePower += 5;
//        maxHealth += 100;
//        health = maxHealth;
//        cout << "Boss transforms into phase " << phase << "! Its power increases!" << endl;
//    }
//}
//
//Player::Player() : Character() {
//    strcpy_s(playerClass, sizeof(playerClass), "Unknown");
//    inventoryCount = 0;
//    gold = 100;
//    for (int i = 0; i < MAX_INVENTORY; i++) inventory[i] = nullptr;
//}
//
//Player::Player(const char* nm, const char* cls) : Character() {
//    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//    strncpy_s(playerClass, sizeof(playerClass), cls, MAX_NAME_LEN - 1);
//    playerClass[MAX_NAME_LEN - 1] = '\0';
//    inventoryCount = 0;
//    gold = 100;
//    for (int i = 0; i < MAX_INVENTORY; i++) inventory[i] = nullptr;
//    initializeStats();
//    initializeSkills();
//}
//
//Player::~Player() {
//    for (int i = 0; i < inventoryCount; i++) {
//        if (inventory[i]) {
//            delete inventory[i];
//            inventory[i] = nullptr;
//        }
//    }
//}
//
//void Player::initializeStats() {
//    if (strcmp(playerClass, "Warrior") == 0) {
//        maxHealth = health = 180;
//        maxMana = mana = 30;
//        attackPower = 15;
//        defensePower = 10;
//    }
//    else if (strcmp(playerClass, "Mage") == 0) {
//        maxHealth = health = 100;
//        maxMana = mana = 120;
//        attackPower = 10;
//        defensePower = 5;
//    }
//    else if (strcmp(playerClass, "Rogue") == 0) {
//        maxHealth = health = 130;
//        maxMana = mana = 60;
//        attackPower = 12;
//        defensePower = 7;
//    }
//    else {
//        maxHealth = health = 120;
//        maxMana = mana = 50;
//        attackPower = 10;
//        defensePower = 5;
//    }
//    level = 1;
//    experience = 0;
//}
//
//void Player::showStats() const {
//    cout << "=== Player Stats ===" << endl;
//    cout << "Name: " << name << " Class: " << playerClass << endl;
//    cout << "HP: " << health << "/" << maxHealth << " Mana: " << mana << "/" << maxMana << endl;
//    cout << "Attack: " << attackPower << " Defense: " << defensePower << endl;
//    cout << "Level: " << level << " XP: " << experience << endl;
//    cout << "Gold: " << gold << endl;
//    showInventory();
//}
//
//void Player::showInventory() const {
//    cout << "--- Inventory (" << inventoryCount << "/" << MAX_INVENTORY << ") ---" << endl;
//    if (inventoryCount == 0) {
//        cout << "Empty" << endl;
//        return;
//    }
//    for (int i = 0; i < inventoryCount; i++) {
//        cout << i + 1 << ". ";
//        inventory[i]->showDetails();
//    }
//}
//
//int Player::findItemIndex(const char* itemName) const {
//    for (int i = 0; i < inventoryCount; i++) {
//        if (strcmp(inventory[i]->getName(), itemName) == 0) return i;
//    }
//    return -1;
//}
//
//void Player::addItem(Item* item) {
//    if (inventoryCount >= MAX_INVENTORY) {
//        cout << "Inventory full! Cannot add item." << endl;
//        delete item;
//        return;
//    }
//    int idx = findItemIndex(item->getName());
//    if (idx != -1) {
//        inventory[idx]->setQuantity(inventory[idx]->getQuantity() + item->getQuantity());
//        cout << "Stacked " << item->getQuantity() << " " << item->getName() << "(s) in inventory." << endl;
//        delete item;
//        return;
//    }
//    inventory[inventoryCount++] = item;
//    cout << "Added " << item->getName() << " to inventory." << endl;
//}
//
//void Player::removeItem(const char* itemName) {
//    int idx = findItemIndex(itemName);
//    if (idx == -1) {
//        cout << "Item not found in inventory." << endl;
//        return;
//    }
//    delete inventory[idx];
//    for (int i = idx; i < inventoryCount - 1; i++) {
//        inventory[i] = inventory[i + 1];
//    }
//    inventory[inventoryCount - 1] = nullptr;
//    inventoryCount--;
//    cout << "Removed " << itemName << " from inventory." << endl;
//}
//
//void Player::useConsumable(const char* itemName) {
//    int idx = findItemIndex(itemName);
//    if (idx == -1) {
//        cout << "No such consumable item." << endl;
//        return;
//    }
//    if (strcmp(inventory[idx]->getType(), "Consumable") != 0) {
//        cout << "That is not a consumable item." << endl;
//        return;
//    }
//    Consumable* con = dynamic_cast<Consumable*>(inventory[idx]);
//    if (con) {
//        heal(con->getHealAmount());
//        int newQty = con->getQuantity() - 1;
//        if (newQty <= 0) {
//            removeItem(itemName);
//        }
//        else {
//            con->setQuantity(newQty);
//            cout << itemName << " quantity reduced to " << newQty << endl;
//        }
//    }
//}
//
//void Player::gainXP(int amount) {
//    experience += amount;
//    cout << "Gained " << amount << " XP." << endl;
//    while (experience >= level * 100) {
//        experience -= level * 100;
//        levelUp();
//    }
//}
//
//void Player::levelUp() {
//    level++;
//    maxHealth += 20;
//    health = maxHealth;
//    maxMana += 10;
//    mana = maxMana;
//    attackPower += 5;
//    defensePower += 2;
//    cout << "Level up! You are now level " << level << "!" << endl;
//}
//
//Player::Skill::Skill() : manaCost(0), damage(0), cooldown(0), currentCooldown(0) {
//    name[0] = '\0';
//}
//
//Player::Skill::Skill(const char* nm, int mpCost, int dmg, int cd) : manaCost(mpCost), damage(dmg), cooldown(cd), currentCooldown(0) {
//    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//}
//
//bool Player::Skill::canUse() const {
//    return currentCooldown == 0;
//}
//
//void Player::Skill::use() {
//    currentCooldown = cooldown;
//}
//
//void Player::Skill::cooldownTick() {
//    if (currentCooldown > 0) currentCooldown--;
//}
//
//void Player::initializeSkills() {
//    if (strcmp(playerClass, "Warrior") == 0) {
//        playerSkills[0] = Skill("Power Strike", 10, 30, 2);
//        playerSkills[1] = Skill("Shield Bash", 15, 20, 3);
//        playerSkills[2] = Skill("War Cry", 20, 0, 4);
//    }
//    else if (strcmp(playerClass, "Mage") == 0) {
//        playerSkills[0] = Skill("Fireball", 20, 40, 3);
//        playerSkills[1] = Skill("Ice Spike", 15, 25, 2);
//        playerSkills[2] = Skill("Arcane Shield", 25, 0, 4);
//    }
//    else if (strcmp(playerClass, "Rogue") == 0) {
//        playerSkills[0] = Skill("Backstab", 10, 35, 2);
//        playerSkills[1] = Skill("Poison Dart", 15, 25, 3);
//        playerSkills[2] = Skill("Evasion", 20, 0, 3);
//    }
//    else {
//        playerSkills[0] = Skill("Basic Attack", 0, 20, 0);
//        playerSkills[1] = Skill("Focus", 5, 15, 2);
//        playerSkills[2] = Skill("Guard", 5, 0, 2);
//    }
//}
//
//void Player::reduceCooldowns() {
//    for (int i = 0; i < 3; i++) {
//        playerSkills[i].cooldownTick();
//    }
//}
//
//bool Player::combat(Player& player, Enemy& enemy) {
//    cout << "\n--- Battle Start ---" << endl;
//    enemy.showStats();
//    bool playerTurn = true;
//    bool defending = false;
//
//    initializeSkills();
//
//    while (player.isAlive() && enemy.isAlive()) {
//        if (playerTurn) {
//            cout << "\nYour turn. Choose action:\n1. Attack\n2. Use Skill\n3. Defend\n4. Use Item\nChoice: ";
//            int action; cin >> action;
//
//            if (action == 1) {
//                int dmg = player.getAttackPower() + rand() % 6;
//                cout << "You attack for " << dmg << " damage.\n";
//                enemy.takeDamage(defending ? dmg / 2 : dmg);
//            }
//            else if (action == 2) {
//                cout << "Choose skill:\n";
//                for (int i = 0; i < 3; i++) {
//                    cout << i + 1 << ". " << playerSkills[i].name << " (Mana: " << playerSkills[i].manaCost << ", Damage: " << playerSkills[i].damage;
//                    if (playerSkills[i].currentCooldown > 0) cout << ", Cooldown: " << playerSkills[i].currentCooldown;
//                    cout << ")\n";
//                }
//                int skillChoice; cin >> skillChoice;
//                if (skillChoice < 1 || skillChoice > 3) {
//                    cout << "Invalid choice, turn skipped.\n";
//                }
//                else {
//                    Skill& sk = playerSkills[skillChoice - 1];
//                    if (!sk.canUse()) {
//                        cout << "Skill on cooldown.\n";
//                    }
//                    else if (player.getMana() < sk.manaCost) {
//                        cout << "Not enough mana.\n";
//                    }
//                    else {
//                        player.mana -= sk.manaCost;
//                        sk.use();
//                        cout << "Used " << sk.name << " dealing " << sk.damage << " damage.\n";
//                        enemy.takeDamage(defending ? sk.damage / 2 : sk.damage);
//                    }
//                }
//            }
//            else if (action == 3) {
//                cout << "You brace for incoming attack reducing damage this turn.\n";
//                defending = true;
//            }
//            else if (action == 4) {
//                if (player.inventoryCount == 0) {
//                    cout << "Inventory empty.\n";
//                }
//                else {
//                    player.showInventory();
//                    cout << "Enter item number to use: ";
//                    int itemNum; cin >> itemNum;
//                    if (itemNum < 1 || itemNum > player.inventoryCount) {
//                        cout << "Invalid item.\n";
//                    }
//                    else {
//                        Item* it = player.inventory[itemNum - 1];
//                        if (strcmp(it->getType(), "Consumable") == 0) {
//                            player.useConsumable(it->getName());
//                        }
//                        else {
//                            cout << "Item not usable in battle.\n";
//                        }
//                    }
//                }
//            }
//            else {
//                cout << "Invalid action.\n";
//            }
//
//            player.reduceCooldowns();
//            playerTurn = false;
//            defending = false;
//        }
//        else {
//            if (!enemy.isAlive()) break;
//            int dmg = enemy.calculateDamage();
//            cout << enemy.getName() << " attacks you for " << dmg << " damage.\n";
//            player.takeDamage(dmg);
//            playerTurn = true;
//        }
//    }
//
//    if (player.isAlive()) {
//        cout << "\nYou defeated " << enemy.getName() << "!\n";
//        int xpGain = enemy.getLevel() * 50;
//        player.gainXP(xpGain);
//        int goldGain = enemy.getLevel() * 20;
//        player.earnGold(goldGain);
//        return true;
//    }
//    else {
//        cout << "\nYou were defeated by " << enemy.getName() << ". Game Over.\n";
//        return false;
//    }
//}
//
//void Player::saveGame(const char* filename) const {
//    ofstream outFile(filename, ios::binary);
//    if (!outFile) {
//        cout << "Failed to open file for saving.\n";
//        return;
//    }
//    outFile.write(name, MAX_NAME_LEN);
//    outFile.write(playerClass, MAX_NAME_LEN);
//    outFile.write((char*)&health, sizeof(int));
//    outFile.write((char*)&maxHealth, sizeof(int));
//    outFile.write((char*)&mana, sizeof(int));
//    outFile.write((char*)&maxMana, sizeof(int));
//    outFile.write((char*)&attackPower, sizeof(int));
//    outFile.write((char*)&defensePower, sizeof(int));
//    outFile.write((char*)&level, sizeof(int));
//    outFile.write((char*)&experience, sizeof(int));
//    outFile.write((char*)&gold, sizeof(int));
//
//    outFile.write((char*)&inventoryCount, sizeof(int));
//
//    for (int i = 0; i < inventoryCount; i++) {
//        outFile.write(inventory[i]->getName(), MAX_NAME_LEN);
//        outFile.write(inventory[i]->getType(), MAX_NAME_LEN);
//        int qty = inventory[i]->getQuantity();
//        outFile.write((char*)&qty, sizeof(int));
//    }
//    outFile.close();
//    cout << "Game saved successfully.\n";
//}
//
//bool Player::loadGame(const char* filename) {
//    ifstream inFile(filename, ios::binary);
//    if (!inFile) {
//        cout << "Failed to open save file.\n";
//        return false;
//    }
//    for (int i = 0; i < inventoryCount; i++) {
//        delete inventory[i];
//        inventory[i] = nullptr;
//    }
//    inventoryCount = 0;
//
//    inFile.read(name, MAX_NAME_LEN);
//    inFile.read(playerClass, MAX_NAME_LEN);
//    inFile.read((char*)&health, sizeof(int));
//    inFile.read((char*)&maxHealth, sizeof(int));
//    inFile.read((char*)&mana, sizeof(int));
//    inFile.read((char*)&maxMana, sizeof(int));
//    inFile.read((char*)&attackPower, sizeof(int));
//    inFile.read((char*)&defensePower, sizeof(int));
//    inFile.read((char*)&level, sizeof(int));
//    inFile.read((char*)&experience, sizeof(int));
//    inFile.read((char*)&gold, sizeof(int));
//
//    int invCount = 0;
//    inFile.read((char*)&invCount, sizeof(int));
//    if (invCount > MAX_INVENTORY) invCount = MAX_INVENTORY;
//
//    for (int i = 0; i < invCount; i++) {
//        char itemName[MAX_NAME_LEN];
//        char itemType[MAX_NAME_LEN];
//        int qty = 0;
//        inFile.read(itemName, MAX_NAME_LEN);
//        inFile.read(itemType, MAX_NAME_LEN);
//        inFile.read((char*)&qty, sizeof(int));
//        Item* item = nullptr;
//        if (strcmp(itemType, "Weapon") == 0) {
//            item = new Weapon(itemName, 10, qty);
//        }
//        else if (strcmp(itemType, "Armor") == 0) {
//            item = new Armor(itemName, 5, qty);
//        }
//        else if (strcmp(itemType, "Consumable") == 0) {
//            item = new Consumable(itemName, 20, qty);
//        }
//        else {
//            item = new Item(itemName, itemType, qty);
//        }
//        addItem(item);
//    }
//    inFile.close();
//    cout << "Game loaded successfully.\n";
//    return true;
//}
//
//bool Player::spendGold(int amount) {
//    if (gold < amount) {
//        cout << "Not enough gold." << endl;
//        return false;
//    }
//    gold -= amount;
//    return true;
//}
//
//void Player::earnGold(int amount) {
//    gold += amount;
//    cout << "Earned " << amount << " gold. Total gold: " << gold << endl;
//}
//
//// Arena Class
//
//Area::Area() : locked(true), visited(false) { name[0] = '\0'; }
//Area::Area(const char* nm, bool lock) : locked(lock), visited(false) {
//    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
//    name[MAX_NAME_LEN - 1] = '\0';
//}
//
//void Area::describe() const {
//    cout << "Area: " << name << " - " << (locked ? "Locked" : "Unlocked") << endl;
//    cout << (visited ? "You have explored this area before." : "You have not visited this area yet.") << endl;
//}
//
//Map::Map() : playerRow(0), playerCol(0) {
//    areas[0][0] = Area("Town Center", false);
//    areas[0][1] = Area("Forest", true);
//    areas[0][2] = Area("Cave Entrance", true);
//    areas[1][0] = Area("River Bank", true);
//    areas[1][1] = Area("Old Ruins", true);
//    areas[1][2] = Area("Mountain Path", true);
//    areas[2][0] = Area("Abandoned Village", true);
//    areas[2][1] = Area("Dark Woods", true);
//    areas[2][2] = Area("Dragon's Lair", true);
//    areas[0][1].unlock();
//    areas[1][0].unlock();
//}
//
//void Map::showCurrentLocation() const {
//    cout << "You are at: " << areas[playerRow][playerCol].getName() << endl;
//    areas[playerRow][playerCol].describe();
//}
//
//bool Map::moveNorth() {
//    if (playerRow - 1 < 0) return false;
//    if (areas[playerRow - 1][playerCol].isLocked()) return false;
//    playerRow--;
//    return true;
//}
//
//bool Map::moveSouth() {
//    if (playerRow + 1 >= MAP_ROWS) return false;
//    if (areas[playerRow + 1][playerCol].isLocked()) return false;
//    playerRow++;
//    return true;
//}
//
//bool Map::moveEast() {
//    if (playerCol + 1 >= MAP_COLS) return false;
//    if (areas[playerRow][playerCol + 1].isLocked()) return false;
//    playerCol++;
//    return true;
//}
//
//bool Map::moveWest() {
//    if (playerCol - 1 < 0) return false;
//    if (areas[playerRow][playerCol - 1].isLocked()) return false;
//    playerCol--;
//    return true;
//}
//
//void Map::explore() {
//    Area& current = areas[playerRow][playerCol];
//    if (!current.isVisited()) {
//        cout << "Exploring the area for the first time..." << endl;
//        current.visit();
//        int eventChance = rand() % 100;
//        if (eventChance < 30) {
//            int eventRoll = rand() % 3;
//            switch (eventRoll) {
//            case 0:
//                cout << "You found a mysterious treasure chest!" << endl;
//                break;
//            case 1:
//                cout << "An enemy ambushes you suddenly!" << endl;
//                break;
//            case 2:
//                cout << "You discover a secret path leading onward." << endl;
//                break;
//            }
//        }
//        else {
//            cout << "The area is quiet. No events occurred." << endl;
//        }
//    }
//    else {
//        cout << "You have already explored this area." << endl;
//    }
//}
//
//// Game functions
//
//void showMainMenu() {
//    cout << "\n=== Legends of Valor ===" << endl;
//    cout << "1. Create New Player" << endl;
//    cout << "2. Quit" << endl;
//    cout << "Choose an option: ";
//}
//
//void playerCreation(Player& player) {
//    char name[MAX_NAME_LEN];
//    int classChoice = 0;
//    cout << "Enter your character's name: ";
//    cin.ignore();
//    cin.getline(name, MAX_NAME_LEN);
//    do {
//        cout << "Choose a class:\n1. Warrior\n2. Mage\n3. Rogue\nEnter choice: ";
//        cin >> classChoice;
//    } while (classChoice < 1 || classChoice > 3);
//    switch (classChoice) {
//    case 1: player = Player(name, "Warrior"); break;
//    case 2: player = Player(name, "Mage"); break;
//    case 3: player = Player(name, "Rogue"); break;
//    }
//    cout << "Player created successfully!\n";
//}