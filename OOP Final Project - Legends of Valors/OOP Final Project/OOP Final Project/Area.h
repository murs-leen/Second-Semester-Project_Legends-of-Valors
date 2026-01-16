#pragma once
// 24F-0750_24F-0593_Area
#include "Constants.h"
#include <iostream>
#include <cstring>

class Area {
    char name[MAX_NAME_LEN];
    bool locked;
    bool visited;

public:
    Area();
    Area(const char* nm, bool lock = false);
    void describe() const;

    const char* getName() const;
    bool isLocked() const;
    void unlock();
    bool isVisited() const;
    void visit();
};

class Map {
    Area areas[MAP_ROWS][MAP_COLS];
    int playerRow;
    int playerCol;

public:
    Map();
    void showCurrentLocation() const;
    bool moveNorth();
    bool moveSouth();
    bool moveEast();
    bool moveWest();
    void explore();
};

void exploreMap(Map& gameMap);