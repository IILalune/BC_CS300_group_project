/** 
 * @file UnequipMenu.cpp
 */

#include "UnequipMenu.h"

#include <iostream>

UnequipMenu::UnequipMenu(Character& character) : player(character) {}

const char* UnequipMenu::title() const {
    return "Unequip";
}

void UnequipMenu::show() const {
    std::cout << "\nUnequip which slot? weapon, armor, boots or charm (b back, h help)\n";
}

bool UnequipMenu::processCommand(const std::string& action) {
    if (action == "weapon") {
        unequipSlot(Weapon_Slot, action);
    } else if (action == "armor") {
        unequipSlot(Armor_Slot, action);
    } else if (action == "boots") {
        unequipSlot(Boots_Slot, action);
    } else if (action == "charm") {
        unequipSlot(Charm_Slot, action);
    } else if (action == "h") {
        show();
    } else {
        return false;
    }
    return true;
}

bool UnequipMenu::unequipSlot(EquipmentSlot slot, const std::string& slotName) {
    if (player.unequipItem(slot)) {
        std::cout << "Unequipped " << slotName << ". It is back in your gear bag.\n";
        return true;
    }
    std::cout << "Nothing to unequip in " << slotName << " slot, or your gear bag is full.\n";
    return false;
}