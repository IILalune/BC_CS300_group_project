/** 
 * @file SkillMenu.h
 */

#ifndef DUNGEON_SKILL_MENU_H
#define DUNGEON_SKILL_MENU_H

#include "../../Character/Character.h"
#include "../Menu.h"

class SkillMenu : public Menu {
  public:

    explicit SkillMenu(Character& player);

    const char* title() const override;
    void show() const override;
    bool processCommand(const std::string& action) override;
    
  private:
    Character& player;
};

#endif
