/** 
 * @file Menu.h
 * @brief The game's menus and titles for input
 *
 */

#ifndef DUNGEON_MENU_H
#define DUNGEON_MENU_H

//every menu used
enum class Menu { Main, Inventory, Gear, Unequip, Potions };

/**
 * @brief Gets a menu's name
 * @param menu the menu
 * @return the menu's title. ex: "Gear"
 */
const char* menuTitle(Menu menu);

#endif
