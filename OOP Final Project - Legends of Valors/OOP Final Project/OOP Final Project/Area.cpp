#include "Area.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cctype>
// 24F-0750_24F-0593_Area
using namespace std;

// Area
Area::Area() : locked(true), visited(false) {
    name[0] = '\0';
}

Area::Area(const char* nm, bool lock) : locked(lock), visited(false) {
    strncpy_s(name, sizeof(name), nm, MAX_NAME_LEN - 1);
    name[MAX_NAME_LEN - 1] = '\0';
}

void Area::describe() const {
    cout << "Area: " << name << " - " << (locked ? "Locked" : "Unlocked") << endl;
    cout << (visited ? "You have explored this area before." : "You have not visited this area yet.") << endl;
}

const char* Area::getName() const {
    return name;
}

bool Area::isLocked() const {
    return locked;
}

void Area::unlock() {
    locked = false;
}

bool Area::isVisited() const {
    return visited;
}

void Area::visit() {
    visited = true;
}

// Map 
Map::Map() : playerRow(0), playerCol(0) {
    areas[0][0] = Area("Town Center", false);
    areas[0][1] = Area("Forest", true);
    areas[0][2] = Area("Cave Entrance", true);
    areas[1][0] = Area("River Bank", true);
    areas[1][1] = Area("Old Ruins", true);
    areas[1][2] = Area("Mountain Path", true);
    areas[2][0] = Area("Abandoned Village", true);
    areas[2][1] = Area("Dark Woods", true);
    areas[2][2] = Area("Dragon's Lair", true);
    areas[0][1].unlock();
    areas[1][0].unlock();
}

void Map::showCurrentLocation() const {
    cout << "You are at: " << areas[playerRow][playerCol].getName() << endl;
    areas[playerRow][playerCol].describe();
}

bool Map::moveNorth() {
    if (playerRow - 1 < 0) return false;
    if (areas[playerRow - 1][playerCol].isLocked()) return false;
    playerRow--;
    return true;
}

bool Map::moveSouth() {
    if (playerRow + 1 >= MAP_ROWS) return false;
    if (areas[playerRow + 1][playerCol].isLocked()) return false;
    playerRow++;
    return true;
}

bool Map::moveEast() {
    if (playerCol + 1 >= MAP_COLS) return false;
    if (areas[playerRow][playerCol + 1].isLocked()) return false;
    playerCol++;
    return true;
}

bool Map::moveWest() {
    if (playerCol - 1 < 0) return false;
    if (areas[playerRow][playerCol - 1].isLocked()) return false;
    playerCol--;
    return true;
}

void Map::explore() {
    Area& current = areas[playerRow][playerCol];
    if (!current.isVisited()) {
        cout << "Exploring the area for the first time..." << endl;
        current.visit();
        int eventChance = rand() % 100;
        if (eventChance < 30) {
            int eventRoll = rand() % 3;
            switch (eventRoll) {
            case 0:
                cout << "You found a mysterious treasure chest!" << endl;
                break;
            case 1:
                cout << "An enemy ambushes you suddenly!" << endl;
                break;
            case 2:
                cout << "You discover a secret path leading onward." << endl;
                break;
            }
        }
        else {
            cout << "The area is quiet. No events occurred." << endl;
        }
    }
    else {
        cout << "You have already explored this area." << endl;
    }
}

void exploreMap(Map& gameMap) {
    gameMap.showCurrentLocation();
    cout << "Move (N/S/E/W) or Q to quit exploration: ";
    char dir;
    cin >> dir;
    bool moved = false;
    switch (toupper(dir)) {
    case 'N': moved = gameMap.moveNorth(); break;
    case 'S': moved = gameMap.moveSouth(); break;
    case 'E': moved = gameMap.moveEast(); break;
    case 'W': moved = gameMap.moveWest(); break;
    case 'Q': return;
    default: cout << "Invalid direction.\n"; return;
    }
    if (moved) {
        cout << "Moved successfully.\n";
        gameMap.explore();
    }
    else {
        cout << "Can't move in that direction or area is locked.\n";
    }
}