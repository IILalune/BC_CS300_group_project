/** 
 * @file Menu.cpp 
 */

#include "Menu.h"

const char* menuTitle(Menu menu) {
    switch (menu) {
        case Menu::Main:      return "Main";
        case Menu::Inventory: return "Inventory";
        case Menu::Gear:      return "Gear";
        case Menu::Unequip:   return "Unequip";
        case Menu::Potions:   return "Potions";
    }
    return "";
}
