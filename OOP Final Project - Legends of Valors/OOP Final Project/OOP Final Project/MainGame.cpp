#include <iostream>
#include <cstdlib> 
#include <ctime>

#include "Character.h"
#include "Player.h"
#include "Shop.h"
#include "Area.h"
#include "Item.h"
// 24F-0750_24F-0593_MainGame
using namespace std;

int main() {
    char nm[30];
    srand(static_cast<unsigned int>(time(0)));
    Player player("Hero","Warrior");
    Map gameMap;

    bool running = true;
    while (running) {
        cout << "\n=== Main Menu ===\n";
        cout << "1. Show Stats\n2. Show Inventory\n3. Visit Shop\n4. Explore Map\n5. Combat\n6. Save Game\n7. Quit\nChoice: ";
        int choice;
        cin >> choice;

        switch (choice) {
        case 1:
            player.showStats();
            break;
        case 2:
            player.showInventory();
            break;
        case 3:
            visitShop(player);
            break;
        case 4:
            exploreMap(gameMap);
            break;
        case 5: {
            cout << "\n--- Choose an Enemy ---\n";
            cout << "1. Goblin\n2. Dragon\n3. Final Boss\nChoice: ";
            int enemyChoice;
            cin >> enemyChoice;

            if (enemyChoice == 1) {
                Goblin goblin(player.getLevel());
                player.combat(goblin);
            }
            else if (enemyChoice == 2) {
                Dragon dragon(player.getLevel());
                player.combat(dragon);
            }
            else if (enemyChoice == 3) {
                Boss finalBoss(player.getLevel());
                if (player.combat(finalBoss)) {
                    if (finalBoss.getPhase() < 3) {
                        finalBoss.nextPhase();
                        cout << "Prepare for the next phase of the Final Boss!\n";
                        player.combat(finalBoss);
                    }
                }
            }
            else {
                cout << "Invalid choice.\n";
            }
            break;
        }
        case 6: {
            char filename[100];
            cout << "Enter filename to save: ";
            cin >> filename;
            player.saveGame(filename);
            break;
        }
        case 7:
            running = false;
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}