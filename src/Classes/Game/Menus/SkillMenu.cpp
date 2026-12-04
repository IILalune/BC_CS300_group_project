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
<<<<<<< HEAD
    std::cout << "\nSkill points: " << player.getLevelPoint() << "\n";
    player.showSkillLevels(std::cout);
    std::cout << "Skills: type a skill's name to upgrade it, b back, h help\n";
}

bool SkillMenu::processCommand(const std::string& action) {
    //help
    if (action == "h") {
        show();
        return true;
    }

    //skill name upgrades it
    if (action == "fire") {
        upgradeSkill(SkillId::Fire, "Fire");
    } else if (action == "air") {
        upgradeSkill(SkillId::Air, "Air");
    } else if (action == "earth") {
        upgradeSkill(SkillId::Earth, "Earth");
    } else if (action == "water") {
        upgradeSkill(SkillId::Water, "Water");
    } else if (action == "lightning") {
        upgradeSkill(SkillId::Lightning, "Lightning");
    } else if (action == "ice") {
        upgradeSkill(SkillId::Ice, "Ice");
    } else {
        return false;
    }
    return true;
}

bool SkillMenu::upgradeSkill(SkillId skill, const std::string& skillName) {
    if (player.increaseSkillLevel(skill)) {
        std::cout << skillName << " is now level " << player.getSkillLevel(skill)
                  << ". Skill points left: " << player.getLevelPoint() << ".\n";
        return true;
    }

    //Character decides the rules. these only explain which one stopped it
    if (player.getLevelPoint() <= 0) {
        std::cout << "No skill points to spend.\n";
    } else if (player.getSkillLevel(skill) >= 3) {
        std::cout << skillName << " is already at its highest level.\n";
    } else {
        std::cout << skillName << " needs a higher character level first.\n";
    }
    return false;
}
=======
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
>>>>>>> origin/feature/multi-floor-dungeon
