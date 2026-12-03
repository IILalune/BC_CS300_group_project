/**
 * @file Menu.h
 * @brief What every menu can do, and the tree that connects menus
 */

#ifndef DUNGEON_MENU_H
#define DUNGEON_MENU_H

#include <string>

#include "../Character/Character.h"
#include "../../Data Structure/TreeNode.h"

/**
 * @brief Base class for every menu. Each menu shows its own screen, carries out its own commands
 * Opening submenus/going back/quitting are handled by Game class
 */
class Menu {
  public:
    virtual ~Menu() = default;

    /** 
     * @return Menu name ex: Gear
     */
    virtual const char* title() const = 0;

    /** 
     * @brief Prints what player sees on entering/returning to the menu 
     */
    virtual void show() const = 0;

    /**
     * @brief Carries out one of the menus commands
     * @param action command the player typed
     * @return false if command is unknown
     */
    virtual bool processCommand(const std::string& action) = 0;

  protected:
    //shared by the menus. only Menu's subclasses can use these

    /**
     * @brief Asks question until the player answers with whole number (Typing b cancels)
     * @param question the question. such as "Which room?"
     * @param number receives the answer
     * @return true if number was entered, false if the player cancelled or input ended
     */
    static bool askNumber(const std::string& question, int& number);

    static void printStats(const Character& player);

};

/**
 * @brief What each node of the menu tree holds
 */
struct MenuEntry {
    //The key the menu is opened with
    //for main menu (root) this will be "" (blank)
    std::string key;
    Menu* menu;
};

/**
 * @param menu menu the player is in
 * @param key command typed. ex: "g"
 * @return submenu, or nullptr if the key opens none here
 */
const TreeNode<MenuEntry>* findSubmenu(const TreeNode<MenuEntry>& menu, const std::string& key);

#endif