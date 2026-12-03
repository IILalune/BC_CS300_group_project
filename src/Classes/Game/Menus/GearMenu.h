/** 
 * @file GearMenu.h
 */

#ifndef DUNGEON_GEAR_MENU_H
#define DUNGEON_GEAR_MENU_H

#include "../../Character/Character.h"
#include "../Menu.h"

class GearMenu : public Menu {
  public:

    explicit GearMenu(Character& player);

    const char* title() const override;
    void show() const override;
    bool processCommand(const std::string& action) override;

    /**
     * @param slot gear bag position
     * @return true if the item was equipped
     */
    bool equipFromBag(int slot);

    /**
     * @brief Removes item from inventory
     * @param slot gear bag position
     * @return true if the item was dropped
     */
    bool dropGear(int slot);

  private:

    void printGear() const;

    Character& player;
};

#endif
