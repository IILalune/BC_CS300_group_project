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
    std::cout << "\nWork In Progress\n";
}

bool SkillMenu::processCommand(const std::string& action) {
    return false;
}