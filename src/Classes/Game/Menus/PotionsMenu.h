/** 
 * @file PotionsMenu.h
 */

#ifndef DUNGEON_POTIONS_MENU_H
#define DUNGEON_POTIONS_MENU_H

#include "../../Character/Character.h"
#include "../Menu.h"

/** 
 * @brief Drinks potions from the potion bag
 */
class PotionsMenu : public Menu {
  public:

    explicit PotionsMenu(Character& player);

    const char* title() const override;
    void show() const override;
    bool processCommand(const std::string& action) override;

    bool drinkPotion(int slot);

  private:

    void printPotions() const;

    Character& player;
};

#endif
