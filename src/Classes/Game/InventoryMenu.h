/**
 * @file InventoryMenu.h
 * @brief The inventory menus (Inventory, Gear, Unequip and Potions)
 */

#ifndef DUNGEON_INVENTORY_MENU_H
#define DUNGEON_INVENTORY_MENU_H

#include <string>

#include "../../Data Structure/LinkedStack.h"
#include "../Character/Character.h"
#include "Menu.h"

/**
 * @brief Carries out commands in the inventory menus for one character
 */
class InventoryMenu {
  public:
    /**
     * @brief Creates the inventory menus
     * @param player player character
     */
    explicit InventoryMenu(Character& player);

    /**
     * @brief Opens a menu, then pushes it onto the stack and shows its options
     * @param menu menu to open
     * @param path stack of open menus
     */
    void open(Menu menu, LinkedStack<Menu>& path) const;

    /**
     * @param action the command the player typed
     * @param path the stack of open menus. top is the current menu
     * @return false if the command is unknown here, or the top is the main menu
     */
    bool processCommand(const std::string& action, LinkedStack<Menu>& path);

    /**
     * @brief Prints the character's name, level, HP, MP, attack and defense.
     */
    void printStats() const;

    /**
     * @brief Prints what player sees on entering or returning to a menu
     * @param menu the menu to show. The main menu shows nothing
     */
    void show(Menu menu) const;

    /**
     * @param slot gear bag position, starting at 1
     * @return true if the item was equipped
     */
    bool equipFromBag(int slot);

    /**
     * @param slot the equipment slot to empty
     * @param slotName the slot's name, for messages, such as "weapon"
     * @return true if an item was unequipped
     */
    bool unequipSlot(EquipmentSlot slot, const std::string& slotName);

    /**
     * @param slot potion bag position, starting at 1
     * @return true if the potion was drunk
     */
    bool drinkPotion(int slot);

    /**
     * @brief Removes an item from inventory
     * @param slot gear bag position, starting at 1
     * @return true if the item was dropped
     */
    bool dropGear(int slot);

    void printGear() const;

    void printPotions() const;

  private:
    /**
     * @brief Asks question until the player answers with whole number. Typing "b" cancels.
     *        Also in Game.h, may want to consolidate to a single file.
     * @param question the question. such as "Which room?"
     * @param number receives the answer
     * @return true if number was entered, false if the player cancelled or input ended
     */
    bool askNumber(const std::string& question, int& number);

    Character& player;
};

#endif
