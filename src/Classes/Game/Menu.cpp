/**
 * @file Menu.cpp
 */

#include "Menu.h"

#include <iostream>
#include <sstream>

const TreeNode<MenuEntry>* findSubmenu(const TreeNode<MenuEntry>& menu, const std::string& key) {
    for (int position = 1; position <= menu.getChildCount(); position++) {
        const TreeNode<MenuEntry>* child = menu.getChild(position);
        if (child->getItem().key == key) {
            return child;
        }
    }
    return nullptr;
}

bool Menu::askNumber(const std::string& question, int& number) {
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

void Menu::printStats(const Character& player) {
    std::cout << player.getName() << " (level " << player.getLevel() << ")  HP "
        << player.getHealth() << "/" << player.getMaxHealth() 
        << "  MP " << player.getMana() << "/" << player.getMaxMana() 
        << "  ATK " << player.getMinPhysicalAttack() << "-" << player.getMaxPhysicalAttack()
        << "  DEF " << player.getDefense() << "\n";
}