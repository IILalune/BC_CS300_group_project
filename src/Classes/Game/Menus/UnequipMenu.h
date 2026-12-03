/** 
 * @file UnequipMenu.h
 * @brief The Unequip menu: emptying an equipment slot
 */

#ifndef DUNGEON_UNEQUIP_MENU_H
#define DUNGEON_UNEQUIP_MENU_H

#include <string>

#include "../../Character/Character.h"
#include "../Menu.h"

/** 
 * @brief Moves an equipped item back to the gear bag. The slot's name is the command
 */
class UnequipMenu : public Menu {
  public:

    explicit UnequipMenu(Character& player);

    const char* title() const override;
    void show() const override;
    bool processCommand(const std::string& action) override;

    /**
     * @param slot slot to empty
     * @param slotName slot name
     * @return true if item was unequipped
     */
    bool unequipSlot(EquipmentSlot slot, const std::string& slotName);

  private:
    Character& player;
};

#endif
