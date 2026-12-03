/** 
 * @file InventoryMenu.cpp 
 */

#include "InventoryMenu.h"

#include <iostream>

InventoryMenu::InventoryMenu(Character& character) : player(character) {}

const char* InventoryMenu::title() const {
    return "Inventory";
}

void InventoryMenu::show() const {
    std::cout << "\n";
    printStats(player);
    std::cout << "Gear bag: " << player.getGearItemCount()
              << "   Potions: " << player.getConsumableItemCount() << "\n";
    std::cout << "Inventory: g gear, p potions, b back, h help\n";
}

bool InventoryMenu::processCommand(const std::string& action) {
    //h is help
    if (action == "h") {
        show();
        return true;
    }
    return false;
}
