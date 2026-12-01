/** 
 * @file InventoryMenu.cpp 
 */

#include "InventoryMenu.h"

#include <iostream>
#include <sstream>

InventoryMenu::InventoryMenu(Character& character) : player(character) {}

void InventoryMenu::open(Menu menu, LinkedStack<Menu>& path) const {
    path.push(menu);
    show(menu);
}

bool InventoryMenu::processCommand(const std::string& action, LinkedStack<Menu>& path) {
    const Menu menu = path.peek();
    if (menu == Menu::Main) {
        return false;   // Main Menu commands happend in Game
    }

    //back
    if (action == "b") {
        path.pop();
        show(path.peek());
        return true;
    }
    //help
    if (action == "h") {
        show(menu);  // each screen lists its menu's commands
        return true;
    }

    switch (menu) {
        case Menu::Inventory:
            if (action == "g") open(Menu::Gear, path);
            else if (action == "p") open(Menu::Potions, path);
            else return false;
            return true;

        case Menu::Gear:
            if (action == "u") {
                open(Menu::Unequip, path);
            } else if (action == "e") {
                int slot;
                if (askNumber("Equip which slot?", slot)) equipFromBag(slot);
            } else if (action == "x") {
                int slot;
                if (askNumber("Drop which slot?", slot)) dropGear(slot);
            } else {
                return false;
            }
            return true;

        case Menu::Unequip:
            if (action == "weapon") unequipSlot(Weapon_Slot, action);
            else if (action == "armor") unequipSlot(Armor_Slot, action);
            else if (action == "boots") unequipSlot(Boots_Slot, action);
            else if (action == "charm") unequipSlot(Charm_Slot, action);
            else return false;
            return true;

        case Menu::Potions:
            if (action != "d") return false;
            {
                int slot;
                if (askNumber("Drink which potion?", slot)) drinkPotion(slot);
            }
            return true;

        case Menu::Main:
            break;
    }
    return false;
}

bool InventoryMenu::askNumber(const std::string& question, int& number) {
    std::string line;
    while (true) {
        std::cout << question << " (b to cancel) " << std::flush;
        if (!std::getline(std::cin, line)) {
            return false;  //Input ended
        }
        if (line == "b") {
            return false;  //Cancelled
        }

        //will ask again if not just a number
        std::istringstream answer(line);
        char leftover;
        if ((answer >> number) && !(answer >> leftover)) {
            return true;
        }
        std::cout << "Please enter a number.\n";
    }
}

void InventoryMenu::show(Menu menu) const {
    switch (menu) {
        case Menu::Main:
            break;

        case Menu::Inventory:
            std::cout << "\n";
            printStats();
            printGear();
            printPotions();
            std::cout << "Inventory: g gear, p potions, b back, h help\n";
            break;

        case Menu::Gear:
            std::cout << "\n";
            printGear();
            std::cout << "Gear: e equip, u unequip, x drop, b back, h help\n";
            break;

        case Menu::Unequip:
            std::cout << "\nUnequip which slot? weapon, armor, boots or charm (b back, h help)\n";
            break;

        case Menu::Potions:
            std::cout << "\n";
            printPotions();
            std::cout << "Potions: d drink, b back, h help\n";
            break;
    }
}

//Each action checks the bag position first. 
//Character::equipItem and the inventory lookups do not reject positions past the last item.
bool InventoryMenu::equipFromBag(int slot) {
    if (slot < 1 || slot > player.getGearItemCount()) {
        std::cout << "No gear in slot " << slot << ".\n";
        return false;
    }
    const std::string name = player.getGearItem(slot)->getItemName();
    if (player.equipItem(slot)) {
        std::cout << "Equipped " << name << ".\n";
        return true;
    }
    std::cout << "Cannot equip " << name << ".\n";
    return false;
}

bool InventoryMenu::unequipSlot(EquipmentSlot slot, const std::string& slotName) {
    if (player.unequipItem(slot)) {
        std::cout << "Unequipped " << slotName << ". It is back in your gear bag.\n";
        return true;
    }
    std::cout << "Nothing to unequip in " << slotName << " slot, or your gear bag is full.\n";
    return false;
}

bool InventoryMenu::drinkPotion(int slot) {
    if (slot < 1 || slot > player.getConsumableItemCount()) {
        std::cout << "No potion in slot " << slot << ".\n";
        return false;
    }
    if (player.getHealth() >= player.getMaxHealth()) {
        std::cout << "HP is full. Potion kept.\n";
        return false;
    }
    const std::string name = player.getConsumableItem(slot)->getItemName();
    const int before = player.getHealth();
    if (player.useConsumableItem(slot)) {
        std::cout << player.getName() << " used " << name << " (HP " << before << " now at "
            << player.getHealth() << ").\n";
        return true;
    }
    std::cout << "Cannot use " << name << ".\n";
    return false;
}

bool InventoryMenu::dropGear(int slot) {
    if (slot < 1 || slot > player.getGearItemCount()) {
        std::cout << "No gear in slot " << slot << ".\n";
        return false;
    }
    const std::string name = player.getGearItem(slot)->getItemName();
    if (!player.removeGearItem(slot)) {
        return false;
    }
    std::cout << "Dropped " << name << ".\n";
    return true;
}

void InventoryMenu::printStats() const {
    std::cout << player.getName() << " (level " << player.getLevel() << ")  HP "
        << player.getHealth() << "/" << player.getMaxHealth() << "  MP "
        << player.getMana() << "/" << player.getMaxMana() << "  ATK "
        << player.getMinPhysicalAttack() << "-" << player.getMaxPhysicalAttack()
        << "  DEF " << player.getDefense() << "\n";
}

void InventoryMenu::printGear() const {
    std::cout << "Gear bag:\n";
    if (player.getGearItemCount() == 0) std::cout << "  (empty)\n";
    for (int slot = 1; slot <= player.getGearItemCount(); ++slot) {
        std::cout << "  " << slot << ". " << player.getGearItem(slot)->itemDescription() << "\n";
    }
}

void InventoryMenu::printPotions() const {
    std::cout << "Potions:\n";
    if (player.getConsumableItemCount() == 0) std::cout << "  (empty)\n";
    for (int slot = 1; slot <= player.getConsumableItemCount(); ++slot) {
        std::cout << "  " << slot << ". " << player.getConsumableItem(slot)->itemDescription() << "\n";
    }
}
