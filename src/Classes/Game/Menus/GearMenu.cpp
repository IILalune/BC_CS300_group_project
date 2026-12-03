/** 
 * @file GearMenu.cpp
 */

#include "GearMenu.h"

#include <iostream>


GearMenu::GearMenu(Character& character) : player(character) {}

const char* GearMenu::title() const {
    return "Gear";
}

void GearMenu::show() const {
    std::cout << "\n";
    printGear();
    std::cout << "Gear: e equip, u unequip, x drop, b back, h help\n";
}

bool GearMenu::processCommand(const std::string& action) {
    int slot;
    if (action == "e") {
        if (askNumber("Equip which slot?", slot)) equipFromBag(slot);
    } else if (action == "x") {
        if (askNumber("Drop which slot?", slot)) dropGear(slot);
    } else if (action == "h") {
        show();
    } else {
        return false;
    }
    return true;
}

bool GearMenu::equipFromBag(int slot) {
    if (slot < 1 || slot > player.getGearItemCount()) {
        std::cout << "No gear in slot " << slot << ".\n";
        return false;
    }

    const std::string itemName = player.getGearItem(slot)->getItemName();
    if (player.equipItem(slot)) {
        std::cout << "Equipped " << itemName << ".\n";
        return true;
    }
    std::cout << "Cannot equip " << itemName << ".\n";
    return false;
}

bool GearMenu::dropGear(int slot) {
    if (slot < 1 || slot > player.getGearItemCount()) {
        std::cout << "No gear in slot " << slot << ".\n";
        return false;
    }

    const std::string itemName = player.getGearItem(slot)->getItemName();
    if (!player.removeGearItem(slot)) {
        return false;
    }
    std::cout << "Dropped " << itemName << ".\n";
    return true;
}

void GearMenu::printGear() const {
    std::cout << "Gear bag:\n";
    if (player.getGearItemCount() == 0) std::cout << "  (empty)\n";
    for (int slot = 1; slot <= player.getGearItemCount(); ++slot) {
        std::cout << "  " << slot << ". " << player.getGearItem(slot)->itemDescription() << "\n";
    }
}
