/**
 * @file InventoryMenu.h
 */

#ifndef DUNGEON_INVENTORY_MENU_H
#define DUNGEON_INVENTORY_MENU_H

#include <string>

#include "../../Character/Character.h"
#include "../Menu.h"

class InventoryMenu : public Menu {
  public:

    explicit InventoryMenu(Character& player);

    const char* title() const override;

    bool processCommand(const std::string& action) override;

    void show() const override;


  private:
    Character& player;
};

#endif
