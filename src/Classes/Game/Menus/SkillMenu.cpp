/** 
 * @file SkillMenu.cpp
 */

#include "SkillMenu.h"

#include <iostream>

SkillMenu::SkillMenu(Character& character) : player(character) {}

const char* SkillMenu::title() const {
    return "Skills";
}

void SkillMenu::show() const {
    std::cout << "\nSkill points: " << player.getLevelPoint()
              << " (hero level " << player.getLevel() << ")\n";
    for (const auto& spell : spellCatalog) {
        std::cout << spell.name << ": level " << player.getSkillLevel(spell.id)
                  << "/3, " << spell.manaCost << " MP to cast\n";
    }
    std::cout << "Enter a skill name to learn or upgrade it for 1 skill point.\n"
                 "Skill levels 2 and 3 require hero levels 4 and 7. Enter h for help or b to go back.\n";
}

bool SkillMenu::processCommand(const std::string& action) {
    if (action == "h" || action == "help") {
        show();
        return true;
    }
    const SpellInfo* spell = findSpell(action);
    if (!spell) return false;

    if (player.increaseSkillLevel(spell->id)) {
        std::cout << spell->name << " is now level " << player.getSkillLevel(spell->id)
                  << ". Skill points remaining: " << player.getLevelPoint() << ".\n";
    } else if (player.getSkillLevel(spell->id) == 3) {
        std::cout << spell->name << " is already at its highest level.\n";
    } else if (player.getLevelPoint() == 0) {
        std::cout << "You need 1 skill point to learn or upgrade " << spell->name << ".\n";
    } else {
        const int requiredLevel = player.getSkillLevel(spell->id) == 1 ? 4 : 7;
        std::cout << "Reach hero level " << requiredLevel << " before upgrading " << spell->name << ".\n";
    }
    return true;
}
