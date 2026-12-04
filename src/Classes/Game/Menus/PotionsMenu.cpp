/** 
 * @file PotionsMenu.cpp 
 */

#include "PotionsMenu.h"

#include <iostream>


PotionsMenu::PotionsMenu(Character& character) : player(character) {}

const char* PotionsMenu::title() const {
    return "Potions";
}

void PotionsMenu::show() const {
    std::cout << "\n";
    printPotions();
    std::cout << "Potions: d drink, b back, h help\n";
}

bool PotionsMenu::processCommand(const std::string& action) {
    int slot;
    if (action == "d") {
        if (askNumber("Drink which potion?", slot)) drinkPotion(slot);
    } else if (action == "h") {
        show();
    } else {
        return false;
    }
    return true;
}

bool PotionsMenu::drinkPotion(int slot) {
    if (slot < 1 || slot > player.getConsumableItemCount()) {
        std::cout << "No potion in slot " << slot << ".\n";
        return false;
    }

    const std::string potName = player.getConsumableItem(slot)->getItemName();
    const int beforeHP = player.getHealth();
    const int beforeMP = player.getMana();
    if (player.useConsumableItem(slot)) {
        std::cout << player.getName() << " used " << potName 
                  << " (HP " << beforeHP << " -> " << player.getHealth()
                  << ", MP " << beforeMP << " -> " << player.getMana() << ").\n";
        return true;
    }

    std::cout << "Cannot use " << potName << "; the matching stats are already full.\n";
    return false;
}

void PotionsMenu::printPotions() const {
    std::cout << "Potions:\n";
    if (player.getConsumableItemCount() == 0) std::cout << "  (empty)\n";
    for (int slot = 1; slot <= player.getConsumableItemCount(); ++slot) {
        std::cout << "  " << slot << ". " << player.getConsumableItem(slot)->itemDescription() << "\n";
    }
}
