/**
 * @file MainMenu.h
 */

#ifndef DUNGEON_MAIN_MENU_H
#define DUNGEON_MAIN_MENU_H

#include "../Exploration.h"
#include "../Menu.h"

/**
 * @brief Root of the menu tree
 * Commands are carried out by Exploration
 */
class MainMenu : public Menu {
  public:
  
    /**
     * @param exploration carries out the dungeon actions
     * @param player player character, for stats command
     */
    MainMenu(Exploration& exploration, Character& player);

    const char* title() const override;

    /**
     * @brief does nothing for MainMenu
     */
    void show() const override;

    bool processCommand(const std::string& action) override;

    /**
     * @return Last move outcome. Game ends unless it is Continue
     */
    Outcome getOutcome() const;

  private:

    /**
     * @brief Prints the main menus commands
     */
    void printHelp() const;

    Exploration& exploration;
    Character& player;
    Outcome outcome = Outcome::Continue;
};

#endif

