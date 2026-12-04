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

    /**
     * @param action the command the player typed. a skill's name upgrades it
     * @return false if the command is unknown here
     */
    bool processCommand(const std::string& action) override;
    
    /**
     * @brief Spends one skill point to raise a skill one level
     * @param skill the skill to upgrade
     * @param skillName the skill's name, for messages, such as "Fire"
     * @return true if the skill was upgraded
     */
    bool upgradeSkill(SkillId skill, const std::string& skillName);

  private:
    Character& player;
};

#endif
