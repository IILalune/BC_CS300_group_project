/**
 * @file MenuTree.h
 */

#ifndef DUNGEON_MENU_TREE_H
#define DUNGEON_MENU_TREE_H

#include "../../../Data Structure/LinkedTree.h"
#include "../Menu.h"
#include "GearMenu.h"
#include "InventoryMenu.h"
#include "MainMenu.h"
#include "PotionsMenu.h"
#include "SkillMenu.h"
#include "UnequipMenu.h"

//TODO: add skills

/**
 * @brief Owns one of each menu and builds the tree
 */
struct MenuTree {
    /**
     * @param exploration carries out the main menu's dungeon actions
     * @param player player character the menus work on
     */
    MenuTree(Exploration& exploration, Character& player);

    //the tree points at the menus below, so a copy would point at the wrong ones
    MenuTree(const MenuTree&) = delete;
    MenuTree& operator=(const MenuTree&) = delete;

    MainMenu main;
    InventoryMenu inventory;
    GearMenu gear;
    UnequipMenu unequip;
    PotionsMenu potions;
    SkillMenu skills;

    LinkedTree<MenuEntry> tree;  //the Main menu is the root
};

#endif

