/** 
 * @file Game.h
 * @brief Runs one play session: name the hero, explore the floor, win or lose.
 */

#ifndef DUNGEON_GAME_H
#define DUNGEON_GAME_H

#include <memory>
#include <random>
#include <string>

#include "../Character/Character.h"
#include "../../Data Structure/LinkedStack.h"
#include "Exploration.h"
#include "Menus/MenuTree.h"
#include "Menu.h"

/**
 * @brief result of the game
 */
enum class GameResult { Won, Lost, Quit };

/**
 * @brief Runs play session. Keeps a stack of open menus and sends each
 * command its respective submenu. Dungeon actions are carried out by Exploration.
 */
class Game {
  public:
    /**
     * @brief Creates game that generates new floor when run() starts
     * @param rng random generator used to build the floor
     */
    explicit Game(std::mt19937 rng);

    /**
     * @brief Plays until boss or the player is defeated, player quits, or input ends
     * @return how the game ended
     */
    GameResult run();

  private:
    /**
     * @brief Reads next line of input
     * @param line receives the line, without its newline
     * @return true if a line was read; false if input has ended
     */
    bool readLine(std::string& line);

    /**
     * @brief Asks player for name.
     * @return name as typed, "Hero" for an empty line, or an empty string if input has ended
     */
    std::string askName();

    /**
     * @return current menu
     */
    Menu* currentMenu() const;

    /**
     * @brief Carries out one line the player typed, in the current menu.
     *        q (quit) works in every menu.
     * @param line the line the player typed, such as "g"
     */
    void processLine(const std::string& line);

    /**
     * @brief Ends the game if a move decided it (Won, Lost or Quit)
     * @param outcome what the move led to
     */
    void endIfOver(Outcome outcome);

    /**
     * @brief Ends the game.
     * @param how how the game ended; run() returns it
     */
    void finish(GameResult how);

    std::mt19937 rng; //random generator to build floor
    std::unique_ptr<Character> player;
    std::unique_ptr<Exploration> exploration;
    std::unique_ptr<MenuTree> menuTree; //all menus, in a tree
    LinkedStack<const TreeNode<MenuEntry>*> menus;  //menus opened. top is the current menu
    bool playing = false;
    GameResult result = GameResult::Quit;
};

#endif
